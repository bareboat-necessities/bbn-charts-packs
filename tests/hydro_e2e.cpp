// Copyright (c) 2026 Mikhail Grushinskiy
// Non-publishing NOAA and CHS pilot. Only aggregate measurements may leave this job.
#include "generation.hpp"
#include "package.hpp"
#include "support.hpp"

#include <iostream>
#include <sys/resource.h>

namespace {
using namespace bbnpack::generation;
using Clock = std::chrono::steady_clock;

struct Scratch {
    fs::path path;
    Scratch() {
        auto name = (fs::temp_directory_path()/"bbn-coops-XXXXXX").string();
        if (!mkdtemp(name.data())) throw std::runtime_error("Cannot create hydro workspace");
        path=name;
    }
    ~Scratch() {
        std::error_code ignored;
        fs::remove_all(path,ignored);
    }
};
}

int main(int argc, char** argv) try {
    if (argc!=3) throw std::invalid_argument("hydro_e2e CHARTPLOTTER EXPORTER");
    const Scratch work;
    const auto cache = work.path/"cache", output = work.path/"volumes";
    const auto initial = work.path/"installed", moved = work.path/"海 relocated";
    const auto start = Clock::now();
    bbnpack::run({argv[2],cache,"hydro-pilot","90"});
    const auto inventory=work.path/"iwls.json";
    bbnpack::fetch(std::string(bbnpack::iwlsStations),inventory,16u<<20);
    Json sites=Json::array();
    const auto stations=readJson(inventory);
    for (const auto& row:stations)
        if (row.at("code")=="00490" || row.at("code")=="04315") sites.push_back(row);
    if (sites.size()!=2) throw std::runtime_error("Canadian pilot inventory changed");
    writeText(inventory,sites.dump());
    fs::copy_file(bbnpack::iwlsNoticePath(),cache/"hydro/CHS-NOTICE.txt");
    bbnpack::run({argv[2],cache,"iwls-snapshot","90",work.path});
    const auto exported = Clock::now();
    auto details = bbnpack::verifyHydro(cache/"hydro",90);
    if (details.at("station_counts")!=Json{{"0",2},{"1",2},{"2",2}} || details.at("unavailable")!=0)
        throw std::runtime_error("Incomplete NOAA and IWLS pilot");
    auto meta = catalogue().at("tides-currents");
    std::string generator;
    std::ifstream(bbnpack::root()/"generator.sha") >> generator;
    meta.update(details);
    meta.update({{"revision","pilot-only"},{"generator",generator},{"compatibility","bbn-cache-5"},
                 {"sources",{{"pilot","NOAA CO-OPS + CHS IWLS"}}},{"attribution","NOAA CO-OPS and CHS IWLS. Bareboat Necessities. Not for navigation."}});
    std::ifstream notice(bbnpack::iwlsNoticePath());
    meta["disclosure"]=std::string(std::istreambuf_iterator<char>(notice),{});
    const auto manifest = bbnpack::package(cache,meta,output,9,8192);
    const auto packed = Clock::now();
    if (manifest.at("volumes").size()<2) throw std::runtime_error("Expected split forecast volumes");
    fs::remove_all(cache);
    const auto beforeInstall = Clock::now();
    bbnpack::run({argv[1],"--offline","--packs-dir",initial,"--install-pack",output/"tides-currents.manifest.json"});
    const auto installed = Clock::now();
    fs::rename(initial,moved);
    fs::remove_all(output);
    bbnpack::run({argv[1],"--offline","--packs-dir",moved,"--verify-pack","tides-currents"});
    if (bbnpack::verifyHydro(moved/"tides-currents/pilot-only/hydro",90)!=details)
        throw std::runtime_error("Hydro products changed during relocation");
    const auto verified = Clock::now();
    bbnpack::run({argv[2],moved,"check-hydro-pilot",work.path/"empty"});
    const auto queried = Clock::now();
    rusage usage{};
    if (getrusage(RUSAGE_CHILDREN,&usage)) throw std::runtime_error("Missing hydro resource usage");
    auto seconds=[](auto d){return std::chrono::duration<double>(d).count();};
    std::cout << Json{{"pilot","NOAA CO-OPS + CHS IWLS"},{"forecast_days",90},{"stations",details.at("station_counts")},
        {"compressed_bytes",manifest.at("compressed_size")},{"installed_bytes",manifest.at("installed_size")},
        {"volumes",manifest.at("volumes").size()},{"acquire_and_prepare_s",seconds(exported-start)},
        {"verify_and_package_s",seconds(packed-exported)},{"install_s",seconds(installed-beforeInstall)},
        {"relocate_cleanup_verify_s",seconds(verified-installed)},{"offline_query_process_s",seconds(queried-verified)},
        {"child_peak_kib",usage.ru_maxrss}} << '\n';
    return 0;
} catch(const std::exception& error) {
    std::cerr<<"hydro_e2e: "<<error.what()<<'\n';
    return 1;
}
