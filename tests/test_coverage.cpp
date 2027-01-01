// Copyright (c) 2026 Mikhail Grushinskiy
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
    require(index.size() == 41 && rows.at("packs").size() == 41, "Unexpected catalogue size");
    // Check the full area, including offshore waters without a chart fixture.
    auto original = read(Json::parse(R"({"type":"Polygon","coordinates":[[
        [-102,35],[-102,18],[-85,9],[-55,9],[-50,42],[-64,48],
        [-76,44],[-80,40],[-83,36],[-92,33],[-102,35]]]})"));
    auto east = read(index.at("noaa-east").at("coverage"));
    auto gulf = read(index.at("noaa-gulf").at("coverage"));
    auto both = checked(GEOSUnion_r(ctx(), east.get(), gulf.get()));
    require(GEOSEquals_r(ctx(), original.get(), both.get()) == 1 &&
            GEOSTouches_r(ctx(), east.get(), gulf.get()) == 1, "Gap or overlap in NOAA East/Gulf split");
    auto pacificCoast = read(Json::parse(R"({"type":"MultiPolygon","coordinates":[[
        [[-180,90],[-180,48],[-147,44],[-132,25],[-113,27],[-110,48],[-114,61],
         [-100,75],[-100,90],[-180,90]]],[[[155,90],[155,48],[180,48],[180,90],[155,90]]]]})"));
    auto west = read(index.at("noaa-west").at("coverage"));
    auto north = read(index.at("noaa-north").at("coverage"));
    auto coast = checked(GEOSUnion_r(ctx(), west.get(), north.get()));
    require(GEOSEquals_r(ctx(), pacificCoast.get(), coast.get()) == 1 &&
            GEOSTouches_r(ctx(), west.get(), north.get()) == 1, "Gap or overlap in NOAA West/North split");
    auto arctic = read(index.at("osea-europe-norway-north").at("coverage"));
    for (const auto* id : {"osea-europe-norway", "osea-europe-straits", "osea-europe-finland"})
        require(GEOSTouches_r(ctx(), read(index.at(id).at("coverage")).get(), arctic.get()) == 1,
                "Gap or overlap at a Norwegian border");
    for (const auto* id : {"brazil-raster", "peru-raster"}) {
        const auto& row = index.at(id);
        require(!row.contains("terrain"), "Unexpected raster-specific relief");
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
            const auto& chart = index.at(item.at("charts").get<std::string>());
            require(chart.at("coverage") == item.at("coverage") && chart.at("terrain") == id,
                    "Invalid matching terrain coverage");
            ++relief;
        }
    }
    require(relief == 19, "Expected 19 terrain selections");
    const std::map<std::string, std::vector<std::pair<double,double>>> points = {
        {"world-3d", {{-179.9,-70},{179.9,75},{-77,-12},{140,35},{0,0}}},
        {"noaa-east", {{-76.4,38.1},{-66.1,18.4},{-80.14,25.77}}},
        {"noaa-gulf", {{-89.9,29.9},{-82.6,27.7},{-94.8,29.3},{-81.8,24.45}}},
        {"noaa-lakes-rivers", {{-73.92,41.25},{-87,44},{-122.8,45.63}}},
        {"noaa-west", {{-122,37},{-124,46},{-122.35,47.6}}},
        {"noaa-north", {{179.9,52},{-179.9,52},{-134.4,58.3},{-156.8,71.3}}},
        {"noaa-pacific", {{-157.84,21.3},{144.75,13.4}}},
        {"osea-europe-norway", {{5.73,58.97},{10.4,63.43},{0,65},{14,65},{-6.77,62.01},{-1.14,60.15},{-0.86,60.75},{-2.96,58.98},{-3.09,58.44},{-6.38,58.21},{-3,57.5}}},
        {"osea-europe-norway-north", {{-21.94,64.15},{14.38,67.28},{18.96,69.65},{-5,64},{0,65},{14,65},{30.05,69.73},{33.05,69}}},
        {"osea-europe-straits", {{18.66,54.38},{18.55,54.53},{16.86,54.59},{18.8,54.61},{12.57,55.68},{18.07,59.33},{10.75,59.91},{8.01,58.15},{9.66,59.14},{22.15,65.58}}},
        {"osea-europe-finland", {{21.77,54.04},{21.57,53.8},{27.8,58},{31.6,61},{35.5,62},{24.93,60.17},{40.5,64.55}}},
        {"osea-europe-britain", {{2.33,48.85},{-2.2,53.48},{-6.26,53.35},{-4.22,57.49},{-6.19,57.41},{-3,57.5}}},
        {"osea-europe-north-sea", {{14.27,53.91},{14.55,53.42},{14.4,50.08},{4.9,52.4},{9.99,53.55}}},
        {"osea-europe-southwest", {{6.1,46.2},{8.5,47.4},{-27,38.6},{-17,28}}},
        {"osea-europe-southeast", {{21.03,52.24},{12.34,45.43},{23.7,37.9},{36.5,46},{34.7,32.1},{52,26}}},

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
    require(result.at("packs").at("noaa-north") == Json::array({"US1TEST1"}) &&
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
    const auto pack = std::string(64,'a') + ".pack", depths = std::string(64,'d') + ".depth";
    const std::string releases = "https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/";
    Json doc = {{"format",7},{"schema",7},{"coveragePolicy",3},{"releases",{{"charts",releases+"tiles-japan-v7-"}}}};
    doc["assets"][pack] = {{"sha256",std::string(64,'a')},{"band",4},{"bytes",512},{"square","n30-e135"}};
    doc["assets"][depths] = {{"sha256",std::string(64,'d')},{"kind","depth"},{"bytes",9},{"square","n30-e135"}};
    doc["assets"][std::string(64,'e')+".names"] =
        {{"sha256",std::string(64,'e')},{"kind","names"},{"bytes",9},{"square","n30-e135"}};
    doc["tiles"].push_back({{"id","b4_1390000000_350000000.osea"},{"features",{0,1}},
                            {"sha256",std::string(64,'b')},{"pack",pack},{"length",512},
                            {"depth",{{"pack",depths},{"offset",0},{"bytes",9},{"sha256",std::string(64,'c')}}}});
    const auto save = [&](const Json& value) { std::ofstream(source) << value; };
    save(doc);
    auto result = plan("japan",source);
    require(result.at("bands") == Json{{"4",1},{"5",1}}, "Missing logical view");
    auto records = result.at("inventory");
    auto& depth = records.at("b5_1390000000_350000000").at("depth");
    require(depth == std::string(64,'c')+".depth.pack", "Missing hydrographic data");
    depth = nullptr;
    rejects([&]{ verifyCoverage(result, {{"osea-japan",records}}); }, "mismatch in depth");
    for (const std::string end : {"", "./../x", "/x", "..", "a/b", "\\x", "Pack"}) {
        auto named = doc;
        named["assets"][std::string(64,'d') + "." + end] = named["assets"][depths];
        save(named);
        rejects([&]{ plan("japan",source); }, "Invalid OSEA asset");
    }
    // Check both logical views at opposite ends of the Polish coast. An
    // overlapping overview tile in another pack must not confer detail.
    auto baltic = doc;
    baltic["releases"]["charts"] = releases + "tiles-europe-v7-";
    for (auto& asset : baltic["assets"]) asset["square"] = "n45-e015";
    for (const auto& [origin, owner] : std::map<std::string, std::string>{
            {"185000000_542500000", "osea-europe-straits"},
            {"145000000_532500000", "osea-europe-north-sea"}}) {
        baltic["tiles"][0]["id"] = "b4_" + origin + ".osea";
        save(baltic);
        const auto selection = plan("europe", source);
        require(selection.at("packs").at(owner) == Json::array({"b4_" + origin, "b5_" + origin}) &&
                selection.at("shared_references") == 0, "Wrong Polish detail assignment");
    }
    auto changed = doc;
    changed["releases"]["charts"] = releases + "tiles-europe-v7-";
    save(changed);
    rejects([&]{ plan("japan",source); }, "another region");
    changed = doc;
    changed["assets"][pack]["bytes"] = 600;
    save(changed);
    rejects([&]{ plan("japan",source); }, "Incomplete OSEA source coverage");
    changed = doc;
    changed["assets"][std::string(64,'f')+".pack"] =
        {{"sha256",std::string(64,'f')},{"band",4},{"bytes",5},{"square","n30-e135"}};
    save(changed);
    rejects([&]{ plan("japan",source); }, "Missing OSEA asset");
    doc["tiles"][0]["features"] = Json::array({0});
    save(doc);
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
