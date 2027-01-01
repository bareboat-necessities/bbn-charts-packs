// Copyright (c) 2026 Mikhail Grushinskiy
// Local test only. The bundled grid exercises a New York subset without
// requesting any regional upstream products or creating releasable assets.
#include "common.hpp"
#include "generation.hpp"
#include "digest.hpp"
#include <map>
#include <vector>
#include "package.hpp"
#include "support.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
namespace fs = std::filesystem;
using namespace bbnpack;
using Json = nlohmann::json;
using Clock = std::chrono::steady_clock;

struct Workspace {
    fs::path path = fs::temp_directory_path() / ("bbn-terrain-e2e-" +
        std::to_string(Clock::now().time_since_epoch().count()));
    Workspace() {
        if (!fs::create_directory(path)) throw std::runtime_error("Cannot create test workspace");
    }
    ~Workspace() {
        std::error_code ignored;
        fs::remove_all(path,ignored);
    }
};

void check(bool condition, const char* reason) {
    if (!condition) throw std::runtime_error(reason);
}

void test(const fs::path& viewer, const fs::path& exporter) {
    const Workspace work;
    const auto cache = work.path / "cache";
    const auto folder = "normalized-terrain-v5";
    const auto terrain = cache / folder;
    fs::create_directories(terrain);
    const auto index = terrain / "runs.txt";
    auto catalog = Json::parse(std::ifstream(root()/"regions/catalog.json"));
    Json meta;
    for (const auto& pack:catalog.at("packs"))
        if (pack.at("id")=="noaa-east-3d") meta=pack;
    // Bound the high-resolution synthetic test. The cohort below uses the full mask.
    meta["coverage"] = Json::parse(R"({"type":"MultiPolygon","coordinates":[[[[-75,39],[-73,39],[-73,41],[-75,41],[-75,39]]]]})");
    const auto spans=terrainRuns(meta.at("coverage"),12);
    std::ofstream stream(index);
    stream.exceptions(std::ios::failbit|std::ios::badbit);
    for (auto [z,y,first,last]:spans) stream << z << ' ' << y << ' ' << first << ' ' << last << '\n';
    stream.close();

    // Check that the pinned exporter implements batch acquisition. Planning
    // a repeated window must leave its per-provider inventory unchanged.
    const auto windows=work.path/"windows.txt";
    auto plan=[&](int copies) {
        std::ofstream out(windows);
        for (int i=0; i<copies; ++i) out << "-74 40 -71 43\n";
        out.close();
        const auto result=capture({exporter.string(),cache.string(),"terrain-plan",windows.string()});
        const auto first=result.find("unique=");
        check(first!=std::string::npos && result.find("gebco=")!=std::string::npos,"Missing provider plan");
        return result.substr(first);
    };
    const auto once=plan(1);
    check(once==plan(2),"Repeated windows changed the provider inventory");

    // A region can be wider than the exporter's queue for its workers. One row
    // around the world has eight times as many blocks as four workers may queue.
    const auto wide=work.path/"wide"/folder;
    fs::create_directories(wide);
    std::vector<TerrainRun> rows;
    std::ofstream wideIndex(wide/"runs.txt");
    for (int z=0; z<=12; ++z) {
        rows.push_back({z,1500>>(12-z),0,(1<<z)-1});
        wideIndex << z << ' ' << rows.back().row << " 0 " << rows.back().last << '\n';
    }
    wideIndex.close();
    run({exporter.string(),wide.parent_path().string(),"terrain",(wide/"runs.txt").string()});
    check(verifyTerrain(wide,rows).at("terrain_tiles")==8191,"Incomplete wide region");

    const auto start=Clock::now();
    run({exporter.string(),cache.string(),"terrain",index.string()});
    const auto exported=Clock::now();
    check(!fs::exists(terrain/"world.sqlite3"),"Redundant world cache generated");
    auto details=verifyTerrain(terrain,spans);
    std::string generator;
    std::ifstream(root()/"generator.sha") >> generator;
    meta.update(details);
    meta.update({{"generator",generator},{"compatibility","bbn-cache-5"},{"terrain_schema",3},
                 {"sources",{{"fixture","bundled GEBCO"}}},{"revision","local-test"},
                 {"attribution","GEBCO. Local automated test only. Unsafe for navigation."}});
    const auto payload = work.path/"payload";
    fs::create_directories(payload/folder);
    for (const auto* name:{"pack.sqlite3","runs.txt"}) fs::rename(terrain/name,payload/folder/name);
    const auto output=work.path/"dist";
    // Force a multipart download on this modest fixture.
    const auto manifest=package(payload,meta,output,9,256*1024);
    check(manifest.at("volumes").size()>1,"Expected multipart fixture");
    const auto packed=Clock::now();
    const auto install=work.path/"installed";
    run({viewer.string(),"--offline","--packs-dir",install.string(),"--install-pack",
         (output/"noaa-east-3d.manifest.json").string()});
    const auto installed=Clock::now();
    const auto moved=work.path/"海 moved";
    fs::rename(install,moved);
    run({viewer.string(),"--offline","--packs-dir",moved.string(),"--verify-pack","noaa-east-3d"});
    const auto verified=Clock::now();
    const auto destination=moved/"noaa-east-3d/local-test"/folder;
    run({exporter.string(),moved.string(),"check-terrain",(payload/folder/"runs.txt").string()});
    const auto decoded=Clock::now();
    check(details==verifyTerrain(destination,spans),"Relocation changed terrain coverage");
    for (const auto* name:{"pack.sqlite3","runs.txt"})
        check(sha256(payload/folder/name)==sha256(destination/name),"Installed payload bytes changed");

    // Corruption of coverage metadata alone must never replace a working revision.
    auto rejectUpdate = [&](const char* key, Json value, const char* diagnostic) {
        auto altered=manifest;
        altered["revision"]="bad-update";
        altered[key]=std::move(value);
        const auto file=output/"noaa-east-3d.manifest.json";
        std::ofstream(file)<<altered;
        const auto log=work.path/"rejection.log";
        bool refused=false;
        try {
            run({viewer.string(),"--offline","--packs-dir",moved.string(),"--install-pack",file.string()},log);
        } catch (const std::runtime_error&) {
            std::ifstream stream(log);
            std::string line;
            while (std::getline(stream,line)) if (line.find(diagnostic)!=std::string::npos) refused=true;
        }
        check(refused,"Installer accepted invalid terrain coverage or failed unexpectedly");
        check(!fs::exists(moved/"noaa-east-3d/bad-update"),"Rejected terrain revision was published");
        run({viewer.string(),"--offline","--packs-dir",moved.string(),"--verify-pack","noaa-east-3d"});
    };
    rejectUpdate("maximum_zoom",11,"Terrain depth differs");
    rejectUpdate("terrain_index_sha256",std::string(64,'0'),"Wrong terrain coverage index");
    auto counts=manifest.at("tiles_per_zoom");
    counts[12]=counts.at(12).get<std::uint64_t>()+1;
    rejectUpdate("tiles_per_zoom",counts,"Incomplete terrain index");

    auto seconds=[](auto elapsed) { return std::chrono::duration<double>(elapsed).count(); };
    std::cout << Json{{"tiles",details.at("terrain_tiles")},{"volumes",manifest.at("volumes").size()},
        {"installed_bytes",manifest.at("installed_size")},{"compressed_bytes",manifest.at("compressed_size")},
        {"export_s",seconds(exported-start)},{"verify_and_compress_s",seconds(packed-exported)},
        {"decode_s",seconds(decoded-verified)},{"install_s",seconds(installed-packed)},{"relocate_and_verify_s",seconds(verified-installed)}} << '\n';
}

// Generate each mask independently. At a shared coordinate, the same
// offline source must give identical compressed sample bytes. Zoom 7
// bounds this fixture without changing the production zoom or masks.
void cohort(const fs::path& viewer, const fs::path& exporter) {
    const Workspace work;
    const auto output = work.path / "volumes";
    const auto folder = "normalized-terrain-v5";
    const auto catalog = Json::parse(std::ifstream(root()/"regions/catalog.json"));
    std::string generator;
    std::ifstream(root()/"generator.sha") >> generator;
    std::vector<std::string> ids;
    std::map<std::string,std::string> fingerprints;
    std::size_t total{};
    for (auto meta : catalog.at("packs")) {
        if (meta.at("type")!="terrain") continue;
        const auto id = meta.at("id").get<std::string>();
        ids.push_back(id);
        const auto cache = work.path/id;
        const auto terrain = cache/folder;
        fs::create_directories(terrain);
        const auto index = terrain/"runs.txt";
        const auto spans = terrainRuns(meta.at("coverage"),id=="world-3d" ? 9 : 7);
        std::ofstream stream(index);
        stream.exceptions(std::ios::failbit | std::ios::badbit);
        for (auto [z,y,first,last] : spans) stream << z << ' ' << y << ' ' << first << ' ' << last << '\n';
        stream.close();
        const auto begin=Clock::now();
        run({exporter.string(),cache.string(),"terrain",index.string()});
        const auto exported=Clock::now();
        meta.update(verifyTerrain(terrain,spans));
        meta.update({{"generator",generator},{"compatibility","bbn-cache-5"},{"terrain_schema",3},
                     {"sources",{{"fixture","bundled GEBCO"}}},{"revision","local-test"},
                     {"attribution","GEBCO fixture only. Unsafe for navigation."}});
        const auto manifest=package(cache,meta,output,6,32*1024*1024);
        if (id=="world-3d") {
            check(manifest.at("terrain_tiles")==349525,"Incomplete worldwide pyramid");
            std::cout << Json{{"id",id},{"compressed_bytes",manifest.at("compressed_size")},
                {"installed_bytes",manifest.at("installed_size")},{"volumes",manifest.at("volumes").size()},
                {"export_s",std::chrono::duration<double>(exported-begin).count()},
                {"verify_and_compress_s",std::chrono::duration<double>(Clock::now()-exported).count()}} << std::endl;
        }
        fs::remove(terrain/"pack.sqlite3");
    }
    check(ids.size()==19,"Missing terrain regions");
    const auto install = work.path/"installed";
    run({viewer.string(),"--offline","--packs-dir",install.string(),"--install-pack-dir",output.string()});
    const auto moved = work.path/"海 relocated";
    fs::rename(install,moved);
    run({viewer.string(),"--offline","--packs-dir",moved.string(),"--verify-packs"});
    for (const auto& id : ids) {
        const auto terrain = moved/id/"local-test"/folder;
        run({exporter.string(),moved.string(),"check-terrain",(work.path/id/folder/"runs.txt").string()});
        generation::Query rows(terrain/"pack.sqlite3",
            "SELECT printf('%d/%d/%d',zoom,x,y),hex(samples) FROM terrain_tiles");
        while (rows.next()) {
            const auto key = rows.text(0);
            const auto samples = rows.text(1);
            check(!samples.empty(),"Empty terrain tile");
            Digest digest;
            digest.add(samples.data(),samples.size());
            const auto hash = digest.finish();
            if (fingerprints.emplace(key,hash).first->second!=hash)
                throw std::runtime_error("Conflicting shared terrain tile "+key+" in "+id);
            ++total;
        }
    }
    check(total>fingerprints.size(),"No shared terrain tiles exercised");
    std::cout << Json{{"regions",ids.size()},{"tiles",total},{"unique_tiles",fingerprints.size()},
        {"shared_references",total-fingerprints.size()},{"regional_zoom",7},{"world_zoom",9}} << '\n';
}
} // namespace

int main(int argc,char** argv) try {
    if (argc!=3) throw std::invalid_argument("terrain_e2e CHARTPLOTTER BBN_SUPPORT_EXPORT");
    test(argv[1],argv[2]);
    cohort(argv[1],argv[2]);
    return 0;
} catch (const std::exception& error) {
    std::cerr<<error.what()<<'\n';
    return 1;
}
