// Copyright (c) 2026 Mikhail Grushinskiy
#include "generation.hpp"
#include "audit.hpp"
#include "visual.hpp"
#include "coverage_geometry.hpp"

#include <zstd.h>
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace {
using namespace bbnpack::generation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void reject(auto&& action) {
    try {
        action();
    } catch (const std::exception&) {
        return;
    }
    throw std::runtime_error("Accepted invalid input");
}

std::vector<std::string> components(const std::string& label) {
    static constexpr std::string_view separator=" / ";
    std::vector<std::string> parts;
    std::size_t start=0;
    for (auto end=label.find(separator);end!=std::string::npos;end=label.find(separator,start)) {
        parts.push_back(label.substr(start,end-start));
        start=end+separator.size();
    }
    parts.push_back(label.substr(start));
    return parts;
}

// Blended tiles list every contributor and its edition in the same order.
// Each contribution needs its own review, never the combined label alone.
bool reviewedRelief(const std::string& id,const Json& layer,bool copernicus) {
    // Add a datum only with the review of the first pack that contains it.
    static const std::set<std::string> datums{"Approximate mean sea level","Approximate visual sea level","EGM2008",
        "regional:GEBCO:2026_NOMINAL_MSL","regional:NOAA:CRM:HAWAII_MSL","regional:NOAA:CRM:PUERTO_RICO_MSL"};
    if (!layer.is_array() || layer.size()!=3 || !datums.contains(layer.at(2).get<std::string>())) return false;
    const auto sources=components(layer.at(0).get<std::string>());
    const auto editions=components(layer.at(1).get<std::string>());
    if (sources.size()!=editions.size() || (id=="world-3d" && sources.size()!=1)) return false;
    for (std::size_t i=0;i<sources.size();++i) {
        const auto& source=sources[i];
        const auto& edition=editions[i];
        if (source=="GEBCO" && edition=="2026") continue;
        if (id=="world-3d") return false;
        if (source=="NOAA Coastal Relief Models" && edition=="2023 and 2025") continue;
        if ((source=="Copernicus GLO-30 Public" || source=="Copernicus GLO-90") &&
            copernicus && edition=="2021 (AWS COG)") continue;
        return false;
    }
    return true;
}

void relief() {
    const std::string id="noaa-pacific-3d", datum="Approximate visual sea level";
    const auto accepted=[&](const std::string& pack,const char* source,const char* edition,bool copernicus=true) {
        return reviewedRelief(pack,Json::array({source,edition,datum}),copernicus);
    };
    check(accepted(id,"GEBCO","2026"),"Rejected reviewed grid");
    check(accepted("world-3d","GEBCO","2026"),"Rejected worldwide grid");
    check(accepted(id,"Copernicus GLO-90 / NOAA Coastal Relief Models / GEBCO",
                   "2021 (AWS COG) / 2023 and 2025 / 2026"),"Rejected reviewed blend");
    check(!accepted(id,"GEBCO / Unknown grid","2026 / 2026"),"Accepted unreviewed blend input");
    check(!accepted(id,"Unknown grid / GEBCO","2026 / 2026"),"Accepted unreviewed leading input");
    check(!accepted(id,"GEBCO / Copernicus GLO-90","2021 (AWS COG) / 2026"),"Accepted misordered editions");
    check(!accepted(id,"GEBCO / Copernicus GLO-90","2026"),"Accepted missing edition");
    check(!accepted(id,"GEBCO","2026 / 2021 (AWS COG)"),"Accepted extra edition");
    check(!accepted(id,"GEBCO / ","2026 / 2026"),"Accepted empty input");
    check(!accepted(id,"GEBCO / GEBCO","2026 / 2025"),"Accepted unreviewed edition");
    check(!accepted(id,"GEBCO / Copernicus GLO-90","2026 / 2021 (AWS COG)",false),"Accepted unapproved Copernicus input");
    check(!accepted("world-3d","GEBCO / Copernicus GLO-90","2026 / 2021 (AWS COG)"),"Accepted worldwide blend");
    check(!reviewedRelief(id,Json::array({"GEBCO","2026"}),true),"Accepted missing datum");
    for (const char* label:{"","  ","Unknown datum"})
        check(!reviewedRelief(id,Json::array({"GEBCO","2026",label}),true),"Accepted unreviewed datum");
    check(!accepted(id,"NOAA Coastal Relief Models / GEBCO","2099 / 2026"),"Accepted unreviewed relief edition");
}

void rights() {
    std::string pin;
    std::ifstream(bbnpack::root()/"generator.sha") >> pin;
    const auto registry=readJson(bbnpack::root()/"reviews.json");
    check(registry.contains(pin),"Missing current generator review");
    for (const auto& review:registry) {
        const auto& required=review.at("source_requirements");
        const auto& decisions=review.at("source_reviews");
        // Retained evidence of builds with OSEA 6.
        const char* osea=&review!=&registry.at(pin) && decisions.contains("osea-v6") ? "osea-v6" : "osea-v7";
        auto packs=catalogue();
        // Retained evidence predating the Gulf split covers the original 31 definitions.
        if (&review!=&registry.at(pin) && !required.contains("noaa-gulf")) {
            packs.erase("noaa-gulf");
            packs.erase("noaa-gulf-3d");
        }
        // Retained evidence predating the split at 65 degrees north.
        if (&review!=&registry.at(pin) && !required.contains("osea-europe-norway-north")) {
            packs.erase("osea-europe-norway-north");
            packs.erase("osea-europe-norway-north-3d");
        }
        if (&review!=&registry.at(pin) && required.contains("noaa-west-north")) {
            for (std::string suffix:{"","-3d"}) {
                packs["noaa-west-north"+suffix]=packs.at("noaa-west"+suffix);
                packs.erase("noaa-west"+suffix);
                packs.erase("noaa-north"+suffix);
            }
        }
        if (&review!=&registry.at(pin) && required.contains("osea-europe-north")) {
            for (std::string suffix:{"","-3d"}) {
                for (std::string id:{"osea-europe-north","osea-europe-northwest","osea-africa-mideast"})
                    packs[id+suffix]=packs.at("osea-europe-norway"+suffix);
                for (std::string name:{"norway","straits","finland","britain","north-sea"})
                    packs.erase("osea-europe-"+name+suffix);
            }
        }
        check(required.size()==packs.size(),"Source requirements differ from catalogue");
        for (const auto& [id,pack]:packs.items()) {
            const auto& inputs=required.at(id);
            check(inputs.is_array() && !inputs.empty(),"Missing source requirements");
            const auto needs=[&](const char* name) {
                return std::find(inputs.begin(),inputs.end(),name)!=inputs.end();
            };
            const auto checkEurope=[&] {
                check(needs("pangaea-972152") && needs("pangaea-972153") && needs("gebco-2026") && needs("gmrt-2026"),
                      "Missing European grid review");
                const auto& catalogue=decisions.at(osea).at("catalogue_sha256").at("europe");
                for (auto key:{"no-kartverket-50m","fi-syke-2016","pangaea-938628",
                               "es-socib-2026","emodnet-dtm-2024","nl-rws-grids","bsh-terrain-2026",
                               "baw-trave-2023","trilawatt-2021","emodnet-hr-2026","shom-coastal-2026",
                               "infomar-2026","jncc-bassurelle-2013"})
                    check(needs(key) && decisions.at(key).at("catalogue_sha256")==catalogue,
                          "European depth review does not cover the active catalogue");
            };
            const auto checkAustralia=[&] {
                for (auto key:{"ga-australia-2026","ga-perth-2026","gebco-2026","ausseabed-grids-2026",
                               "ga-darwin-2012","csiro-estuaries-2025","imas-eez-2026","nsw-oeh-2015",
                               "victoria-nearshore-2009","gmrt-2026"})
                    check(needs(key),"Missing Australian depth review");
            };
            const auto checkJapan=[&] {
                for (auto key:{"nied-gttm-2020","gebco-2026","gmrt-2026"})
                    check(needs(key),"Missing Japanese depth review");
            };
            if (&review==&registry.at(pin) && pack.at("type")=="vector" && pack.at("collection")=="europe")
                checkEurope();
            if (&review==&registry.at(pin) && pack.at("type")=="terrain" && id!="world-3d") {
                // Mirror the exporter's quarter-degree acquisition halo, including
                // cross-provider regions. No rights decision follows from the ID alone.
                using namespace bbnpack::geo;
                auto area=read(pack.at("coverage"));
                auto halo=checked(GEOSBuffer_r(ctx(),area.get(),0.25,8));
                check(needs("osm-odbl") && needs("osmshp"),"Missing terrain basemap review");
                for (const auto& chart:packs) {
                    if (chart.at("type")!="vector" ||
                        !predicate(GEOSIntersects_r(ctx(),halo.get(),read(chart.at("coverage")).get()))) continue;
                    if (chart.at("collection")=="noaa")
                        check(needs("noaa-enc") && needs("noaa-public-download"),"Missing overlapped ENC review");
                    else check(needs(osea),"Missing overlapped OSEA review");
                    if (chart.at("collection")=="europe") checkEurope();
                    if (chart.at("collection")=="australia") checkAustralia();
                    if (chart.at("collection")=="japan") checkJapan();
                }
            }
            if (&review==&registry.at(pin) && pack.at("type")=="vector" && pack.at("collection")=="australia")
                checkAustralia();
            if (&review==&registry.at(pin) && pack.at("type")=="vector" && pack.at("collection")=="japan")
                checkJapan();
            if (id.starts_with("noaa-"))
                check(needs("noaa-enc") && needs("noaa-public-download"),"Missing recipient agreement review");
            if (id.starts_with("osea-"))
                check(needs(osea) && needs("osmshp"),"Missing base geography review");
            if (id.starts_with("osea-europe-") || id.starts_with("osea-africa-"))
                check(needs("pangaea-972152") && needs("pangaea-972153"),"Missing depth supplement review");
            for (const auto& key:inputs) {
                const auto& record=decisions.at(key.get<std::string>());
                check(record.at("terms_url").get<std::string>().starts_with("https://") &&
                      !record.at("scope").empty() && !record.at("conditions").empty(),"Missing decision evidence");
            }
        }
        for (const auto& [id,record]:review.at("packs").items()) {
            check(record.at("source_ids")==required.at(id) && !record.at("sources").empty(),
                  "Approval lacks exact source evidence");
            if (record.at("sources").contains("noaa"))
                check(decisions.at("noaa-public-download").at("decision")=="approved",
                      "Overlapping ENC data requires recipient agreement review");
            if (id.starts_with("osea-") || (id.ends_with("-3d") &&
                std::find(required.at(id).begin(),required.at(id).end(),osea)!=required.at(id).end())) {
                const auto& digests=decisions.at(osea).at("catalogue_sha256");
                bool reviewed=false;
                for (const auto& [region,source]:record.at("sources").items()) {
                    if (region=="shapes" || region=="maximum_zoom" || region=="refresh_week") continue;
                    if (region=="noaa" && id.ends_with("-3d")) {
                        check(decisions.at("noaa-enc").at("decision")=="approved","Unreviewed ENC overlap");
                        continue;
                    }
                    check(digests.at(region)==source.at("sha256"),"Unreviewed OSEA catalogue");
                    reviewed=true;
                }
                check(reviewed,"Missing OSEA source");
            }
            if (id=="world-shapes") {
                const auto& layers=record.at("basemap_sources");
                check(layers.size()==4 && record.at("sources").at("shapes").at("sha256")==
                      decisions.at("osmshp").at("catalogue_sha256"),"Unreviewed shoreline catalogue");
                for (auto level:{"low","medium","high","full"})
                    check(layers.at(level).at("version")=="2024.4" &&
                          layers.at(level).at("fingerprint").get<std::string>().size()==64,
                          "Unreviewed basemap source");
            }
            if (id.ends_with("-3d")) {
                const auto& layers=record.at("terrain_sources");
                check(layers.is_array() && !layers.empty(),"Missing terrain evidence");
                const bool copernicus=decisions.at("copernicus-dem").at("decision")=="approved";
                for (const auto& layer:layers)
                    check(reviewedRelief(id,layer,copernicus),"Unreviewed relief input");
            }
            for (const auto& key:required.at(id))
                check(decisions.at(key.get<std::string>()).at("decision")=="approved","Unresolved rights");
        }
    }
}

void schedule() {
    const auto packs = catalogue();
    for (const auto& pack : packs)
        check(pack.at("version") == bbnpack::packVersion, "Definition and writer versions differ");
    for (const auto& [id, item] : packs.items())
        check(bbnpack::hasSnapshots(id) == (item.at("type") == "vector"), "Unexpected visual test coverage");
    Ids ids;
    for (int day = 0; day < 7; ++day) {
        const auto selection = select(packs, "weekly", day);
        if (!day) check(selection.empty(), "Sunday must be reserved for maintenance");
        for (const auto& id : selection) ids.insert(id.get<std::string>());
    }
    check(ids.size() == packs.size(), "Incomplete schedule");
    check(select(packs, "europe", 1).size() == 16, "European selection");
    check(select(packs, "region:noaa-east", 1).size() == 2, "Regional selection");
    check(select(packs, "region:noaa-gulf", 1).size() == 2, "Gulf selection");
    check(select(packs, "noaa", 1).size() == 12, "Six NOAA regions and matching terrain");
    check(select(packs, "terrain", 1).size() == 19, "Terrain selection");
    check(select(packs, "region:world-shapes", 1) == Json::array({"world-shapes","world-3d"}), "World terrain selection");
    check(select(packs, "osea-japan", 1) == Json::array({"osea-japan"}), "Single selection");
    reject([&]{ select(packs, "../typo", 1); });
}

void assets(const fs::path& dir) {
    writeText(dir / "test", "test");
    const auto checksum = bbnpack::sha256(dir / "test");
    const auto name = checksum + ".pack";
    const auto file = dir / "charts.json.zst", packs = dir / "packs";
    fs::create_directory(packs);
    // Two depths share one file of the same square.
    fs::create_directory(dir / "depths");
    writeText(dir / "depths/part", "deep");
    writeText(dir / "shared", "XXdeepshallow");
    const auto shared = bbnpack::sha256(dir / "shared") + ".depth", deep = bbnpack::sha256(dir / "depths/part");
    const Json depth{{"pack", shared}, {"offset", 2}, {"bytes", 4}, {"sha256", deep}};
    Json catalog{{"format", 7}, {"schema", 7}, {"coveragePolicy", 3},
                 {"releases", {{"charts", std::string(bbnpack::oseaBase) + "tiles-japan-v7-"}}}};
    catalog["tiles"] = Json::array({Json{{"pack", name}, {"length", 1}}, Json{{"pack", name}, {"length", 3}, {"depth", depth}}});
    catalog["assets"][name] = {{"square", "n30-e135"}, {"bytes", 4}, {"sha256", checksum}, {"band", 4}};
    catalog["assets"][shared] = {{"square", "n30-e135"}, {"bytes", 13}, {"kind", "depth"},
                                 {"sha256", bbnpack::sha256(dir / "shared")}};
    const auto save = [&](const Json& value, std::string tail = {}) {
        const auto text = value.dump();
        std::string packed(ZSTD_compressBound(text.size()), '\0');
        packed.resize(ZSTD_compress(packed.data(), packed.size(), text.data(), text.size(), 3));
        writeText(file, packed + tail);
    };
    save(catalog);
    const auto parsed = bbnpack::oseaCatalogue(file);
    check(parsed.at("tiles")[1].at("offset") == 1 && parsed.at("assets").at(shared).at("url") ==
          std::string(bbnpack::oseaBase) + "tiles-japan-v7-n30-e135/" + shared, "Lost an implied offset or address");
    // The frame of a signature follows the catalogue.
    save(catalog, std::string("\x50\x2a\x4d\x18\x04\0\0\0sign", 12));
    check(bbnpack::oseaCatalogue(file) == parsed, "A signature changed the catalogue");
    save(catalog, "tail");
    reject([&]{ bbnpack::oseaCatalogue(file); });
    save(catalog);
    fs::copy_file(dir / "shared", dir / "depths" / shared);
    writeText(packs / name, "bad!");
    reject([&]{ fetchOsea(file, packs, {name}); });
    writeText(packs / name, "test");
    fetchOsea(file, packs, {name});
    check(bbnpack::sha256(packs / (deep + ".depth.pack")) == deep &&
          std::distance(fs::directory_iterator(packs), {}) == 2, "A pack needs its own depths and nothing else");
    reject([&]{ fetchOsea(file, packs, {"unknown"}); });
    const auto broken = [&](auto change) {
        auto copy = catalog;
        change(copy);
        save(copy);
        reject([&]{ fetchOsea(file, packs, {name}); });
    };
    broken([](Json& c) { c["progress"]["complete"] = false; });
    broken([](Json& c) { c["format"] = 6; });
    broken([](Json& c) { c["tiles"][1]["depth"]["offset"] = 10; });
    broken([](Json& c) { c["tiles"][1]["depth"]["offset"] = 3; });
    broken([](Json& c) { c["tiles"][1]["length"] = 4; });
    broken([&](Json& c) { c["assets"][shared]["square"] = "n30-e120"; });
    broken([&](Json& c) { c["assets"][name]["square"] = "../n30"; });
    broken([](Json& c) { c["releases"]["charts"] = "https://example.org/tiles-japan-v7-"; });
}

void installedUnion(const fs::path& dir) {
    Json index;
    const Json coverage = {{"source_sha256", "release"}, {"unassigned", 0}, {"assigned", 2},
        {"regional_counts", {{"north", 2}, {"south", 2}}}, {"eligible", 3}, {"shared_references", 1},
        {"collection_bands", {{"1", 3}}}, {"inventory_sha256", identityHash({"a", "b", "c"})}};
    for (std::string id : {"north", "south"}) {
        index[id] = {{"type", "vector"}, {"collection", "europe"}};
        const auto root = dir / ("report-" + id);
        fs::create_directory(root);
        Json manifest = {{"id", id}, {"generator", "compiler"}, {"type", "vector"}, {"chart_count", 2}};
        manifest["sources"]["europe"]["sha256"] = "release";
        writeText(root / (id + ".manifest.json"), manifest.dump());
        writeText(root / "coverage.json", Json{{"europe", coverage}}.dump());
        Json records = {{"openseamap:b", std::string(64, 'b')}, {id == "north" ? "openseamap:a" : "openseamap:c", std::string(64, 'a')}};
        writeText(root / "prepared.json", records.dump());
        writeText(root / "installed.json", records.dump());
    }
    check(audit(index, dir).at("europe").at("unique_installed") == 3, "Shared identity not deduplicated");
    const auto south = dir / "report-south";
    const auto manifest = south / "south.manifest.json";
    auto changed = readJson(manifest);
    changed["sources"]["europe"]["generation"] = "newer";
    writeText(manifest, changed.dump());
    reject([&]{ audit(index, dir); });
    changed["sources"]["europe"].erase("generation");
    writeText(manifest, changed.dump());
    auto records = readJson(south / "installed.json");
    // The counts and source are unchanged, and each region agrees with
    // its own preparation. A different revision of b must still fail.
    records["openseamap:b"] = std::string(64, 'c');
    writeText(south / "installed.json", records.dump());
    writeText(south / "prepared.json", records.dump());
    reject([&]{ audit(index, dir); });
    records["openseamap:b"] = std::string(64, 'b');
    writeText(south / "prepared.json", records.dump());
    records.erase("openseamap:c");
    records["openseamap:unexpected"] = std::string(64, 'a');
    writeText(south / "installed.json", records.dump());
    reject([&]{ audit(index, dir); });
    writeText(south / "prepared.json", records.dump());
    reject([&]{ audit(index, dir); }); // same counts, wrong union
}


void inventory(const fs::path& dir) {
    sqlite3* db{};
    check(sqlite3_open((dir / "chart-inventory.sqlite").c_str(), &db) == SQLITE_OK, "Open fixture");
    check(sqlite3_exec(db, R"(
        CREATE TABLE head(collection, identity, active);
        CREATE TABLE revision(id, generation_manifest, fingerprint);
        INSERT INTO head VALUES('installed', 'chart', 1);
        INSERT INTO revision VALUES(1,'dataset-generations/digest/p/18-0f','digest');
    )", nullptr, nullptr, nullptr) == SQLITE_OK, "Create fixture");
    reject([&]{ verifyInventory(dir, {"chart"}); });
    const auto meshes = dir / "dataset-generations/digest/p";
    fs::create_directories(meshes);
    writeText(meshes / "18-0f", "manifest");
    writeText(meshes / "16-0f", "manifest");
    check(verifyInventory(dir, {"chart"}) == Json{{"chart", "digest"}}, "Inventory mismatch");
    reject([&]{ verifyInventory(dir, {"chart", "missing"}); });
    reject([&]{ verifyInventory(dir, {"other"}); });
    check(sqlite3_exec(db, "UPDATE revision SET generation_manifest='dataset-generations/digest/p/16-0f'",
          nullptr, nullptr, nullptr) == SQLITE_OK, "Update fixture");
    reject([&]{ verifyInventory(dir, {"chart"}); });
    sqlite3_close(db);
}
} // namespace

// Each encoding can return a different release of either NOAA file.
void noaaCopies(const fs::path& work) {
    const auto polygons = work / "noaa.xml", active = work / "active.xml";
    using Releases = std::map<std::string, std::pair<int, int>>;
    const auto match = [&](const Releases& served) {
        std::atomic<int> downloads = 0;
        matchingCatalogues(polygons, active, [&](const fs::path& file, const std::string& encoding, const fs::path& target) {
            ++downloads;
            const auto [area, list] = served.at(encoding);
            if (file == active) {
                writeText(target, "<root><cell><name>US1TEST1</name><edtn>1</edtn><updn>" + std::to_string(list) +
                          "</updn><status>Active</status></cell></root>");
            } else {
                writeText(target, R"(<doc xmlns:gml="http://www.opengis.net/gml/3.2"><MD_DataIdentification>
                    <citation><CI_Citation><title>US1TEST1</title><edition>1.)" + std::to_string(area) +
                    R"(</edition></CI_Citation></citation><EX_BoundingPolygon><gml:Polygon><gml:exterior><gml:posList>
                    51 179 52 179 52 -179 51 -179 51 179</gml:posList></gml:exterior></gml:Polygon></EX_BoundingPolygon>
                    </MD_DataIdentification></doc>)");
            }
        });
        const auto release = [](const fs::path& file, const std::string& before) {
            std::ifstream input(file);
            const std::string text{std::istreambuf_iterator<char>(input), {}};
            return text.at(text.find(before) + before.size()) - '0';
        };
        const int chosen = release(polygons, "<edition>1.");
        check(chosen == release(active, "<updn>"), "Catalogues of different releases");
        return std::pair(chosen, downloads.load());
    };
    check(match({{"", {5, 5}}}) == std::pair(5, 2), "Matching copies need one download each");
    check(match({{"", {5, 4}}, {"gzip", {4, 4}}}) == std::pair(4, 4), "Second copies ignored");
    check(match({{"", {5, 4}}, {"gzip", {3, 5}}}) == std::pair(5, 4), "New list not matched with the first polygons");
    check(match({{"", {4, 5}}, {"gzip", {3, 2}}, {"br", {5, 6}}}) == std::pair(5, 6), "Third copies ignored");
    reject([&]{ match({{"", {5, 4}}, {"gzip", {5, 4}}, {"br", {5, 4}}}); });
}

int main(int argc,char** argv) {
    if(argc>1 && std::string_view(argv[1])=="measure-child") {
        try { return bbnpack::measureChild(argc,argv); }
        catch(const std::exception&) { return 1; }
    }
    relief();
    rights();
    schedule();
    check(bbnpack::retryHttp("https://www.charts.noaa.gov/ENCs/ENCProdCat_19115.xml", 404) &&
          bbnpack::retryHttp("https://www.charts.noaa.gov/ENCs/ENCProdCat.xml", 404) &&
          !bbnpack::retryHttp("https://www.charts.noaa.gov/ENCs/missing.zip", 404) &&
          !bbnpack::retryHttp("https://www.charts.noaa.gov/ENCs/ENCProdCat.xml", 403) &&
          bbnpack::retryHttp("https://example.org", 429), "Unexpected HTTP retry policy");
    auto work = (fs::temp_directory_path() / "bbnpak-test-XXXXXX").string();
    if (!mkdtemp(work.data())) throw std::runtime_error("Cannot create test directory");
    try {
        noaaCopies(work);
        const auto log=fs::path(work)/"phase.log";
        const auto metrics=fs::path(work)/"phase.time";
        // The short-lived echo and false children must not inherit this peak.
        std::vector<char> resident(96U<<20,1);
        bbnpack::runTimed({"echo","two words"},log,metrics);
        std::string line;
        std::getline(std::ifstream(log),line);
        check(line=="two words","Timed process lost output");
        for (int pass=0;pass<2;++pass) {
            if (pass) {
                fs::remove(metrics);
                reject([&]{bbnpack::runTimed({"false"},log,metrics);});
            }
            std::getline(std::ifstream(metrics),line);
            check(line.starts_with("wall=") && line.find(" rss_kib=")!=line.npos &&
                  line.find(" reads=")!=line.npos && line.find(" writes=")!=line.npos,
                  "Missing child resource measurements");
            check(std::stoull(line.substr(line.find(" rss_kib=")+9)) < resident.size()/1024,
                  "Timed child inherited generator memory");
        }
        {
            const auto index = fs::path(work) / "routing.sqlite";
            sqlite3* db = nullptr;
            check(sqlite3_open(index.c_str(), &db) == SQLITE_OK, "Open routing test database");
            auto run = [&](const char* sql) {
                check(sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == SQLITE_OK, "Write routing fixture");
            };
            run("CREATE TABLE outlines_v1(key TEXT)");
            reject([&] { routingMetrics(index); });
            run("DROP TABLE outlines_v1; PRAGMA user_version=5;"
                "CREATE TABLE sources(id INTEGER PRIMARY KEY,fingerprint TEXT);INSERT INTO sources VALUES(1,'chart');"
                "CREATE TABLE geometry(source INTEGER,hash INTEGER,outline BLOB,mesh BLOB,triangles INTEGER,checksum INTEGER);"
                "INSERT INTO geometry VALUES(1,1,zeroblob(17),zeroblob(15),2,42)");
            auto metrics = routingMetrics(index);
            check(metrics.at("routing_triangles")==2 && metrics.at("routing_mesh_bytes")==15 &&
                  metrics.at("routing_outline_bytes")==17, "Wrong compact geometry metrics");
            run("UPDATE geometry SET mesh=zeroblob(14)");
            reject([&] { routingMetrics(index); });
            sqlite3_close(db);
        }
        installedUnion(work);
        assets(work);
        inventory(work);
    } catch (...) {
        fs::remove_all(work);
        throw;
    }
    fs::remove_all(work);
    std::cout << "Schedule, inventory and OSEA integrity tests passed\n";
}
