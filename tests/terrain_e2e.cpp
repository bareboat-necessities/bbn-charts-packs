// Local test only. The bundled grid exercises the complete Peru index without
// requesting any regional upstream products or creating releasable assets.
#include "common.hpp"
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
    const auto folder = "normalized-terrain-v3";
    const auto terrain = cache / folder;
    fs::create_directories(terrain);
    const auto index = terrain / "runs.txt";
    auto catalog = Json::parse(std::ifstream(root()/"regions/catalog.json"));
    Json meta;
    for (const auto& pack:catalog.at("packs"))
        if (pack.at("id")=="peru-3d") meta=pack;
    const auto spans=terrainRuns(meta.at("coverage"),12);
    std::ofstream stream(index);
    stream.exceptions(std::ios::failbit|std::ios::badbit);
    for (auto [z,y,first,last]:spans) stream << z << ' ' << y << ' ' << first << ' ' << last << '\n';
    stream.close();

    const auto start=Clock::now();
    run({exporter.string(),cache.string(),"terrain",index.string()});
    const auto exported=Clock::now();
    check(!fs::exists(terrain/"world.sqlite3"),"Redundant world cache generated");
    auto details=verifyTerrain(terrain,spans);
    std::string generator;
    std::ifstream(root()/"generator.sha") >> generator;
    meta.update(details);
    meta.update({{"generator",generator},{"compatibility","bbn-cache-1"},{"terrain_schema",3},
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
         (output/"peru-3d.manifest.json").string()});
    const auto installed=Clock::now();
    const auto moved=work.path/"海 moved";
    fs::rename(install,moved);
    run({viewer.string(),"--offline","--packs-dir",moved.string(),"--verify-pack","peru-3d"});
    const auto verified=Clock::now();
    const auto destination=moved/"peru-3d/local-test"/folder;
    run({exporter.string(),moved.string(),"check-terrain",(payload/folder/"runs.txt").string()});
    const auto decoded=Clock::now();
    check(details==verifyTerrain(destination,spans),"Relocation changed terrain coverage");
    for (const auto* name:{"pack.sqlite3","runs.txt"})
        check(sha256(payload/folder/name)==sha256(destination/name),"Installed payload bytes changed");

    auto seconds=[](auto elapsed) { return std::chrono::duration<double>(elapsed).count(); };
    std::cout << Json{{"tiles",details.at("terrain_tiles")},{"volumes",manifest.at("volumes").size()},
        {"installed_bytes",manifest.at("installed_size")},{"compressed_bytes",manifest.at("compressed_size")},
        {"export_s",seconds(exported-start)},{"verify_and_compress_s",seconds(packed-exported)},
        {"decode_s",seconds(decoded-verified)},{"install_s",seconds(installed-packed)},{"relocate_and_verify_s",seconds(verified-installed)}} << '\n';
}
} // namespace

int main(int argc,char** argv) try {
    if (argc!=3) throw std::invalid_argument("terrain_e2e CHARTPLOTTER BBN_SUPPORT_EXPORT");
    test(argv[1],argv[2]);
    return 0;
} catch (const std::exception& error) {
    std::cerr<<error.what()<<'\n';
    return 1;
}
