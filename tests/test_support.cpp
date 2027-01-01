// Copyright (c) 2026 Mikhail Grushinskiy
#include "support.hpp"
#include "common.hpp"
#include <sqlite3.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <tuple>

namespace {
namespace fs=std::filesystem;
using namespace bbnpack;
struct Fixture {
    fs::path path=fs::temp_directory_path()/("bbn-support-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    Fixture() {
        if (!fs::create_directory(path)) throw std::runtime_error("Fixture path unavailable");
    }
    ~Fixture() {
        std::error_code ec;
        fs::remove_all(path,ec);
    }
    void sql(const char* name,const char* text) const {
        sqlite3* raw{};
        int result=sqlite3_open((path/name).string().c_str(),&raw);
        std::unique_ptr<sqlite3,decltype(&sqlite3_close)> db(raw,sqlite3_close);
        if (result!=SQLITE_OK || sqlite3_exec(raw,text,nullptr,nullptr,nullptr)!=SQLITE_OK)
            throw std::runtime_error("Cannot populate test database");
    }
};

void check(bool ok) {
    if (!ok) throw std::runtime_error("Unexpected support result");
}
void rejects(auto test) {
    try { test(); }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("Invalid support data accepted");
}
void coverage() {
    auto mask=nlohmann::json::parse(R"({"type":"Polygon","coordinates":[[[179.99,0.1],[180,0.1],
        [180,0.2],[179.99,0.2],[179.99,0.1]]]})");
    std::set<std::tuple<int,int,int>> points;
    for (auto [z,y,first,last]:terrainRuns(mask,10)) {
        for (int x=first; x<=last; ++x) {
            if (z) check(points.contains({z-1,y/2,x/2}));
            check(points.emplace(z,y,x).second);
        }
    }
    check(points.contains({10,511,1023}) && points.contains({10,511,0}));
    auto world=nlohmann::json::parse(R"({"type":"Polygon","coordinates":[[[-180,-90],[180,-90],
        [180,90],[-180,90],[-180,-90]]]})");
    int count{};
    for (auto span:terrainRuns(world,5)) count+=span.last-span.first+1;
    check(count==1365);
    rejects([&] { (void)terrainRuns(mask,18); });
    rejects([&] { (void)terrainRuns(nlohmann::json::object(),5); });
}
void regionalCoverage() {
    auto catalog=nlohmann::json::parse(std::ifstream(bbnpack::root()/"regions/catalog.json"));
    unsigned regions=0;
    std::uint64_t ranges=0,tiles=0;
    for (const auto& item:catalog.at("packs")) {
        if (item.at("type")!="terrain") continue;
        const int limit=item.at("id")=="world-3d" ? 9 : 12;
        const auto runs=terrainRuns(item.at("coverage"),limit);
        check(!runs.empty() && runs.back().zoom==limit);
        if (limit==9) check(terrainCoverage(runs).at("terrain_tiles")==349525);
        ++regions;
        ranges+=runs.size();
        for (const auto& run:runs) tiles+=run.last-run.first+1;
    }
    check(regions==19);
    std::cout<<regions<<" terrain masks, "<<ranges<<" ranges, "<<tiles<<" tile references including parents and halo\n";
    rejects([]{verifyHierarchy({});});
    rejects([]{verifyHierarchy({{0,0,0,0},{2,0,0,0}});});
    rejects([]{verifyHierarchy({{0,0,0,0},{1,0,0,0},{2,0,0,3}});});
    rejects([]{verifyHierarchy({{0,0,0,0},{1,0,0,1},{1,0,1,1}});});
    rejects([]{verifyHierarchy({{0,0,0,0},{1,2,0,1}});});
}
void terrainInputs() {
    Fixture fixture;
    auto verify=[&]{ verifyTerrainInputs(fixture.path); };
    rejects(verify);
    fs::create_directory(fixture.path/"relief-v1");
    constexpr auto db="relief-v1/source-catalog.sqlite3";
    fixture.sql(db,"CREATE TABLE source_catalog(path TEXT,identity TEXT,source TEXT,datum TEXT)");
    rejects(verify);
    fixture.sql(db,"INSERT INTO source_catalog VALUES('relief-v1/grid.nc','1','GEBCO','MSL')");
    rejects(verify);
    std::ofstream(fixture.path/"relief-v1/grid.nc") << "fixture";
    verify();
    fixture.sql(db,"UPDATE source_catalog SET path='relief-v1/../relief-v1/grid.nc'");
    rejects(verify);
    fixture.sql(db,"UPDATE source_catalog SET path='relief-v1/grid.nc',identity=''");
    rejects(verify);
}

void terrain() {
    Fixture fixture;
    fixture.sql("pack.sqlite3",R"(
        PRAGMA user_version=3;
        PRAGMA application_id=0x42424e54;
        CREATE TABLE terrain_tiles(id INTEGER PRIMARY KEY,zoom,y,x,generation,source,version,datum);
        INSERT INTO terrain_tiles VALUES(1,0,0,0,'bbn-pack-v5','GEBCO','2026','MSL');
    )");
    std::vector<TerrainRun> spans{{0,0,0,0}};
    std::ofstream(fixture.path/"runs.txt")<<"0 0 0 0\n";
    const auto proof=verifyTerrain(fixture.path,spans);
    check(proof.at("terrain_tiles")==1 && proof.at("tiles_per_zoom")==nlohmann::json::array({1}));
    check(proof.at("terrain_index_sha256")==sha256(fixture.path/"runs.txt"));
    std::ofstream(fixture.path/"runs.txt")<<"0 0 0 0\n1 0 1 1\n";
    rejects([&] { (void)verifyTerrain(fixture.path,spans); });
    std::ofstream(fixture.path/"runs.txt")<<"0 0 0 0\n";
    rejects([&] { (void)verifyTerrain(fixture.path,{{0,0,0,0},{1,1,0,1}}); });
    fixture.sql("pack.sqlite3","UPDATE terrain_tiles SET generation='bad'");
    rejects([&] { (void)verifyTerrain(fixture.path,spans); });
}
void noaaInventory() {
    Fixture f;
    std::ofstream(f.path/"tidepredictions.json")
        << R"({"count":1,"stations":[{"id":"1841275","type":"S"}]})";
    std::ofstream(f.path/"currentpredictions.json")
        << R"({"count":2,"stations":[{"id":"A","currbin":0,"type":"H"},{"id":"A","currbin":2,"type":"S"}]})";
    f.sql("hydro.sqlite",R"(
        CREATE TABLE stations(product,external,bin,subordinate);
        INSERT INTO stations VALUES(0,'1841275',0,1),(1,'A',0,0),(1,'A',2,1),(2,'Canadian',0,0);
    )");
    const auto verify=[&]{verifyNoaaStations(f.path/"hydro.sqlite",f.path);};
    verify();
    f.sql("hydro.sqlite","UPDATE stations SET bin=1 WHERE bin=2");
    rejects(verify);
    f.sql("hydro.sqlite","UPDATE stations SET bin=2,subordinate=0 WHERE bin=1");
    rejects(verify);
    f.sql("hydro.sqlite","UPDATE stations SET subordinate=1 WHERE bin=2; DELETE FROM stations WHERE product=0");
    rejects(verify);
    f.sql("hydro.sqlite","INSERT INTO stations VALUES(0,'1841275',0,1),(0,'extra',0,1)");
    rejects(verify);
    f.sql("hydro.sqlite","DELETE FROM stations WHERE external='extra'");
    verify();
    std::ofstream(f.path/"currentpredictions.json")
        << R"({"count":3,"stations":[{"id":"A","currbin":0,"type":"H"},{"id":"A","currbin":2,"type":"S"},{"id":"A","currbin":2,"type":"S"}]})";
    rejects(verify);
}
void iwlsInventory() {
    Fixture f;
    f.sql("hydro.sqlite",R"(
        CREATE TABLE stations(id,product,external,reference);
        CREATE TABLE unavailable(station,reason);
        INSERT INTO stations VALUES(1,2,'04380','diana/wlp1');
        INSERT INTO unavailable VALUES(1,'CHS returned no WLP predictions for this inactive station and window');
    )");
    auto verify=[&]{verifyIwlsStations(f.path/"hydro.sqlite",f.path);};
    nlohmann::json row={{"code","04380"},{"id","diana"},{"operating",false},
        {"timeSeries",nlohmann::json::array({{{"code","wlp"},{"owner","CHS-SHC"},{"id","wlp1"}}})}};
    auto write=[&]{std::ofstream(f.path/"iwls.json")<<nlohmann::json::array({row});};
    write();
    verify();
    row["operating"]=true;
    write();
    rejects(verify);
    row.erase("operating");
    write();
    rejects(verify);
    f.sql("hydro.sqlite","DELETE FROM unavailable");
    verify();
    f.sql("hydro.sqlite","UPDATE stations SET reference='diana/other'");
    rejects(verify);
    f.sql("hydro.sqlite","DELETE FROM stations");
    rejects(verify);
}
void hydro() {
    Fixture fixture;
    fixture.sql("hydro.sqlite",R"(
        CREATE TABLE stations(id INTEGER PRIMARY KEY,product,subordinate,lon,lat);
        CREATE VIRTUAL TABLE bounds USING rtree_i32(id,x0,x1,y0,y1);
        CREATE TABLE unavailable(station,reason);
        CREATE TABLE products(station,kind,path);
        CREATE TABLE files(path,bytes,start,end,checksum);
        CREATE TABLE supplemental(station,kind,checksum);
        CREATE TABLE reference_event_denials(station INTEGER PRIMARY KEY,reason TEXT NOT NULL);
        INSERT INTO reference_event_denials VALUES(1,'NOAA returned no MLLW high/low events for this window');
        INSERT INTO stations VALUES(1,0,0,2,2),(2,1,1,3,3),(3,1,0,4,4);
        INSERT INTO bounds VALUES(1,2,2,2,2),(2,3,3,3,3),(3,4,4,4,4);
        INSERT INTO unavailable VALUES(3,'NOAA does not provide current predictions for this station');
        INSERT INTO products VALUES(1,0,'noaa/4f00c3653735bf83.bin');
        INSERT INTO files VALUES('noaa/4f00c3653735bf83.bin',2320,100,86500,5692764768481689475);
        INSERT INTO supplemental VALUES(2,3,2059373364059512389);
    )");
    fs::create_directory(fixture.path/"noaa");
    // 145 ten-minute UTC samples with two zero-valued float components.
    std::string samples(2320,0);
    for (unsigned i=0;i<145;++i)
        for (unsigned j=0;j<8;++j)
            samples[i*16+j]=static_cast<char>((std::uint64_t(100+i*600)>>(j*8))&255);
    const auto series=fixture.path/"noaa/4f00c3653735bf83.bin";
    std::ofstream(series,std::ios::binary) << samples;
    std::ofstream(fixture.path/"noaa/2-3.bin",std::ios::binary) << "fixture";
    check(verifyHydro(fixture.path,1).at("reference_event_denials")==1);
    fixture.sql("hydro.sqlite","DELETE FROM reference_event_denials");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","INSERT INTO reference_event_denials VALUES(1,'HTTP 403')");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","UPDATE reference_event_denials SET reason='NOAA returned no MLLW high/low events for this window'");
    for (int id : {2,3,99}) {
        fixture.sql("hydro.sqlite",("UPDATE reference_event_denials SET station="+std::to_string(id)).c_str());
        rejects([&]{(void)verifyHydro(fixture.path,1);});
    }
    fixture.sql("hydro.sqlite","UPDATE reference_event_denials SET station=1");
    check(verifyHydro(fixture.path,1).at("unavailable")==1);
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='NOAA reports weak and variable currents for this bin' WHERE station=3");
    check(verifyHydro(fixture.path,1).at("unavailable")==1);
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='No current data' WHERE station=3");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='NOAA does not provide current predictions for this station' WHERE station=3");
    fixture.sql("hydro.sqlite",R"(
        INSERT INTO stations VALUES(5,2,0,6,6);
        INSERT INTO bounds VALUES(5,6,6,6,6);
        INSERT INTO products VALUES(5,0,'canada/4f00c3653735bf83.bin');
        INSERT INTO files VALUES('canada/4f00c3653735bf83.bin',2320,100,86500,5692764768481689475);
    )");
    fs::create_directory(fixture.path/"canada");
    fs::copy_file(series,fixture.path/"canada"/series.filename());
    std::ofstream(fixture.path/"CHS-NOTICE.txt") << "partial notice";
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fs::copy_file(iwlsNoticePath(),fixture.path/"CHS-NOTICE.txt",fs::copy_options::overwrite_existing);
    // Some Canadian WLP sites return native 15-minute rows. Verify all
    // timestamps and keep the NOAA ten-minute contract separate.
    std::string quarter(97*16,0);
    for (unsigned i=0;i<97;++i)
        for (unsigned j=0;j<8;++j)
            quarter[i*16+j]=static_cast<char>((std::uint64_t(100+i*900)>>(j*8))&255);
    std::ofstream(fixture.path/"canada/b660df9b2dc23656.bin",std::ios::binary)<<quarter;
    fixture.sql("hydro.sqlite",R"(
        UPDATE files SET path='canada/b660df9b2dc23656.bin',bytes=1552,checksum=-5304994503461816746 WHERE path LIKE 'canada/%';
        UPDATE products SET path='canada/b660df9b2dc23656.bin' WHERE station=5;
    )");
    check(verifyHydro(fixture.path,1).at("iwls_15_minute_files")==1);
    fixture.sql("hydro.sqlite","UPDATE stations SET product=0 WHERE id=5");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite",R"(
        UPDATE stations SET product=2 WHERE id=5;
        UPDATE files SET path='canada/4f00c3653735bf83.bin',bytes=2320,checksum=5692764768481689475 WHERE path LIKE 'canada/%';
        UPDATE products SET path='canada/4f00c3653735bf83.bin' WHERE station=5;
    )");
    fs::remove(fixture.path/"canada/b660df9b2dc23656.bin");
    auto combined=verifyHydro(fixture.path,1);
    check(combined.at("station_counts").at("2")==1 && combined.at("iwls_datum")=="station datum");
    fixture.sql("hydro.sqlite",R"(
        INSERT INTO stations VALUES(6,2,0,6,6);
        INSERT INTO bounds VALUES(6,6,6,6,6);
        INSERT INTO unavailable VALUES(6,'CHS returned no WLP predictions for this inactive station and window');
    )");
    check(verifyHydro(fixture.path,1).at("iwls_unavailable")==1);
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='Network error' WHERE station=6");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","DELETE FROM stations WHERE id=6; DELETE FROM bounds WHERE id=6; DELETE FROM unavailable WHERE station=6");
    fixture.sql("hydro.sqlite","UPDATE products SET path='noaa/4f00c3653735bf83.bin' WHERE station=5");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","UPDATE products SET path='canada/4f00c3653735bf83.bin' WHERE station=5");
    fixture.sql("hydro.sqlite",R"(
        INSERT INTO stations VALUES(4,0,1,5,5);
        INSERT INTO bounds VALUES(4,5,5,5,5);
        INSERT INTO unavailable VALUES(4,'NOAA returned no MLLW high/low events for this window');
    )");
    check(verifyHydro(fixture.path,1).at("unavailable")==2);
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='NOAA returned no MLLW samples or events for this window' WHERE station=4");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","UPDATE stations SET subordinate=0 WHERE id=4");
    check(verifyHydro(fixture.path,1).at("unavailable")==2);
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='NOAA returned no MLLW high/low events for this window' WHERE station=4");
    rejects([&]{(void)verifyHydro(fixture.path,1);});
    fixture.sql("hydro.sqlite","UPDATE unavailable SET reason='Network timeout' WHERE station=4");
    rejects([&] { (void)verifyHydro(fixture.path,1); });
    fixture.sql("hydro.sqlite","DELETE FROM unavailable WHERE station=4");
    rejects([&] { (void)verifyHydro(fixture.path,1); });
    fixture.sql("hydro.sqlite","DELETE FROM stations WHERE id=4; DELETE FROM bounds WHERE id=4");
    rejects([&] { (void)verifyHydro(fixture.path,2); });
    fixture.sql("hydro.sqlite","UPDATE files SET start=start+600,end=end+600");
    rejects([&] { (void)verifyHydro(fixture.path,1); });
    fixture.sql("hydro.sqlite","UPDATE files SET start=start-600,end=end-600");
    std::ofstream(fixture.path/"noaa/2-3.bin",std::ios::binary) << "fiXture";
    rejects([&] { (void)verifyHydro(fixture.path,1); });
    std::ofstream(fixture.path/"noaa/2-3.bin",std::ios::binary) << "fixture";
    samples.back()=1;
    std::ofstream(series,std::ios::binary) << samples;
    rejects([&] { (void)verifyHydro(fixture.path,1); });
    fs::resize_file(series,32);
    rejects([&] { (void)verifyHydro(fixture.path,1); });
    samples.back()=0;
    std::ofstream(series,std::ios::binary) << samples;
    check(verifyHydro(fixture.path,1).at("unavailable")==1);
    fixture.sql("hydro.sqlite","DELETE FROM bounds WHERE id=2");
    rejects([&] { (void)verifyHydro(fixture.path,1); });
}
} // namespace

int main() try {
    coverage();
    regionalCoverage();
    terrainInputs();
    terrain();
    noaaInventory();
    iwlsInventory();
    hydro();
    std::cout<<"Terrain coverage, database and hydro verification passed\n";
} catch (const std::exception& error) {
    std::cerr<<error.what()<<'\n';
    return 1;
}
