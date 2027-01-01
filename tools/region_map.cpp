// Copyright (c) 2026 Mikhail Grushinskiy
#include "common.hpp"
#include "coverage_geometry.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string_view>

namespace {
using namespace bbnpack;
using namespace bbnpack::geo;
using Json = nlohmann::ordered_json;
using Path = std::filesystem::path;

// Derive virtual pack previews from the same sheet envelopes as the BBN reader.
void refreshSheets(Json& row, const Path& source) {
    std::ifstream file(source);
    require(file.good(), "Cannot read " + source.string());
    Parts boxes;
    std::set<std::string> identities;
    const std::string prefix = row.at("id") == "brazil-raster" ? "brasil:" : "peru:";
    std::string line;
    while (std::getline(file, line)) {
        auto start = line.find("{\"");
        if (start == line.npos) continue;
        auto end = line.find('"', start+2);
        require(end != line.npos && end > start+2, "Missing sheet identity");
        identities.insert(prefix + line.substr(start+2, end-start-2));
        auto brace = line.find('{', end+1);
        require(brace != line.npos, "Malformed sheet index");
        std::istringstream input(line.substr(brace+1));
        double west, south, east, north;
        char a,b,c,d;
        require((input >> west >> a >> south >> b >> east >> c >> north >> d) &&
                a == ',' && b == ',' && c == ',' && d == '}' &&
                west < east && south < north, "Malformed raster sheet");
        boxes.push_back(rectangle(west,south,east,north));
    }
    require(file.eof() && !boxes.empty(), "Could not parse raster sheet index");
    row["indexed_sheets"] = identities.size();
    row["indexed_footprints"] = boxes.size();
    row["indexed_ids"] = identities;
    auto geometry = combine(std::move(boxes));
    auto previous = read(row.at("coverage"));
    if (predicate(GEOSEquals_r(ctx(), previous.get(), geometry.get()))) return;
    require(GEOSOrientPolygons_r(ctx(), geometry.get(), 0) == 0, "Cannot orient sheet footprints");
    Owner<GEOSGeoJSONWriter, GEOSGeoJSONWriter_destroy_r> writer(GEOSGeoJSONWriter_create_r(ctx()));
    require(writer != nullptr, "Cannot create GeoJSON writer");
    Owner<char, GEOSFree_r> text(GEOSGeoJSONWriter_writeGeometry_r(ctx(), writer.get(), geometry.get(), -1));
    require(text != nullptr, "Cannot export sheets");
    auto result = Json::parse(text.get());
    if (result.at("type") == "Polygon") {
        result["coordinates"] = Json::array({result.at("coordinates")});
        result["type"] = "MultiPolygon";
    }
    require(result.at("type") == "MultiPolygon", "Unexpected raster union");
    row["coverage"] = std::move(result);
}

void sync(Json& rows, const Path& bbn) {
    for (auto& row : rows) {
        if (row.at("id") == "peru-raster")
            refreshSheets(row, bbn/"src/downloader/peru_raster_sheets.inc");
        if (row.at("id") == "brazil-raster")
            refreshSheets(row, bbn/"src/raster/brazil_snapshot_coverage.inc");
        if (row.at("type") != "terrain") continue;
        auto chart = std::find_if(rows.begin(), rows.end(), [&](const auto& p){
            return p.at("id") == row.at("charts");
        });
        require(chart != rows.end() && chart->at("terrain") == row.at("id"), "Invalid terrain pair");
        row["coverage"] = chart->at("coverage");
    }
}

using Point = std::array<double, 2>;
using Ring = std::vector<Point>;

// Cut a ring at a vertical (axis 0) or horizontal (axis 1) panel edge.
Ring cut(const Ring& ring, int axis, double edge, bool below) {
    Ring result;
    auto inside = [&](const Point& p){ return below ? p[axis] <= edge : p[axis] >= edge; };
    for (std::size_t i = 0; i < ring.size(); ++i) {
        const auto& a = ring[(i + ring.size() - 1) % ring.size()];
        const auto& b = ring[i];
        if (inside(a) != inside(b)) {
            Point p;
            p[axis] = edge;
            p[1-axis] = a[1-axis] + (b[1-axis]-a[1-axis]) * (edge-a[axis]) / (b[axis]-a[axis]);
            result.push_back(p);
        }
        if (inside(b)) result.push_back(b);
    }
    return result;
}

// Clip the land here instead of using clipPath, which small SVG readers ignore.
// Leave out details below half a pixel.
template<class X, class Y>
void drawLand(const Json& land, const X& x, const Y& y, const Point& low, const Point& high, std::ostream& out) {
    out << "<path d='";
    for (const auto& part : land.at("coordinates")) {
        for (const auto& source : part) {
            Ring ring;
            for (const auto& p : source) {
                const Point q{x(p.at(0)), y(p.at(1))};
                if (ring.empty() || std::hypot(q[0]-ring.back()[0], q[1]-ring.back()[1]) >= 0.5) ring.push_back(q);
            }
            for (int axis : {0,1}) {
                ring = cut(ring, axis, low[axis], false);
                ring = cut(ring, axis, high[axis], true);
            }
            if (ring.size() < 3) continue;
            out << 'M';
            for (const auto& p : ring) out << std::round(p[0]*10)/10 << ',' << std::round(p[1]*10)/10 << ' ';
            out << 'Z';
        }
    }
    out << "' stroke='#162e40' stroke-width='0.6' fill='#162e40' fill-rule='evenodd' fill-opacity='0.2'/>\n";
}

void render(const Json& rows, std::ostream& svg) {
    const auto land = Json::parse(std::ifstream(root()/"regions/land.json"));
    std::ostringstream out;
    constexpr std::array colors{"#14788b","#b65324","#585bac","#8b3582","#59811c","#235fab","#af3c71"};
    out << R"(<g font-family="sans-serif" font-size="16" fill="#162e40">
<text x="24" y="36" font-weight="bold" font-size="22">BBN geographical selections</text>
<text x="24" y="62">Longitude and latitude in degrees. Overlap includes shared charts. Coloured areas show selections. Grey areas show land.</text>
)";
    const std::vector<std::set<std::string>> groups{{"noaa"},{"europe"},{"australia"},{"japan","peru","brazil"}};
    int top = 82;
    for (const auto& group : groups) {
        std::vector<const Json*> items;
        Parts parts;
        for (const auto& row : rows) {
            if ((row.at("type") != "vector" && row.at("type") != "virtual") ||
                !group.contains(row.at("collection").get<std::string>())) continue;
            items.push_back(&row);
            parts.push_back(read(row.at("coverage")));
        }
        auto combined = combine(std::move(parts));
        double west,south,east,north;
        require(GEOSGeom_getExtent_r(ctx(),combined.get(),&west,&south,&east,&north), "Invalid map extent");
        auto scale = std::min(540/(east-west),240/(north-south));
        auto x = [&](double lon){ return std::round((50+(lon-west)*scale)*100)/100; };
        auto y = [&](double lat){ return std::round((top+(north-lat)*scale)*100)/100; };
        // Leave room for the last legend row even as a collection grows.
        const int spacing = items.size() > 6 ? 34 : 38;
        const int height = std::max(279, 70 + (static_cast<int>(items.size()) - 1) * spacing);
        out << "<rect x='10' y='" << top-5 << "' width='940' height='" << height << "' fill='#f1f7fa'/>\n";
        for (int lon=-180; lon<=180; lon+=30) {
            if (lon < west || lon > east) continue;
            out << "<path d='M" << x(lon) << ' ' << top << 'V' << y(south) << "' stroke='#c5d4db'/>\n"
                << "<text text-anchor='middle' x='" << x(lon) << "' y='" << y(south)+18 << "'>" << lon << "</text>\n";
        }
        for (int lat=-90; lat<=90; lat += (north-south < 90 ? 15 : 30)) {
            if (lat < south || lat > north) continue;
            out << "<path d='M50 " << y(lat) << 'H' << x(east) << "' stroke='#c5d4db'/>\n"
                << "<text text-anchor='end' x='46' y='" << y(lat)+6 << "'>" << lat << "</text>\n";
        }
        for (std::size_t i = 0; i < items.size(); ++i) {
            const auto* item = items[i];
            const std::string color = i < colors.size() ? colors[i] :
                "hsl(" + std::to_string((i * 137) % 360) + ",65%,33%)";
            auto name = item->at("id").get<std::string>();
            require(name.find_first_not_of("abcdefghijklmnopqrstuvwxyz-0123456789") == name.npos, "Unsafe pack ID");
            out << "<path d='";
            for (const auto& part : item->at("coverage").at("coordinates")) {
                for (const auto& ring : part) {
                    out << 'M';
                    for (const auto& p : ring) out << x(p.at(0)) << ',' << y(p.at(1)) << ' ';
                    out << 'Z';
                }
            }
            const int line = top + 40 + static_cast<int>(i) * spacing;
            out << "' stroke='" << color << "' fill='" << color << "' fill-rule='evenodd' fill-opacity='0.49'/>\n"
                << "<rect x='628' y='" << line-14 << "' width='16' height='16' fill='" << color << "'/>\n"
                << "<text x='656' y='" << line << "'>" << name << "</text>\n";
        }
        drawLand(land, x, y, {x(west),y(north)}, {x(east),y(south)}, out);
        top += height + 11;
    }
    const int height = top + 6;
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 960 " << height << "\">\n"
        << "<rect width=\"960\" height=\"" << height << "\" fill=\"#fff\"/>\n"
        << out.str() << "</g></svg>\n";
}

void save(const Path& path, const std::string& contents) {
    auto temp = path.string()+".tmp";
    std::ofstream out(temp);
    out << contents;
    out.close();
    require(out.good(), "Failed to write " + temp);
    std::filesystem::rename(temp,path);
}
} // namespace

int main(int argc, char** argv) try {
    require(argc == 1 || argc == 2, "Usage: region_map [--preview | CHARTPLOTTER_CHECKOUT]");
    if (argc == 2 && std::string_view(argv[1]) == "--preview") {
        render(Json::parse(std::cin).at("packs"), std::cout);
        return 0;
    }
    auto dir = root()/"regions";
    auto catalog = Json::parse(std::ifstream(dir/"catalog.json"));
    auto& rows = catalog.at("packs");
    if (argc == 2) sync(rows,argv[1]);
    std::ostringstream svg;
    render(rows,svg);
    if (argc == 2) {
        std::ostringstream json;
        json << "{\"packs\":[\n";
        for (const auto& row : rows)
            json << row << (&row == &rows.back() ? "\n]}\n" : ",\n");
        save(dir/"catalog.json",json.str());
    }
    save(dir/"coverage.svg",svg.str());
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
