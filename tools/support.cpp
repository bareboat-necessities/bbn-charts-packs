// Copyright (c) 2026 Mikhail Grushinskiy
#include "support.hpp"
#include "digest.hpp"
#include "common.hpp"

#include <geos_c.h>
#include <sqlite3.h>

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cmath>
#include <chrono>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <format>
#include <map>
#include <memory>
#include <numbers>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>
#include <tuple>

// Linux generator uses the stable libxxhash0 C ABI to check BBN's seeded
// product checksums. Pack volumes still use SHA-256.
extern "C" std::uint64_t XXH64(const void*, std::size_t, std::uint64_t);

namespace bbnpack {
namespace {
namespace fs = std::filesystem;
using Json = nlohmann::json;
using Box = std::array<double,4>;
using Span = std::pair<int,int>;
using Database = std::unique_ptr<sqlite3,decltype(&sqlite3_close)>;

int setting(const char* key, int fallback, int minimum, int maximum) {
    const auto* value = std::getenv(key);
    if (!value) return fallback;
    const auto* end = value + std::char_traits<char>::length(value);
    int n{};
    auto [ptr,err] = std::from_chars(value,end,n);
    if (err != std::errc{} || ptr != end || n < minimum || n > maximum)
        throw std::runtime_error(std::string("Invalid ") + key);
    return n;
}

Database openReadOnly(const fs::path& path) {
    sqlite3* raw{};
    int result = sqlite3_open_v2(path.string().c_str(), &raw, SQLITE_OPEN_READONLY, nullptr);
    Database db(raw,sqlite3_close);
    if (result != SQLITE_OK) throw std::runtime_error("Cannot read " + path.string());
    sqlite3_db_config(db.get(),SQLITE_DBCONFIG_TRUSTED_SCHEMA,0,nullptr);
    return db;
}

class Statement {
    std::unique_ptr<sqlite3_stmt,decltype(&sqlite3_finalize)> stmt{nullptr,sqlite3_finalize};
public:
    Statement(const Database& db, const char* sql) {
        sqlite3_stmt* query{};
        if (sqlite3_prepare_v2(db.get(),sql,-1,&query,nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(db.get()));
        stmt.reset(query);
    }
    bool next() {
        const auto result = sqlite3_step(stmt.get());
        if (result != SQLITE_ROW && result != SQLITE_DONE)
            throw std::runtime_error(sqlite3_errmsg(sqlite3_db_handle(stmt.get())));
        return result == SQLITE_ROW;
    }
    std::int64_t integer(int column) const {
        if (sqlite3_column_type(stmt.get(),column) != SQLITE_INTEGER)
            throw std::runtime_error("Expected integer database field");
        return sqlite3_column_int64(stmt.get(),column);
    }
    std::string text(int column) const {
        const auto* value = sqlite3_column_text(stmt.get(),column);
        if (!value || !*value) throw std::runtime_error("Missing database metadata");
        return reinterpret_cast<const char*>(value);
    }
};

std::int64_t scalar(const Database& db,const char* sql) {
    Statement stmt(db,sql);
    if (!stmt.next()) throw std::runtime_error("Missing database result");
    return stmt.integer(0);
}

Box bounds(int z,int x,int y) {
    const double width = 1 << z;
    auto latitude = [width](int row) {
        constexpr auto pi = std::numbers::pi;
        return 180/pi * std::atan(std::sinh(pi * (1 - 2*row/width)));
    };
    return {360.*x/width-180,latitude(y+1),360.*(x+1)/width-180,latitude(y)};
}

struct Context {
    GEOSContextHandle_t handle = GEOS_init_r();
    ~Context() { GEOS_finish_r(handle); }
};

// Visit every boundary cell only once. A tile fully inside the region covers
// a contiguous span on each descendant row. The one-tile halo wraps east/west.
class Quadtree {
    GEOSContextHandle_t ctx;
    const GEOSPreparedGeometry* region;
    int zoom;
    std::map<std::pair<int,int>,std::vector<Span>> rows;

    void visit(int z,int x,int y) {
        auto [w,s,e,n] = bounds(z,x,y);
        auto* rect = GEOSGeom_createRectangle_r(ctx,w,s,e,n);
        if (!rect) throw std::runtime_error("Cannot create tile");
        int intersects = GEOSPreparedIntersects_r(ctx,region,rect);
        int inside = intersects && z<zoom ? GEOSPreparedCovers_r(ctx,region,rect) : 0;
        GEOSGeom_destroy_r(ctx,rect);
        if (intersects > 1 || inside > 1) throw std::runtime_error("Terrain intersection failed");
        if (!intersects) return;
        for (int level=z; level <= (inside ? zoom : z); ++level) {
            const int size = 1 << level, scale = 1 << (level-z);
            const int left = x*scale-1, right = (x+1)*scale;
            for (int row=std::max(0,y*scale-1); row<=std::min(size-1,(y+1)*scale); ++row) {
                auto& spans = rows[{level,row}];
                spans.emplace_back(std::max(0,left),std::min(size-1,right));
                if (left<0) spans.emplace_back(size-1,size-1);
                if (right>=size) spans.emplace_back(0,0);
            }
        }
        if (z<zoom && !inside)
            for (int dy:{0,1}) for (int dx:{0,1}) visit(z+1,2*x+dx,2*y+dy);
    }
public:
    Quadtree(GEOSContextHandle_t handle,const GEOSPreparedGeometry* mask,int last)
        : ctx(handle),region(mask),zoom(last) {}
    std::vector<TerrainRun> index() {
        visit(0,0,0);
        std::vector<TerrainRun> result;
        for (auto& [key,spans]:rows) {
            const auto [z,y] = key;
            std::ranges::sort(spans);
            for (const auto& [first,last]:spans) {
                if (!result.empty() && result.back().zoom==z && result.back().row==y &&
                    first<=result.back().last+1)
                    result.back().last=std::max(last,result.back().last);
                else result.push_back({z,y,first,last});
            }
        }
        if (result.empty() || result.size()>1'000'000) throw std::runtime_error("Invalid terrain coverage");
        return result;
    }
};

} // namespace

// The index contains sorted, merged inclusive intervals. Mapping a child
// interval onto its parent row must fit in one parent interval. Check the
// entire tree without materializing one record per tile.
void verifyHierarchy(const std::vector<TerrainRun>& runs) {
    if (runs.empty() || runs.front()!=TerrainRun{0,0,0,0})
        throw std::runtime_error("Missing terrain root");
    const auto key=[](const TerrainRun& r){return std::tuple{r.zoom,r.row,r.first};};
    for (std::size_t i=1;i<runs.size();++i) {
        const auto& r=runs[i];
        const auto& prev=runs[i-1];
        if (r.zoom<1 || r.zoom>17 || r.row<0 || r.row>=(1<<r.zoom) ||
            r.first<0 || r.last<r.first || r.last>=(1<<r.zoom) ||
            key(r)<=key(prev) || (prev.zoom==r.zoom && prev.row==r.row && prev.last+1>=r.first))
            throw std::runtime_error("Invalid terrain range ordering or extent");
        auto parent=std::ranges::upper_bound(runs,std::tuple{r.zoom-1,r.row/2,r.first/2},{},key);
        if (parent==runs.begin()) throw std::runtime_error("Missing terrain ancestor");
        --parent;
        if (parent->zoom!=r.zoom-1 || parent->row!=r.row/2 || parent->last<r.last/2)
            throw std::runtime_error("Incomplete terrain parent coverage");
    }
}

std::vector<TerrainRun> terrainRuns(const Json& geometry,int zoom) {
    if (zoom<0 || zoom>17) throw std::runtime_error("Invalid terrain zoom");
    Context context;
    auto ctx = context.handle;
    auto destroyReader = [ctx](auto* reader) { GEOSGeoJSONReader_destroy_r(ctx,reader); };
    auto destroyGeometry = [ctx](auto* geom) { GEOSGeom_destroy_r(ctx,geom); };
    auto destroyPrepared = [ctx](const auto* mask) { GEOSPreparedGeom_destroy_r(ctx,mask); };
    std::unique_ptr<GEOSGeoJSONReader,decltype(destroyReader)> reader(GEOSGeoJSONReader_create_r(ctx),destroyReader);
    if (!reader) throw std::runtime_error("GEOS reader creation failed");
    std::unique_ptr<GEOSGeometry,decltype(destroyGeometry)> geom(
        GEOSGeoJSONReader_readGeometry_r(ctx,reader.get(),geometry.dump().c_str()),destroyGeometry);
    if (!geom || GEOSisValid_r(ctx,geom.get())!=1 || GEOSGeom_getDimensions_r(ctx,geom.get())!=2)
        throw std::runtime_error("Invalid terrain polygon");
    std::unique_ptr<const GEOSPreparedGeometry,decltype(destroyPrepared)> mask(
        GEOSPrepare_r(ctx,geom.get()),destroyPrepared);
    if (!mask) throw std::runtime_error("Cannot prepare terrain region");
    auto result=Quadtree(ctx,mask.get(),zoom).index();
    verifyHierarchy(result);
    return result;
}

Json terrainCoverage(const std::vector<TerrainRun>& expected) {
    verifyHierarchy(expected);
    Digest digest;
    std::vector<std::uint64_t> counts(expected.back().zoom+1);
    for (auto [z,y,first,last] : expected) {
        const auto line=std::format("{} {} {} {}\n",z,y,first,last);
        digest.add(line.data(),line.size());
        counts.at(z)+=last-first+1;
    }
    return {{"terrain_index_sha256",digest.finish()},{"tiles_per_zoom",counts},
            {"terrain_tiles",std::accumulate(counts.begin(),counts.end(),std::uint64_t{})},
            {"maximum_zoom",expected.back().zoom}};
}

Json chartDepthMetrics(const fs::path& file) {
    const auto db=openReadOnly(file);
    const auto records=scalar(db,"SELECT count(*) FROM shapes");
    if (scalar(db,"PRAGMA user_version")!=5 || !records ||
        scalar(db,"SELECT count(*) FROM bounds")!=records)
        throw std::runtime_error("Incomplete chart depth spatial index");
    Json result={{"schema",5},{"sha256",sha256(file)},{"records",records},
        {"cells",scalar(db,"SELECT count(*) FROM cells")},
        {"lake_cells",scalar(db,"SELECT count(*) FROM cells WHERE datum='S57:25' AND plane>0")},
        {"unresolved",scalar(db,"SELECT count(*) FROM cells WHERE plane IS NULL")}};
    Statement groups(db,"SELECT k.name,count(*) FROM shapes s JOIN kinds k ON k.id=s.kind GROUP BY k.name");
    while (groups.next()) result["features"][groups.text(0)]=groups.integer(1);
    return result;
}

Json verifyTerrain(const fs::path& directory,const std::vector<TerrainRun>& expected) {
    auto result=terrainCoverage(expected);
    if (sha256(directory/"runs.txt")!=result.at("terrain_index_sha256").get<std::string>())
        throw std::runtime_error("Terrain index differs from canonical coverage");
    const auto db = openReadOnly(directory/"pack.sqlite3");
    if (expected.empty() || scalar(db,"PRAGMA application_id")!=0x42424e54 ||
        scalar(db,"PRAGMA user_version")!=3)
        throw std::runtime_error("Missing or incompatible terrain database");
    // Walk the insertion sequence, avoiding a multigigabyte spatial sort.
    Statement rows(db,"SELECT zoom,y,x,generation FROM terrain_tiles ORDER BY id");
    std::int64_t count{};
    for (auto [z,y,first,last]:expected) {
        for (int x=first; x<=last; ++x) {
            if (!rows.next() || rows.integer(0)!=z || rows.integer(1)!=y || rows.integer(2)!=x ||
                rows.text(3)!="bbn-pack-v5")
                throw std::runtime_error(std::format("Missing terrain tile {}/{}/{}",z,x,y));
            ++count;
        }
    }
    if (rows.next()) throw std::runtime_error("Unexpected extra terrain tiles");
    Statement sources(db,"SELECT DISTINCT source,version,datum FROM terrain_tiles ORDER BY 1,2,3");
    Json items=Json::array();
    while (sources.next()) items.push_back({sources.text(0),sources.text(1),sources.text(2)});
    if (count!=result.at("terrain_tiles").get<std::int64_t>()) throw std::runtime_error("Incorrect terrain tile count");
    result["terrain_sources"]=std::move(items);
    if (fs::is_regular_file(directory/"depths.sqlite"))
        throw std::runtime_error("Terrain cannot carry a copy of chart depths");
    return result;
}

namespace {
std::vector<char> checkProduct(const fs::path& path, std::int64_t checksum, std::size_t limit) {
    const auto size = fs::file_size(path);
    if (!size || size > limit) throw std::runtime_error("Invalid product length " + path.string());
    std::vector<char> bytes(size);
    std::ifstream input(path, std::ios::binary);
    if (!input.read(bytes.data(), bytes.size()) || input.peek() != std::char_traits<char>::eof() ||
        XXH64(bytes.data(), bytes.size(), 0) != std::bit_cast<std::uint64_t>(checksum))
        throw std::runtime_error("Hydro product checksum mismatch " + path.string());
    return bytes;
}
}

int terrainZoom() {
    return setting("BBN_TERRAIN_ZOOM",12,0,17);
}

int forecastDays() {
    return setting("BBN_HYDRO_DAYS",90,1,90);
}

bool forecastCurrent(const Json& manifest, std::int64_t now) {
    for (auto key : {"forecast_days", "valid_from", "expires"})
        if (!manifest.contains(key) || !manifest.at(key).is_number_integer() ||
            manifest.at(key) < 1 || manifest.at(key) > 253402300799ULL) return false;
    const auto days = manifest.at("forecast_days").get<std::int64_t>();
    const auto start = manifest.at("valid_from").get<std::int64_t>();
    const auto end = manifest.at("expires").get<std::int64_t>();
    return days <= 90 && start <= now && end > now && end-start >= days*86400;
}

// An internally consistent DB can still be missing stations or current bins.
// Compare the full upstream identity set, including explicit provider denials.
void verifyNoaaStations(const fs::path& database,const fs::path& snapshot) {
    using Key=std::tuple<int,std::string,std::int64_t>;
    std::map<Key,bool> expected;
    for (int product : {0,1}) {
        const auto file=product==0 ? "tidepredictions.json" : "currentpredictions.json";
        const auto data=Json::parse(std::ifstream(snapshot/file));
        const auto& rows=data.at("stations");
        if (!rows.is_array() || rows.empty() || rows.size()!=data.at("count"))
            throw std::runtime_error(std::string("Incomplete NOAA inventory ")+file);
        for (const auto& row:rows) {
            const auto id=row.at("id").get<std::string>();
            std::int64_t bin=0;
            if (product==1) {
                const auto& value=row.at("currbin");
                if (!value.is_number_integer() || value<0 || value>INT32_MAX)
                    throw std::runtime_error("Invalid current bin for "+id);
                bin=value.get<std::int64_t>();
            }
            if (id.empty() || !expected.emplace(Key{product,id,bin},row.value("type","")=="S").second)
                throw std::runtime_error("Invalid or duplicate NOAA station "+id);
        }
    }
    auto db=openReadOnly(database);
    Statement actual(db,"SELECT product,external,bin,subordinate FROM stations WHERE product IN (0,1)");
    while (actual.next()) {
        const auto key=Key{actual.integer(0),actual.text(1),actual.integer(2)};
        const auto it=expected.find(key);
        if (it==expected.end() || it->second!=actual.integer(3))
            throw std::runtime_error("Unexpected NOAA forecast station or bin "+std::get<1>(key));
        expected.erase(it);
    }
    if (!expected.empty()) {
        const auto& [product,id,bin]=expected.begin()->first;
        throw std::runtime_error(std::format("Missing NOAA product {} station {} bin {}",product,id,bin));
    }
}

// An inactive gauge can still have predictions. Never omit its catalogue
// entry, and only accept an explicit denial for a confirmed inactive site.
void verifyIwlsStations(const fs::path& database,const fs::path& snapshot) {
    const auto stations=Json::parse(std::ifstream(snapshot/"iwls.json"));
    struct Site { std::string reference; bool inactive; };
    std::map<std::string,Site> expected;
    for (const auto& row:stations)
        for (const auto& ts:row.at("timeSeries")) {
            if (ts.at("code")!="wlp" || ts.at("owner")!="CHS-SHC") continue;
            const Site site{row.at("id").get<std::string>()+"/"+ts.at("id").get<std::string>(),
                            row.contains("operating") && row.at("operating")==false};
            if (!expected.emplace(row.at("code").get<std::string>(),site).second)
                throw std::runtime_error("Duplicate Canadian station");
        }
    if (expected.empty()) throw std::runtime_error("Empty Canadian station inventory");
    auto db=openReadOnly(database);
    Statement canadian(db,R"(
        SELECT s.external,s.reference,u.station IS NOT NULL
        FROM stations s LEFT JOIN unavailable u ON s.id=u.station WHERE s.product=2
    )");
    while (canadian.next()) {
        const auto entry=expected.find(canadian.text(0));
        if (entry==expected.end() || entry->second.reference!=canadian.text(1) ||
            (canadian.integer(2) && !entry->second.inactive))
            throw std::runtime_error("Unexpected IWLS station, series or unavailability "+canadian.text(0));
        expected.erase(entry);
    }
    if (!expected.empty()) throw std::runtime_error("Missing Canadian station "+expected.begin()->first);
}

Json verifyHydro(const fs::path& directory,int days) {
    if (days<1 || days>90) throw std::runtime_error("Invalid prediction window");
    auto db = openReadOnly(directory/"hydro.sqlite");
    Json counts = Json::object();
    Statement groups(db,"SELECT product,count(*) FROM stations GROUP BY product");
    while (groups.next()) counts[std::to_string(groups.integer(0))] = groups.integer(1);
    const bool canadian=counts.contains("2");
    if (counts.size()!=(canadian?3:2) || !counts.contains("0") || !counts.contains("1"))
        throw std::runtime_error("Incomplete hydrographic catalogue");
    if (canadian && (sha256(directory/"CHS-NOTICE.txt")!=iwlsNoticeHash ||
        scalar(db,"SELECT count(*) FROM stations s LEFT JOIN products p ON p.station=s.id AND p.kind=0 "
                  "WHERE s.product=2 AND (s.subordinate<>0 OR (p.station IS NOT NULL AND p.path NOT LIKE 'canada/%'))")))
        throw std::runtime_error("Incomplete IWLS database or notice");
    const auto unavailable = scalar(db,"SELECT count(*) FROM unavailable");
    if (scalar(db,R"(
        SELECT count(*) FROM stations s
        LEFT JOIN bounds b ON b.id=s.id
        LEFT JOIN unavailable u ON s.id=u.station
        LEFT JOIN products p ON p.station=s.id AND p.kind=0
        LEFT JOIN files f ON f.path=p.path
        LEFT JOIN supplemental e ON e.station=s.id AND e.kind=3
        LEFT JOIN reference_event_denials d ON d.station=s.id
        WHERE b.id IS NULL OR b.x0<>s.lon OR b.y0<>s.lat OR b.x1<>s.lon OR b.y1<>s.lat
        OR s.subordinate IS NULL OR s.subordinate NOT IN (0,1)
        OR (s.product<>2 AND p.path IS NOT NULL AND p.path NOT LIKE 'noaa/%')
        OR (s.subordinate=0 AND f.path IS NULL AND u.station IS NULL)
        OR (s.product IN (0,1) AND e.station IS NULL AND u.station IS NULL AND d.station IS NULL)
        OR (d.station IS NOT NULL AND (
            u.station IS NOT NULL OR e.station IS NOT NULL OR s.subordinate<>0 OR
            p.path IS NULL OR d.reason IS NULL OR
            NOT ((s.product=0 AND d.reason='NOAA returned no MLLW high/low events for this window')
              OR (s.product=1 AND d.reason IN ('NOAA does not provide current predictions for this station',
                                               'NOAA reports weak and variable currents for this bin')))))
        OR (u.station IS NOT NULL AND (
            p.station IS NOT NULL OR e.station IS NOT NULL OR u.reason IS NULL OR
            NOT ((s.product=1 AND u.reason IN ('NOAA does not provide current predictions for this station',
                                              'NOAA reports weak and variable currents for this bin'))
              OR (s.product=2 AND u.reason='CHS returned no WLP predictions for this inactive station and window')
              OR (s.product=0 AND s.subordinate=0 AND
                  u.reason='NOAA returned no MLLW samples or events for this window')
              OR (s.product=0 AND s.subordinate=1 AND
                  u.reason='NOAA returned no MLLW high/low events for this window'))))
    )")) throw std::runtime_error("Missing station forecasts or invalid spatial index");
    if (scalar(db,"SELECT count(*) FROM products p LEFT JOIN stations s ON p.station=s.id "
                  "LEFT JOIN files f ON p.path=f.path WHERE s.id IS NULL OR f.path IS NULL OR p.kind<>0") ||
        scalar(db,"SELECT count(*) FROM files WHERE path NOT IN (SELECT path FROM products)") ||
        scalar(db,"SELECT count(*) FROM supplemental e LEFT JOIN stations s ON e.station=s.id WHERE s.id IS NULL") ||
        scalar(db,"SELECT count(*) FROM reference_event_denials d LEFT JOIN stations s ON d.station=s.id WHERE s.id IS NULL") ||
        scalar(db,"SELECT count(*) FROM unavailable u LEFT JOIN stations s ON u.station=s.id WHERE s.id IS NULL"))
        throw std::runtime_error("Unbound hydro products or unexpected live data");
    if (scalar(db,R"(
        SELECT count(DISTINCT s.product) FROM stations s
        LEFT JOIN unavailable u ON s.id=u.station WHERE u.station IS NULL
    )")!=static_cast<std::int64_t>(counts.size())) throw std::runtime_error("No usable tide or current products");
    Statement files(db,"SELECT path,bytes,start,end,checksum FROM files");
    std::int64_t begin{},end=INT64_MAX,quarterHourSeries{};
    while (files.next()) {
        const auto path=files.text(0);
        if (path!=std::format("{}/{:016x}.bin",canadian && path.starts_with("canada/")?"canada":"noaa",std::bit_cast<std::uint64_t>(files.integer(4))) ||
            files.integer(2)<=0 || files.integer(3)<=files.integer(2) ||
            files.integer(1)<32 || files.integer(1)>2*1024*1024 ||
            files.integer(1)%16 ||
            fs::file_size(directory/path)!=static_cast<std::uint64_t>(files.integer(1)))
            throw std::runtime_error("Invalid forecast series " + path);
        const auto duration=files.integer(3)-files.integer(2);
        const auto intervals=files.integer(1)/16-1;
        const bool quarterHour=path.starts_with("canada/") && duration==intervals*900;
        if (!quarterHour && duration!=intervals*600)
            throw std::runtime_error("Unsupported forecast cadence " + path);
        if (quarterHour) ++quarterHourSeries;
        const auto bytes=checkProduct(directory/path,files.integer(4),2u<<20);
        // Each 16-byte sample stores UTC seconds and two IEEE binary32 values.
        for (std::size_t offset=0;offset<bytes.size();offset+=16) {
            const auto little = [&](std::size_t pos,unsigned n) {
                std::uint64_t value{};
                for (unsigned i=0;i<n;++i)
                    value |= std::uint64_t(static_cast<unsigned char>(bytes[offset+pos+i]))<<(i*8);
                return value;
            };
            const auto component = [&](unsigned pos) {
                return std::bit_cast<float>(static_cast<std::uint32_t>(little(pos,4)));
            };
            if (little(0,8)!=std::uint64_t(files.integer(2))+(offset/16)*(quarterHour?900:600) ||
                !std::isfinite(component(8)) || !std::isfinite(component(12)))
                throw std::runtime_error("Invalid forecast sample " + path);
        }
        begin=std::max(begin,files.integer(2));
        end=std::min(end,files.integer(3));
    }
    if (!begin || end-begin<days*86400) throw std::runtime_error("Insufficient forecast availability");
    Statement events(db,"SELECT station,kind,checksum FROM supplemental");
    while (events.next()) {
        const auto path=directory/"noaa"/std::format("{}-3.bin",events.integer(0));
        if (events.integer(1)!=3) throw std::runtime_error("Invalid event product");
        checkProduct(path,events.integer(2),1u<<18);
    }
    Json result={{"station_counts",counts},{"unavailable",unavailable},{"forecast_days",days},
            {"reference_event_denials",scalar(db,"SELECT count(*) FROM reference_event_denials")},
            {"valid_from",begin},{"expires",end},{"hydro_provider","NOAA CO-OPS"},{"tide_datum","MLLW"}};
    if (canadian) {
        result["hydro_provider"]="NOAA CO-OPS + CHS IWLS";
        result["iwls_15_minute_files"]=quarterHourSeries;
        result["iwls_unavailable"]=scalar(db,"SELECT count(*) FROM unavailable u JOIN stations s ON s.id=u.station WHERE s.product=2");
        result["iwls_datum"]="station datum";
        result["iwls_quality"]={{"qcFlagCode","2"},{"reviewed",false},{"units","m"},{"clock","UTC"}};
    }
    return result;
}

void verifyTerrainInputs(const fs::path& cache) {
    const auto db = openReadOnly(cache/"relief-v1/source-catalog.sqlite3");
    Statement integrity(db,"PRAGMA quick_check");
    if (!integrity.next() || integrity.text(0)!="ok" || integrity.next())
        throw std::runtime_error("Damaged terrain input catalogue");
    Statement rows(db,"SELECT path,identity,source,datum FROM source_catalog");
    std::size_t count{};
    while (rows.next()) {
        const fs::path relative(rows.text(0));
        if (relative.is_absolute() || relative.lexically_normal()!=relative ||
            *relative.begin()!="relief-v1" || !fs::is_regular_file(cache/relative))
            throw std::runtime_error("Missing or invalid regional terrain input "+relative.string());
        for (int column=1; column<4; ++column) (void)rows.text(column);
        ++count;
    }
    if (!count) throw std::runtime_error("Missing regional terrain inventory");
    std::clog << "Verified regional terrain inputs: " << count << '\n';
}

Json prepareSupport(const fs::path& binary,const fs::path& cache,const Json& item) {
    const auto id=item.at("id").get<std::string>();
    fs::create_directories(cache);
    const auto exporter=(binary.parent_path()/"bbn-support-export").string();
    if (id=="tides-currents") {
        const auto& sources=item.at("sources");
        const int days=sources.at("forecast_days").get<int>();
        const auto snapshot=cache.parent_path();
        for (const std::string product : {"tidepredictions","currentpredictions"})
            if (sha256(snapshot/(product+".json"))!=sources.at(product).at("sha256").get<std::string>())
                throw std::runtime_error("Changed station inventory "+product);
        run({exporter,cache.string(),"hydro-snapshot",std::to_string(days),snapshot.string()});
        verifyNoaaStations(cache/"hydro/hydro.sqlite",snapshot);
        const auto& iwls=sources.at("iwls");
        if (sha256(snapshot/"iwls.json")!=iwls.at("sha256").get<std::string>())
            throw std::runtime_error("Changed IWLS station inventory");
        fs::copy_file(iwlsNoticePath(),cache/"hydro/CHS-NOTICE.txt");
        run({exporter,cache.string(),"iwls-snapshot",std::to_string(days),snapshot.string()});
        auto result=verifyHydro(cache/"hydro",days);
        verifyIwlsStations(cache/"hydro/hydro.sqlite",snapshot);
        if (result.at("station_counts").at("2")!=iwls.at("stations"))
            throw std::runtime_error("Incomplete Canadian coverage");
        return result;
    }
    if (id!="world-shapes" && !id.ends_with("-3d")) throw std::runtime_error("Unsupported support pack");
    const auto cli = [&](std::vector<std::string> args) {
        args.insert(args.begin(),{binary.string(),"--cache-dir",cache.string()});
        run(args);
    };
    if (id=="world-shapes") {
        cli({"--install-basemap","all"});
        constexpr std::array levels{"low","medium","high","full"};
        Json versions=Json::object();
        for (std::size_t i=0;i<levels.size();++i) {
            const auto level=levels[i];
            auto db=openReadOnly(cache/"basemap/prepared"/level/"mesh.sqlite");
            const auto version=scalar(db,"PRAGMA user_version");
            if (scalar(db,"PRAGMA application_id")!=0x42424d50 || (version!=2 && (version!=3 || i!=3)))
                throw std::runtime_error(std::string("Incompatible basemap mesh ")+level);
            Statement metadata(db,"SELECT resolution,version,fingerprint,pages,frames FROM metadata WHERE rowid=1");
            if (!metadata.next() || metadata.integer(0)!=1+static_cast<int>(i) || metadata.integer(3)<=0 ||
                metadata.integer(3)!=scalar(db,"SELECT count(*) FROM pages") || metadata.integer(4)<=0 ||
                metadata.integer(4)!=scalar(db,"SELECT count(*) FROM frames"))
                throw std::runtime_error(std::string("Incomplete basemap ")+level);
            versions[level]={{"version",metadata.text(1)},{"fingerprint",metadata.text(2)}};
        }
        return {{"basemap_levels",levels},{"basemap_sources",versions}};
    }

    const int zoom=item.at("sources").at("maximum_zoom").get<int>();
    auto spans=terrainRuns(item.at("coverage"),zoom);
    const auto directory=cache/"normalized-terrain-v5";
    fs::create_directories(directory);
    const auto index=directory/"runs.txt";
    std::ofstream out(index);
    out.exceptions(std::ios::failbit|std::ios::badbit);
    for (auto [z,row,first,last]:spans) out << z << ' ' << row << ' ' << first << ' ' << last << '\n';
    out.close();
    cli({"--download-relief-world","--relief-resolution","full"});
    // The continuous global pyramid needs no regional raster inventory.
    if (id=="world-3d") {
        run({exporter,cache.string(),"terrain",index.string()});
        return verifyTerrain(directory,spans);
    }
    const auto windows = cache/"terrain-windows.txt";
    std::ofstream regions(windows);
    regions.exceptions(std::ios::failbit|std::ios::badbit);
    for (auto [z,row,first,last]:spans) {
        if (z!=std::min(7,zoom)) continue;
        for (int x=first; x<=last;++x) {
            const auto [w,s,e,n] = bounds(z,x,row);
            regions << std::format("{} {} {} {}\n",w,s,e,n);
        }
    }
    regions.close();
    const auto phase=[](const char* name,auto operation) {
        const auto start=std::chrono::steady_clock::now();
        operation();
        const auto elapsed=std::chrono::steady_clock::now()-start;
        std::clog << "Terrain " << name << " seconds=" << std::chrono::duration<double>(elapsed).count() << '\n';
    };
    phase("acquisition",[&]{ run({exporter,cache.string(),"terrain-inputs",windows.string()}); });
    // terrain-inputs has already registered and flushed the source inventory.
    // The export compositor reads that inventory and the original rasters.
    // The viewer's separate prewarmed database never enters the pack.
    phase("verification",[&]{
        cli({"--relief-cache-verify"});
        verifyTerrainInputs(cache);
    });
    phase("composition",[&]{ run({exporter,cache.string(),"terrain",index.string()}); });
    return verifyTerrain(directory,spans);
}
} // namespace bbnpack
