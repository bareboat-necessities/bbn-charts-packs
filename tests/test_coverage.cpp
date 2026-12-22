#include "common.hpp"
#include "coverage.hpp"
#include "coverage_geometry.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <set>

using namespace bbnpack;
using namespace bbnpack::geo;
namespace fs = std::filesystem;
using Json = nlohmann::json;

struct Fixture {
    fs::path path = fs::temp_directory_path()/("bbn-coverage-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Fixture() { require(fs::create_directory(path), "Failed to create test directory"); }
    ~Fixture() { std::error_code ec; fs::remove_all(path, ec); }
};

void rejects(auto check, const std::string& message) {
    try { check(); }
    catch (const std::runtime_error& e) {
        if (std::string(e.what()).find(message) != std::string::npos) return;
        throw;
    }
    throw std::runtime_error("Expected rejection: " + message);
}

void catalog() {
    auto rows = Json::parse(std::ifstream(root()/"regions/catalog.json"));
    std::map<std::string, Json> index;
    for (auto& item : rows.at("packs")) index.emplace(item.at("id").get<std::string>(), item);
    require(index.size() == 31 && rows.at("packs").size() == 31, "Unexpected catalogue size");
    for (const auto* id : {"brazil-raster", "peru-raster"}) {
        const auto& row = index.at(id);
        const bool brazil = row.at("id") == "brazil-raster";
        const auto& ids = row.at("indexed_ids");
        const auto unique = ids.get<std::set<std::string>>();
        require(ids.is_array() && unique.size() == ids.size() &&
                row.at("indexed_sheets") == ids.size() && ids.size() == (brazil ? 550 : 104) &&
                row.at("indexed_footprints") == (brazil ? 616 : 104),
                "Raster identities and footprint counts are inconsistent");
        for (const auto& key : unique)
            require(key.starts_with(brazil ? "brasil:" : "peru:"), "Wrong raster provider identity");
    }
    int relief = 0;
    for (const auto& [id, item] : index) {
        Mask mask(read(item.at("coverage")));
        require(item.at("portable") && item.at("feature_shards") == 4 && item.at("depth_shades") == 4,
                "Invalid format defaults");
        if (item.at("type") == "terrain") {
            if (id == "latam-3d") {
                for (const auto* raster : {"brazil-raster","peru-raster"})
                    require(index.at(raster).at("terrain") == id, "Missing shared Latin America relief");
                ++relief;
                continue;
            }
            const auto& chart = index.at(item.at("charts").get<std::string>());
            require(chart.at("coverage") == item.at("coverage") && chart.at("terrain") == id,
                    "Invalid matching terrain coverage");
            ++relief;
        }
    }
    require(relief == 14, "Expected 14 terrain selections");
    const std::map<std::string, std::vector<std::pair<double,double>>> points = {
        {"latam-3d", {{-117,32.5},{-79.5,9},{-66,18},{-58,7},{-60,-3},{-43,-23},
                       {-77,-12},{-71,-33},{-68,-55},{-90,-1},{-109.35,-27.1}}},
        {"noaa-east", {{-76.4,38.1},{-66.1,18.4},{-89.9,29.9}}},
        {"noaa-lakes-rivers", {{-73.92,41.25},{-87,44},{-122.8,45.63}}},
        {"noaa-west-north", {{179.9,52},{-179.9,52},{-122,37}}},
        {"noaa-pacific", {{-157.84,21.3},{144.75,13.4}}},
        {"osea-europe-north", {{5.73,58.97},{27.8,58},{31.6,61},{35.5,62}}},
        {"osea-europe-northwest", {{2.33,48.85},{14.4,50.08},{-2.2,53.48},{4.9,52.4}}},
        {"osea-europe-southwest", {{6.1,46.2},{8.5,47.4},{-27,38.6},{-17,28}}},
        {"osea-europe-southeast", {{12.34,45.43},{23.7,37.9},{36.5,46}}},
        {"osea-africa-mideast", {{34.7,32.1},{52,26}}},
        {"osea-australia-east", {{145,-37.8},{147.3,-42.9}}},
        {"osea-australia-west", {{138,-35},{115.85,-31.95}}},
        {"osea-australia-other", {{96.8,-12.1}}},
        {"osea-japan", {{139.8,35.5},{153.98,24.28}}},
    };
    for (const auto& [name, places] : points) {
        Mask mask(read(index.at(name).at("coverage")));
        for (auto [x,y] : places)
            require(mask.covers(checked(GEOSGeom_createPointFromXY_r(ctx(), x, y))), "Missing location in " + name);
    }
}

void noaaCases(const fs::path& source, const fs::path& active) {
    std::ofstream(source) << R"(<doc xmlns:gml="http://www.opengis.net/gml/3.2">
          <MD_DataIdentification><citation><CI_Citation><title>US1TEST1</title>
          <edition>2.1</edition></CI_Citation></citation>
          <EX_BoundingPolygon><gml:Polygon><gml:exterior><gml:posList>
          51 179 52 179 52 -179 51 -179 51 179
          </gml:posList></gml:exterior></gml:Polygon></EX_BoundingPolygon></MD_DataIdentification>
          <MD_DataIdentification><citation><CI_Citation><title>US1TEST2</title>
          </CI_Citation></citation></MD_DataIdentification></doc>)";
    auto setEdition = [&](int number) {
        std::ofstream(active) << "<root><cell><name>US1TEST1</name><edtn>2</edtn><updn>" << number <<
            "</updn><status>Active</status></cell><cell><name>US1TEST2</name>"
            "<status>Cancelled</status></cell></root>";
    };
    setEdition(1);
    auto result = plan("noaa", source, active);
    require(result.at("packs").at("noaa-west-north") == Json::array({"US1TEST1"}) &&
            result.at("shared_references") == 0, "Incorrect date line or cancelled chart handling");
    setEdition(2);
    rejects([&]{ plan("noaa", source, active); }, "inventory mismatch");
    std::ofstream(source) << R"(NOAA-ENC-COVERAGE-2 1
US5TEST1 -74 40.5 -73.8 41 "1.0" "2026-12-03" "completed" 10000 0 )"
        "0103000000010000000500000033333333337352C0000000000040444033333333337352C00000000000804440"
        "00000000008052C0000000000080444000000000008052C0000000000040444033333333337352C00000000000404440\n";
    result = plan("noaa",source);
    require(result.at("shared_references") == 1, "Missing shared NOAA region");
    Json records = Json::object();
    for (const auto& [id, cells] : result.at("packs").items()) {
        records[id] = Json::object();
        for (const auto& cell : cells) records[id][cell.get<std::string>()] = result.at("inventory").at(cell.get<std::string>());
    }
    verifyCoverage(result, records);
    records["noaa-east"].clear();
    rejects([&]{ verifyCoverage(result, records); }, "Cell mismatch");
}

void oseaCases(const fs::path& source) {
    auto asset = std::string(64,'a') + ".pack";
    Json doc = {{"format",6},{"schema",6},{"coveragePolicy",3}};
    doc["assets"][asset] = {{"sha256",std::string(64,'a')},{"band",4},{"bytes",512}};
    doc["tiles"].push_back({{"id","b4_1390000000_350000000.osea"},{"features",{0,1}},
                            {"sha256",std::string(64,'b')},{"depth",{{"sha256",std::string(64,'c')}}},
                            {"pack",asset},{"offset",0},{"length",512}});
    std::ofstream(source) << doc;
    auto result = plan("japan",source);
    require(result.at("bands") == Json{{"4",1},{"5",1}}, "Missing logical view");
    auto records = result.at("inventory");
    auto& depth = records.at("b5_1390000000_350000000").at("depth");
    require(depth == std::string(64,'c')+".depth.pack", "Missing hydrographic data");
    depth = nullptr;
    rejects([&]{ verifyCoverage(result, {{"osea-japan",records}}); }, "mismatch in depth");
    doc["tiles"][0]["features"] = Json::array({0});
    std::ofstream(source) << doc;
    rejects([&]{ plan("japan",source); }, "Invalid OSEA");
}

int main() try {
    Fixture fixture;
    catalog();
    noaaCases(fixture.path/"source",fixture.path/"active");
    oseaCases(fixture.path/"source");
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
