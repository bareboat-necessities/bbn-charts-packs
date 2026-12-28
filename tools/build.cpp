// Universal prepared packs are generated once with the pinned native BBN compiler.
#include "generation.hpp"
#include "audit.hpp"
#include "coverage.hpp"
#include "coverage_geometry.hpp"
#include "package.hpp"
#include "support.hpp"
#include "visual.hpp"

#include <sys/resource.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iterator>
#include <utility>
#include <thread>

namespace bbnpack::generation {
namespace {
using Clock = std::chrono::steady_clock;
const std::string noaaBaseUrl(noaaBase);
const std::string shapesUrl = "https://raw.githubusercontent.com/chartcatalogs/catalogs/master/OSMSHP_Catalog.xml";
const std::string catalogueUrl = "https://github.com/bareboat-necessities/bbn-charts-packs/releases/download/" + std::string(catalogueTag) + "/catalog.json";

std::tm utc() {
    auto now = std::time(nullptr);
    std::tm tm{};
    if (!gmtime_r(&now, &tm)) throw std::runtime_error("Cannot read UTC");
    return tm;
}

std::string timestamp(const char* format) {
    auto now = utc();
    char buffer[48]{};
    if (!std::strftime(buffer, sizeof buffer, format, &now)) throw std::runtime_error("Invalid timestamp");
    return buffer;
}

std::string contents(const fs::path& file) {
    std::ifstream input(file, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot read " + file.string());
    return {std::istreambuf_iterator<char>(input), {}};
}

struct Scratch {
    fs::path path;
    Scratch() {
        auto pattern = (fs::current_path() / ".bbn-work-XXXXXX").string();
        if (!mkdtemp(pattern.data())) throw std::runtime_error("Cannot create isolated generation cache");
        path = pattern;
    }
    ~Scratch() {
        std::error_code ignored;
        fs::remove_all(path, ignored);
    }
};

struct Options {
    std::string id;
    fs::path binary, output = "dist", report = "report";
    bool incremental = false, routing = false;
};

struct Snapshot {
    Json sources = Json::object(), selected = Json::object(), coverage = Json::object();
    Ids expected;
};

// Bind the paired installed charts and all collections intersecting the acquisition halo.
std::map<std::string, Ids> vectorInputs(const Json& index, const Json& item) {
    std::map<std::string, Ids> result;
    if (item.at("type") == "vector") {
        result[item.at("collection").get<std::string>()].insert(item.at("id").get<std::string>());
    } else if (item.at("type") == "terrain" && item.at("id") != "world-3d") {
        const auto area = geo::read(item.at("coverage"));
        const auto halo = geo::checked(GEOSBuffer_r(geo::ctx(), area.get(), 0.25, 8));
        for (auto& [id, entry] : index.items()) {
            if (entry.at("type") != "vector") continue;
            if (geo::predicate(GEOSIntersects_r(geo::ctx(), halo.get(), geo::read(entry.at("coverage")).get())))
                result[entry.at("collection").get<std::string>()].insert(id);
        }
    }
    return result;
}

void noaaCatalogues(const fs::path& polygons, const fs::path& active) {
    // CI keeps one verified release for all packs. Its charts come with it.
    if (const auto* stored = std::getenv("BBN_NOAA_LISTS")) {
        fs::copy_file(fs::path(stored) / "ENCProdCat_19115.xml", polygons, fs::copy_options::overwrite_existing);
        fs::copy_file(fs::path(stored) / "ENCProdCat.xml", active, fs::copy_options::overwrite_existing);
        return;
    }
    matchingCatalogues(polygons, active, [&](const fs::path& file, const std::string& encoding, const fs::path& target) {
        fetch(noaaBaseUrl + (file == active ? "ENCProdCat.xml" : "ENCProdCat_19115.xml"), target, 64ULL << 20, encoding);
    });
}

Snapshot snapshot(const Json& index, const Json& item, const fs::path& work) {
    Snapshot data;
    for (const auto& [group, ids] : vectorInputs(index, item)) {
        const bool noaa = group == "noaa";
        const auto url = noaa ? noaaBaseUrl + "ENCProdCat_19115.xml" :
                                std::string(oseaBase) + "tiles-" + group + "-catalog-v7/charts.json.zst";
        auto source = work / (group + (noaa ? ".xml" : ".json.zst"));
        fs::path active;
        if (noaa) {
            active = work / "active.xml";
            noaaCatalogues(source, active);
        } else fetch(url, source);
        const Json partition = plan(group, source, active);
        const auto& upstream = partition.at("inventory");
        Ids seen;
        for (const auto& cells : partition.at("packs"))
            for (const auto& cell : cells) seen.insert(cell.get<std::string>());
        if (upstream.empty() || seen.size() != upstream.size() ||
            !std::ranges::all_of(seen, [&](const auto& cell){ return upstream.contains(cell); }))
            throw std::runtime_error("Incomplete partition for " + group);
        auto& selected = data.selected[group];
        for (const auto& id : ids) {
            for (const auto& chart : partition.at("packs").at(id)) {
                const auto key = chart.get<std::string>();
                selected[key] = upstream.at(key);
                data.expected.insert(noaa ? key : "openseamap:" + key);
            }
        }
        if (selected.empty()) throw std::runtime_error("Empty regional source selection");
        std::map<std::string, std::size_t> selectedBands;
        for (const auto& record : selected)
            for (const auto& band : record.at("bands")) ++selectedBands[band.dump()];
        data.coverage[group] = {{"inventory_sha256", inventoryHash(upstream)}, {"eligible", upstream.size()}, {"assigned", selected.size()},
            {"unassigned", upstream.size() - seen.size()}, {"source_sha256", partition.at("source_sha256")},
            {"collection_bands", partition.at("bands")}, {"selected_bands", selectedBands},
            {"regional_counts", partition.at("counts")}, {"shared_references", partition.at("shared_references")}};
        data.sources[group] = {{"url", url}, {"sha256", sha256(source)}};
        if (noaa) {
            data.sources[group]["active_sha256"] = sha256(active);
            data.sources[group]["terms_url"] = encTerms;
            data.sources[group]["terms_sha256"] = reviewedEncTerms();
            data.sources[group]["original_terms_sha256"] = encOriginalTermsSha256;
        }
        else data.sources[group]["generation"] = oseaCatalogue(source).at("generation");
    }
    auto& type = item.at("type");
    if ((type == "terrain" && item.at("id") != "world-3d") || type == "shapes") {
        auto path = work / "shapes.xml";
        fetch(shapesUrl, path);
        data.sources["shapes"] = {{"url", shapesUrl}, {"sha256", sha256(path)}};
    }
    if (type == "terrain" || type == "hydro") data.sources["refresh_week"] = timestamp("%G-W%V");
    if (item.at("id") == "world-3d") {
        data.sources["maximum_zoom"] = item.at("detail_max_zoom").at("full");
        data.sources["world_grid"] = "GEBCO_2026";
    } else if (type == "terrain") data.sources["maximum_zoom"] = terrainZoom();
    if (type == "hydro") {
        data.sources["forecast_days"] = forecastDays();
        const auto iwls=work/"iwls.json";
        fetch(std::string(iwlsStations),iwls,16u<<20);
        const auto rows=readJson(iwls);
        if (!rows.is_array()) throw std::runtime_error("Invalid IWLS catalogue");
        Ids stations;
        for (const auto& row:rows)
            for (const auto& ts:row.at("timeSeries"))
                if (ts.at("code")=="wlp" && ts.at("owner")=="CHS-SHC" &&
                    !stations.insert(row.at("code").get<std::string>()).second)
                    throw std::runtime_error("Duplicate IWLS prediction station");
        if (stations.empty()) throw std::runtime_error("No CHS predictions");
        data.sources["iwls"]={{"url",iwlsStations},{"sha256",sha256(iwls)},{"stations",stations.size()},
            {"series","wlp"},{"owner","CHS-SHC"},{"licensee","Bareboat Necessities"},
            {"terms_url","https://www.tides.gc.ca/en/licence-agreement"},{"notice_sha256",iwlsNoticeHash}};
        for (const std::string product : {"tidepredictions", "currentpredictions"}) {
            const auto url = "https://api.tidesandcurrents.noaa.gov/mdapi/prod/webapi/stations.json?type=" + product;
            const auto path = work / (product + ".json");
            fetch(url, path);
            data.sources[product] = {{"url", url}, {"sha256", sha256(path)}};
        }
    }
    if (type == "virtual") {
        if (item.at("id") == "peru-raster") {
            const std::vector<std::string> urls = {"https://www.dhn.mil.pe/portal/cartas-raster",
                "https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_bsb"};
            data.sources["catalogues"] = urls;
            for (std::size_t i = 0; i < urls.size(); ++i) {
                auto path = work / ("peru-" + std::to_string(i) + ".html");
                fetch(urls[i], path);
                data.sources["page_" + std::to_string(i)] = sha256(path);
            }
        } else if (item.at("id") == "brazil-raster") {
            data.sources["catalogues"] = {"https://github.com/chartcatalogs/br_rnc_archive/releases/tag/2025-11-13"};
        } else throw std::runtime_error("Unknown virtual pack");
    }
    return data;
}

void timed(const fs::path& report, const std::string& phase, const std::vector<std::string>& args) {
    runTimed(args, report / (phase + ".log"), report / (phase + ".time"));
}

void assemble(const Options& opts, const fs::path& work, const Snapshot& data, Json& item) {
    const auto cache = work / "cache";
    fs::create_directories(cache);
    if (item.at("type") == "vector") {
        timed(opts.report, "portrayal", {opts.binary, "--cache-dir", cache, "--prepare-catalogue"});
        const auto start = Clock::now();
        for (const auto& [group, records] : data.selected.items()) {
            if (group == "noaa") {
                timed(opts.report, "noaa", {opts.binary, "--cache-dir", cache, "--download-noaa-usa"});
                const auto directory = cache / "noaa";
                const auto agreement = directory / "USERAGREEMENT.TXT";
                if (!fs::is_regular_file(agreement) || sha256(agreement)!=encOriginalTermsSha256)
                    throw std::runtime_error("NOAA exchange-set agreement is missing or changed. Review the original notice before packaging.");
                const auto live = plan(group, directory / "catalog-v1.txt");
                for (auto& [id, record] : records.items())
                    if (!live.at("inventory").contains(id)) throw std::runtime_error("NOAA inventory changed for " + id);
                noaaCatalogues(work / "recheck.xml", work / "recheck-active.xml");
                if (sha256(work / "recheck.xml") != data.sources.at(group).at("sha256").get<std::string>())
                    throw std::runtime_error("NOAA release changed during preparation");
                if (sha256(work / "recheck-active.xml") != data.sources.at(group).at("active_sha256").get<std::string>())
                    throw std::runtime_error("NOAA active catalogue changed during preparation");
                for (auto& file : fs::directory_iterator(directory)) {
                    if (file.path().extension() == ".zip" && !records.contains(file.path().stem().string()))
                        fs::remove(file.path());
                }
            } else {
                const auto source = work / (group + ".json.zst");
                const auto directory = cache / "providers/openseamap";
                Ids assets;
                for (auto& cell : records) assets.insert(cell.at("asset").get<std::string>());
                fetchOsea(source, directory / "packages", assets);
                fs::copy_file(source, directory / (group + "-catalog-v7.json.zst"));
            }
        }
        const double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
        std::uint64_t bytes{};
        for (auto& file : fs::recursive_directory_iterator(cache))
            if (file.path().extension() == ".pack" || file.path().extension() == ".zip") bytes += file.file_size();
        std::string names;
        for (const auto& id : data.expected) names += id + "\n";
        const auto selection = work / "selection.txt";
        writeText(selection, names);
        const auto workers = std::clamp(std::thread::hardware_concurrency(), 1u, 16u);
        std::cout << "Chart preparation workers: " << workers << '\n';
        const std::vector<std::string> args = {opts.binary, "--cache-dir", cache, "--offline", "--prepare-cached",
            "--profile", "--prepare-jobs", std::to_string(workers), "--depth-shades", "4", "--prepare-cell-list", selection};
        timed(opts.report, "cold", args);
        const auto actual = verifyInventory(cache, data.expected);
        timed(opts.report, "warm", args);
        std::ifstream warm(opts.report / "warm.log");
        std::string line;
        while (std::getline(warm, line)) {
            if (line.find("Preprocessing ") != line.npos || line.find("Preparing safety portrayal ") != line.npos)
                throw std::runtime_error("Warm run unexpectedly rebuilt meshes");
        }
        if (!warm.eof() || verifyInventory(cache, data.expected) != actual)
            throw std::runtime_error("Invalid warm run or changed generation identity");
        writeText(opts.report / "prepared.json", actual.dump());
        item["chart_inventory_sha256"]=sha256(opts.report/"prepared.json");
        std::vector<std::future<std::int64_t>> counts;
        for (int i = 0; i < 4; ++i) {
            auto shard = cache / ("features.sqlite.part-" + std::to_string(i) + ".sqlite");
            counts.push_back(std::async(std::launch::async, [shard] {
                return Query(shard, "SELECT count(*) FROM dataset_record WHERE record_kind=0").count();
            }));
        }
        std::int64_t features{};
        for (auto& count : counts) features += count.get();
        Json metrics = {{"download_seconds", elapsed}, {"source_bytes", bytes},
                        {"chart_count", actual.size()}, {"feature_count", features}};
        if (opts.routing) {
            // NOAA East alone exceeds the onboard default of 2 GiB.
            timed(opts.report, "routing", {opts.binary, "--prepare-routing-cached", "--cache-dir", cache,
                                           "--disk-cache-mib", "8192", "--offline"});
            timed(opts.report, "routing-verify", {opts.binary, "--verify-routing", "--cache-dir", cache, "--offline"});
            metrics.update(routingMetrics(cache / "routing.sqlite"));
        }
        item.update(metrics);
        writeText(opts.report / "metrics.json", metrics.dump());
    }
    if (item.at("type") != "vector") item.update(prepareSupport(opts.binary, cache, item));
}

void exportCache(const fs::path& cache, const fs::path& payload, const std::string& type) {
    std::vector<std::string> paths;
    if (type == "vector") {
        paths = {"features.sqlite", "chart-inventory.sqlite", "dataset-generations"};
        if (fs::is_regular_file(cache / "routing.sqlite")) paths.emplace_back("routing.sqlite");
        for (int i = 0; i < 4; ++i) paths.push_back("features.sqlite.part-" + std::to_string(i) + ".sqlite");
        for (auto name : {"noaa", "providers/openseamap"}) if (fs::exists(cache / name)) paths.emplace_back(name);
    } else if (type == "terrain") {
        paths = {"normalized-terrain-v3/pack.sqlite3", "normalized-terrain-v3/runs.txt"};
        if (fs::exists(cache/"normalized-terrain-v3/depths.sqlite"))
            paths.emplace_back("normalized-terrain-v3/depths.sqlite");
    } else if (type == "shapes") paths = {"basemap/prepared"};
    else if (type == "hydro") paths = {"hydro"};
    else throw std::runtime_error("Unknown pack type");
    for (auto& name : paths) {
        fs::create_directories((payload / name).parent_path());
        // Preserve any committed frames until the writer checkpoints the database.
        if (fs::is_regular_file(cache / name)) {
            for (auto suffix : {"-wal", "-shm", "-journal"}) {
                if (fs::exists(cache / (name + suffix)))
                    fs::rename(cache / (name + suffix), payload / (name + suffix));
            }
        }
        fs::rename(cache / name, payload / name);
    }
    for (auto& file : fs::recursive_directory_iterator(payload)) {
        if (file.is_symlink()) throw std::runtime_error("Symlink in prepared tree");
        if (!file.is_regular_file()) continue;
        auto ext = file.path().extension();
        if (ext == ".lease" || ext == ".lock" || ext == ".tmp" || ext == ".incoming") fs::remove(file.path());
    }
    fs::copy(root() / "LICENSES", payload / "LICENSES", fs::copy_options::recursive);
}

void build(const Options& opts, const fs::path& depthIndex = {}) {
#if !defined(__linux__) || !defined(__x86_64__)
    throw std::runtime_error("Production exporter requires Linux amd64");
#endif
    const Scratch scratch;
    const auto& work = scratch.path;
    const auto index = catalogue();
    Json item = index.at(opts.id);
    std::string generator;
    std::ifstream(root() / "generator.sha") >> generator;
    if (generator.size() != 40 || generator.find_first_not_of("0123456789abcdef") != generator.npos)
        throw std::runtime_error("Missing pinned generator");
    fs::create_directories(opts.report);
    auto data = snapshot(index, item, work);
    writeText(opts.report / "coverage.json", data.coverage.dump());
    writeText(opts.report / "expected.json", data.selected.dump());
    item.update(Json{
        {"generator", generator}, {"compatibility", "bbn-cache-1"}, {"sources", data.sources},
        {"feature_schema", 11}, {"inventory_schema", 5}, {"mesh_format", meshFormat}, {"terrain_schema", 3},
        {"portrayal_catalogue", "33cd0ac8bb883eb4484ab8c7e538f6701247e28ce02abd45326d50412bbbce6c"},
        {"safety_profile", {{"shallow_contour", 5}, {"safety_depth", 30}, {"safety_contour", 30}, {"deep_contour", 30}}},
        {"attribution", item.value("attribution", contents(root() / "LICENSES/credits.md"))}
    });
    // Virtual packs have no installed files. Carry their notice in the manifest itself.
    item["disclosure"] = item.at("type") == "virtual" ?
        "Provider acquisition only. No chart image rights are granted by this manifest. Check edition, datum and local terms before use. Not for navigation." :
        "Unofficial BBN derivative for evaluation. Not for navigation or safety at sea. Preserve source notices and attribution. See LICENSES in the installed pack.";
    if (data.sources.contains("noaa"))
        item["disclosure"] = item.at("disclosure").get<std::string>() +
            " Source: NOAA ENC https://charts.noaa.gov/ENCs/ENCs.shtml. Read and accept the NOAA User Agreement https://charts.noaa.gov/ENCs/Agreement.shtml before extracting or accessing the chart data through any software. "
            "BBN modifies these data. No official status or federal carriage compliance. Check current editions and survey dates.";
    if (opts.id == "brazil-raster")
        item["disclosure"] = "Brazilian Navy DHN/CHM. BBN downloads the chartcatalogs snapshot dated 2025-11-13. "
            "Commercial reproduction, compilation or derivation requires separate authorization. Check current editions and terms at https://www.marinha.mil.br/chm/dados-do-segnav/cartas-raster. Not for navigation.";
    if (opts.id == "peru-raster")
        item["disclosure"] = "Marina de Guerra del Peru, DHN and SEHINAV. No commercial reproduction, compilation or transaction in whole or in part. "
            "Check https://www.dhn.mil.pe/portal/cartas-raster and https://www.dhn.mil.pe/sehinav/index.php?seccion=carta_raster. Not for navigation.";
    if (data.sources.contains("iwls"))
        item["disclosure"]=contents(iwlsNoticePath())+"\nNot for navigation. Non-commercial evaluation only. No sale or profit. "
            "Canadian levels use the station datum. Do not combine with NOAA MLLW or use for safety decisions.";
    item["notice_sha256"] = Json::object();
    if (item.at("type") != "virtual")
        for (const auto& notice : fs::directory_iterator(root()/"LICENSES"))
            if (notice.is_regular_file())
                item["notice_sha256"][notice.path().filename().string()] = sha256(notice.path());
    Json fingerprints = Json::object();
    for (auto dir : {"tools", "LICENSES"}) {
        for (auto& file : fs::directory_iterator(root() / dir)) {
            // Release retention, CLI benchmarks and map/coverage utilities
            // do not change a prepared payload. Keep the codecs, generation
            // logic, shared headers and all distribution notices in the key.
            const auto name=file.path().filename();
            if (name=="publish.cpp" || name=="benchmark.cpp" || name=="region_map.cpp" ||
                name=="coverage_main.cpp") continue;
            const auto ext = file.path().extension();
            if (file.is_regular_file() && (ext == ".cpp" || ext == ".hpp" || ext == ".md"))
                fingerprints[file.path().lexically_relative(root()).generic_string()] = sha256(file.path());
        }
    }
    if (opts.routing && item.at("type") == "vector") item["routing_outline_schema"] = 1;
    writeText(work / "source.json", Json::array({item, fingerprints}).dump());
    const auto digest = sha256(work / "source.json");
    item["input_sha256"] = digest;
    if (opts.incremental) {
        const auto current = work / "current.json";
        try {
            fetch(catalogueUrl, current);
        } catch (const std::exception& e) {
            // Bootstrap or unavailable release metadata means a full build. Publication
            // independently requires an authenticated reading of the current release.
            std::cerr << "Prior catalogue unavailable. Rebuilding " << opts.id << ". " << e.what() << '\n';
            fs::remove(current);
        }
        if (fs::exists(current)) {
            const auto catalog = readJson(current);
            for (auto& old : catalog.at("packs")) {
                if (old.at("id") == opts.id && old.value("input_sha256", "") == digest &&
                    (item.at("type") != "hydro" || forecastCurrent(old, std::time(nullptr)))) {
                    writeText(opts.report / "unchanged", old.at("revision").get<std::string>());
                    std::cout << "Unchanged " << opts.id << '\n';
                    return;
                }
            }
        }
    }
    const auto revision = timestamp("%Y%m%d%H%M%S") + "-" + digest.substr(0, 12);
    item["revision"] = revision;
    fs::path payload;
    const bool compare = depthIndex.empty() && item.at("type")=="vector" && std::getenv("BBN_COMPARE") &&
                         std::string_view(std::getenv("BBN_COMPARE"))=="1";
    if (item.at("type") == "virtual") item["redistribution"] = false;
    else {
        if (item.at("type")=="terrain" && opts.id!="world-3d") {
            // Each runner has isolated storage. Prepare the companion from
            // the same upstream snapshot and use only its verified install.
            const auto charts=item.at("charts").get<std::string>();
            if (index.at(charts).at("type")!="vector" || index.at(charts).at("terrain")!=opts.id)
                throw std::runtime_error("Missing reciprocal chart definition");
            const auto path=work/"cache/normalized-terrain-v3/depths.sqlite";
            fs::create_directories(path.parent_path());
            const auto dir=work/"companion";
            fs::create_directories(dir/"dist");
            build({charts,opts.binary,dir/"dist",dir/"report"},path);
            const auto companion=readJson(dir/"report"/(charts+".manifest.json"));
            const auto group=item.at("collection").get<std::string>();
            if (companion.at("sources").at(group)!=data.sources.at(group))
                throw std::runtime_error("Chart source changed during terrain build");
            item["chart_inventory_sha256"]=sha256(dir/"report/installed.json");
            fs::remove_all(dir);
        }
        assemble(opts, work, data, item);
        if (compare) snapshots(opts.binary,opts.id,work/"cache",{},opts.report);
        payload = work / "payload";
        exportCache(work / "cache", payload, item.at("type").get<std::string>());
        // Both exports have moved their prepared files into the payload.
        // Release the source grids and polygons before compression, and
        // prevent the offline installation test from using raw inputs.
        if (item.at("type") == "terrain" || item.at("type") == "shapes")
            fs::remove_all(work / "cache");
    }
    fs::create_directories(opts.output);
    rusage before{}, after{};
    getrusage(RUSAGE_SELF, &before);
    const auto start = Clock::now();
    const auto manifest = packageForRelease(payload, item, opts.output);
    getrusage(RUSAGE_SELF, &after);
    writeText(opts.report / "compress.time",
        "wall=" + std::to_string(std::chrono::duration<double>(Clock::now() - start).count()) +
        " process_peak_kib=" + std::to_string(after.ru_maxrss) +
        " reads=" + std::to_string(after.ru_inblock - before.ru_inblock) +
        " writes=" + std::to_string(after.ru_oublock - before.ru_oublock) + "\n");
    const auto path = opts.output / (opts.id + ".manifest.json");
    if (!payload.empty()) {
        fs::remove_all(payload);
        const auto location = work / "relocated-海";
        std::vector<std::string> install{opts.binary, "--cache-dir", work / "cache", "--offline", "--packs-dir", location, "--install-pack", path};
        // Only the publisher's isolated round-trip test. End users consent independently.
        if (data.sources.contains("noaa") && data.sources.at("noaa").at("terms_sha256") == reviewedEncTerms())
            install.emplace_back("--accept-noaa-enc");
        timed(opts.report, "install", install);
        if (data.sources.contains("noaa") &&
            contents(opts.report / "install.log").find(contents(root() / "LICENSES/NOAA-ENC.txt")) == std::string::npos)
            throw std::runtime_error("Installed reader did not display the reviewed NOAA ENC agreement");
        timed(opts.report, "verify", {opts.binary, "--cache-dir", work / "cache", "--offline", "--packs-dir", location, "--verify-pack", opts.id});
        if (item.at("type") == "hydro") {
            verifyNoaaStations(location / opts.id / revision / "hydro/hydro.sqlite",work);
            verifyIwlsStations(location / opts.id / revision / "hydro/hydro.sqlite",work);
            const auto reopened = verifyHydro(location / opts.id / revision / "hydro", item.at("forecast_days").get<int>());
            for (const auto& [key, value] : reopened.items())
                if (manifest.at(key) != value) throw std::runtime_error("Installed hydro metadata mismatch for " + key);
        }
        if (item.at("type") == "terrain") {
            const auto folder=location / opts.id / revision / "normalized-terrain-v3";
            const auto installed=verifyTerrain(folder,terrainRuns(item.at("coverage"),item.at("maximum_zoom").get<int>()));
            for (const auto& [key,value]:installed.items())
                if (manifest.at(key)!=value) throw std::runtime_error("Installed terrain differs for "+key);
            writeText(opts.report / "installed.json",installed.dump());
            timed(opts.report, "decode", {opts.binary.parent_path() / "bbn-support-export", location,
                "check-terrain", folder / "runs.txt"});
        }
        if (item.at("type") == "vector") {
            const auto installed = verifyInventory(location / opts.id / revision, data.expected);
            writeText(opts.report / "installed.json", installed.dump());
            if (installed != readJson(opts.report / "prepared.json"))
                throw std::runtime_error("Installed inventory differs from prepared data");
            // PRs exercise extraction against every production chart pack
            // before the longer private terrain jobs can run on main.
            const auto* event=std::getenv("GITHUB_EVENT_NAME");
            if (!depthIndex.empty() || (event && std::string_view(event)=="pull_request")) {
                const auto output=depthIndex.empty()?work/"depths.sqlite":depthIndex;
                timed(opts.report,"depths",{opts.binary.parent_path()/"bbn-support-export",
                      location/opts.id/revision,"chart-depths",output});
                Query cells(output,"SELECT name,fingerprint FROM cells");
                Json indexed=Json::object();
                while (cells.next()) indexed[cells.text(0)]=cells.text(1);
                if (installed!=indexed) throw std::runtime_error("Depth index differs from installed inventory");
                auto details=chartDepthMetrics(output);
                if (opts.id=="noaa-lakes-rivers" && details.at("lake_cells")==0)
                    throw std::runtime_error("No Great Lakes datum planes");
                std::cout << opts.id << " depth index " << details.dump() << '\n';
                writeText(opts.report/"depths.json",details.dump());
            }
        }
        if (compare) snapshots(opts.binary,opts.id,work/"cache",location,opts.report);
    }
    fs::copy_file(path, opts.report / path.filename(), fs::copy_options::overwrite_existing);
    std::cout << opts.id << " " << revision << " download=" << manifest.at("compressed_size")
              << " installed=" << manifest.at("installed_size") << '\n';
    if (item.at("collection")=="europe" && item.at("type")=="vector" &&
        manifest.at("compressed_size").get<std::uint64_t>() >= 2000000000ULL)
        throw std::runtime_error(opts.id+" must be below 2 GB across all volumes");
}
} // namespace
} // namespace bbnpack::generation

int generate(int argc, char** argv) {
    using namespace bbnpack::generation;
    if (argc == 3 && std::string_view(argv[1]) == "audit") {
        std::cout << audit(catalogue(), argv[2]).dump(2) << '\n';
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "jobs") {
        std::cout << select(catalogue(), argv[2], utc().tm_wday).dump() << '\n';
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "noaa-lists") {
        const fs::path target = argv[2];
        fs::create_directories(target);
        noaaCatalogues(target / "ENCProdCat_19115.xml", target / "ENCProdCat.xml");
        return 0;
    }
    // Print the edition and update of every active chart that INDEX describes.
    if (argc == 4 && std::string_view(argv[1]) == "noaa-verify") {
        const fs::path lists = argv[2];
        const auto active = lists / "ENCProdCat.xml";
        bbnpack::verifyNoaaCatalogues(lists / "ENCProdCat_19115.xml", active);
        for (const auto& [id, edition] : bbnpack::verifyNoaaCatalogues(argv[3], active))
            std::cout << id << ' ' << edition << '\n';
        return 0;
    }
    if (argc < 2 || std::string_view(argv[1]) != "build")
        throw std::invalid_argument("Use jobs SELECTION or build --id ID --binary BINARY");
    Options opts;
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--incremental") opts.incremental = true;
        else if (arg == "--routing") opts.routing = true;
        else if (++i == argc) throw std::invalid_argument("Missing argument for " + arg);
        else if (arg == "--id") opts.id = argv[i];
        else if (arg == "--binary") opts.binary = fs::absolute(argv[i]);
        else if (arg == "--output") opts.output = fs::absolute(argv[i]);
        else if (arg == "--report") opts.report = fs::absolute(argv[i]);
        else throw std::invalid_argument("Unknown option " + arg);
    }
    if (opts.id.empty() || opts.binary.empty()) throw std::invalid_argument("--id and --binary required");
    build(opts);
    return 0;
}
