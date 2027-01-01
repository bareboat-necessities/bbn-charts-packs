// Copyright (c) 2026 Mikhail Grushinskiy
#include "generation.hpp"
#include "package.hpp"
#include <format>
#include <iostream>

using namespace bbnpack;
using namespace bbnpack::generation;

namespace {
constexpr auto url="https://flaterco.com/files/xtide/harmonics-dwf-20251228-free.tar.xz";
constexpr auto archiveHash="7639d4bb8311a66d75e1de45c69c908c46b26b24c6a305c0050b6cc16933f980";
constexpr auto tcdHash="33f97cb73ac25a0fec273950c0b85ff55ddbe7edf4448e80ea8d5b3d59b0aeb1";
void verify(const fs::path& path) {
    sqlite3* raw{};
    const int status=sqlite3_open_v2(path.c_str(),&raw,SQLITE_OPEN_READONLY,nullptr);
    std::unique_ptr<sqlite3,decltype(&sqlite3_close)> db(raw,sqlite3_close);
    if (status!=SQLITE_OK) throw std::runtime_error("Cannot reopen harmonic data");
    sqlite3_stmt* stmt{};
    const char* sql=R"(SELECT
        (SELECT count(*) FROM stations JOIN bounds USING(id) JOIN harmonic_sites USING(id))=8064
        AND (SELECT count(*) FROM stations WHERE product=4)=3349
        AND (SELECT count(*) FROM stations WHERE product=5)=4715
        AND (SELECT count(*) FROM stations WHERE subordinate)=3979
        AND (SELECT count(*) FROM harmonic_sites WHERE rise IS NULL AND fall IS NULL)=6141
        AND (SELECT count(*) FROM harmonic_sites JOIN stations USING(id)
             WHERE product=5 AND subordinate AND rise IS NOT NULL AND fall IS NOT NULL)=1923
        AND (SELECT count(*) FROM terms)=101539
        AND (SELECT count(*) FROM annual)=70576
        AND NOT EXISTS(SELECT 1 FROM harmonic_sites h WHERE NOT EXISTS(SELECT 1 FROM terms t WHERE t.base=h.base))
        AND (SELECT quick_check FROM pragma_quick_check)='ok')";
    if (sqlite3_prepare_v2(raw,sql,-1,&stmt,nullptr)!=SQLITE_OK) throw std::runtime_error(sqlite3_errmsg(raw));
    std::unique_ptr<sqlite3_stmt,decltype(&sqlite3_finalize)> query(stmt,sqlite3_finalize);
    if (sqlite3_step(stmt)!=SQLITE_ROW || !sqlite3_column_int(stmt,0)) throw std::runtime_error("Invalid harmonic inventory");
}
}

int main(int argc,char** argv) try {
    if (argc!=2) throw std::invalid_argument("Run harmonic-pack CHARTPLOTTER in fresh scratch");
    const auto importer=fs::canonical("/proc/self/exe").parent_path()/"import-tcd";
    const auto binary=fs::absolute(argv[1]);
    fs::create_directories("report");
    fs::create_directories("dist");
    fs::create_directories("payload/hydro");
    fs::create_directories("payload/LICENSES");
    fetch(url,"harmonics.tar.xz",16u<<20);
    if (sha256("harmonics.tar.xz")!=archiveHash) throw std::runtime_error("Unreviewed archive");
    const std::string folder="harmonics-dwf-20251228/";
    const auto input=folder+"harmonics-dwf-20251228-free.tcd";
    run({"tar","-xJf","harmonics.tar.xz",input,folder+"COPYING"});
    if (sha256(input)!=tcdHash) throw std::runtime_error("Changed TCD");
    fs::copy_file(folder+"COPYING","payload/LICENSES/XTide.txt");
    const fs::path db="payload/hydro/hydro.sqlite";
    run({importer,input,db});
    verify(db);
    auto item=catalogue().at("tides-currents");
    std::string pin;
    std::ifstream(root()/"generator.sha")>>pin;
    item["generator"]=pin;
    item["compatibility"]="bbn-cache-5";
    item["sources"]={{"xtide",{{"url",url},{"sha256",archiveHash},{"tcd_sha256",tcdHash}}}};
    item["harmonic_schema"]=1;
    item["station_counts"]={{"tides",3349},{"currents",4715},{"subordinate",3979}};
    item["attribution"]="NOAA CO-OPS/NOS public domain records adapted by David Flater for XTide, 20251228 free edition. BBN converted to SI and SQLite.";
    item["disclosure"]="Unofficial modified data. Not for navigation. See LICENSES/XTide.txt. Requires BBN harmonic pack reader.";
    for (const auto& file:fs::directory_iterator(root()/"LICENSES"))
        if (file.is_regular_file()) fs::copy_file(file.path(),fs::path("payload/LICENSES")/file.path().filename());
    for (const auto& file:fs::directory_iterator("payload/LICENSES"))
        item["notice_sha256"][file.path().filename().string()]=sha256(file.path());
    Json inputs={item,sha256(root()/"harmonic/pack.cpp"),sha256(root()/"harmonic/import.cpp"),
                 sha256(root()/"tools/package.cpp"),sha256(root()/"tools/common.cpp")};
    writeText("inputs.json",inputs.dump());
    auto digest=sha256("inputs.json");
    item["input_sha256"]=digest;
    const auto revision=std::format("{:%Y%m%d%H%M%S}-{}",std::chrono::floor<std::chrono::seconds>(
        std::chrono::system_clock::now()),digest.substr(0,12));
    item["revision"]=revision;
    auto manifest=package("payload",item,"dist");
    const fs::path path="dist/tides-currents.manifest.json";
    run({binary,"--offline","--cache-dir","cache","--packs-dir","installed","--install-pack",path});
    fs::rename("installed","relocated-海");
    run({binary,"--offline","--cache-dir","cache","--packs-dir","relocated-海","--verify-pack","tides-currents"});
    const auto installed=fs::path("relocated-海/tides-currents")/revision/"hydro/hydro.sqlite";
    verify(installed);
    if (sha256(db)!=sha256(installed)) throw std::runtime_error("Relocated harmonic data changed");
    fs::copy_file(path,fs::path("report")/path.filename());
    std::cout<<"8064 records, "<<manifest.at("compressed_size")<<" compressed bytes\n";
} catch(const std::exception& error) { std::cerr<<error.what()<<'\n'; return 1; }
