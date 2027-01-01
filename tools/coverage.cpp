// Copyright (c) 2026 Mikhail Grushinskiy
#include "coverage.hpp"
#include "coverage_geometry.hpp"
#include "common.hpp"
#include "digest.hpp"

#include <libxml/xmlreader.h>
#include <zstd.h>
#include <cctype>
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <map>
#include <set>
#include <sstream>
#include <string_view>

namespace bbnpack {
namespace {
using namespace geo;
using Json = nlohmann::json;
using Path = std::filesystem::path;
using Active = std::map<std::string, std::string>;



// Parse one record at a time, retaining no pointers when the reader advances.
template<class Visit>
void records(const Path& file, std::string_view name, Visit visit) {
    std::unique_ptr<xmlTextReader, decltype(&xmlFreeTextReader)> input(
        xmlReaderForFile(file.c_str(), nullptr, XML_PARSE_NONET | XML_PARSE_NOBLANKS | XML_PARSE_COMPACT),
        xmlFreeTextReader);
    auto* r = input.get();
    require(r, "Cannot open " + file.string());
    int state = xmlTextReaderRead(r);
    while (state == 1) {
        const int type = xmlTextReaderNodeType(r);
        require(type != XML_READER_TYPE_DOCUMENT_TYPE, "Unexpected DTD in catalogue");
        if (type == XML_READER_TYPE_ELEMENT &&
            name == reinterpret_cast<const char*>(xmlTextReaderConstLocalName(r))) {
            auto* node = xmlTextReaderExpand(r);
            require(node, "Malformed catalogue record");
            visit(node);
            state = xmlTextReaderNext(r);
        } else {
            state = xmlTextReaderRead(r);
        }
    }
    require(state == 0, "Truncated XML catalogue");
}

std::string content(xmlNode* n) {
    std::unique_ptr<xmlChar, xmlFreeFunc> value(xmlNodeGetContent(n), xmlFree);
    require(value != nullptr, "Missing XML content");
    std::string s(reinterpret_cast<const char*>(value.get()));
    auto pos = s.find_first_not_of(" \t\r\n");
    return pos == s.npos ? "" : s.substr(pos, s.find_last_not_of(" \t\r\n")-pos+1);
}

template<class Visit>
void descendants(xmlNode* node, const Visit& visit) {
    for (auto* n = node->children; n; n = n->next) {
        if (n->type != XML_ELEMENT_NODE) continue;
        visit(n, std::string_view(reinterpret_cast<const char*>(n->name)));
        descendants(n, visit);
    }
}

bool validCell(const std::string& id) {
    return id.size() == 8 && id.starts_with("US") && id[2] >= '1' && id[2] <= '6' &&
           id.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") == id.npos;
}

Active activeCells(const Path& file) {
    Active known;
    std::set<std::string> seen;
    records(file, "cell", [&](xmlNode* cell) {
        std::string id, status, edition, update;
        descendants(cell, [&](xmlNode* n, std::string_view key) {
            if (key == "name") id = content(n);
            if (key == "status") status = content(n);
            if (key == "edtn") edition = content(n);
            if (key == "updn") update = content(n);
        });
        require(validCell(id) && seen.insert(id).second && (status == "Active" || status == "Cancelled"),
                "Malformed NOAA active inventory");
        if (status == "Active") {
            require(!edition.empty() && !update.empty(), "Missing active edition for " + id);
            known.emplace(id, edition + "." + update);
        }
    });
    require(!known.empty(), "Empty active inventory");
    return known;
}

Geometry ring(xmlNode* node, double& firstX, bool hole) {
    std::vector<double> xy;
    descendants(node, [&](xmlNode* n, std::string_view tag) {
        if (tag != "pos" && tag != "posList") return;
        std::string s = content(n);
        const char* cursor = s.data();
        auto number = [&]() {
            while (*cursor && std::isspace(static_cast<unsigned char>(*cursor))) ++cursor;
            double v{};
            auto parsed = std::from_chars(cursor, s.data()+s.size(), v);
            require(parsed.ec == std::errc{}, "Malformed NOAA polygon");
            cursor = parsed.ptr;
            return v;
        };
        while (*cursor) {
            // NOAA ISO 19115 GML uses latitude before longitude.
            const double y = number();
            double x = number();
            require(std::abs(x) <= 360 && std::abs(y) <= 90, "Invalid NOAA coordinates");
            if (!xy.empty() || hole) {
                double prev = xy.empty() ? firstX : xy[xy.size()-2];
                x += 360 * std::nearbyint((prev-x)/360);
            } else firstX = x;
            xy.push_back(x);
            xy.push_back(y);
        }
    });
    require(xy.size() >= 6, "Empty NOAA polygon");
    if (xy[0] != xy[xy.size()-2] || xy[1] != xy.back()) {
        xy.push_back(xy[0]);
        xy.push_back(xy[1]);
    }
    auto* seq = GEOSCoordSeq_copyFromBuffer_r(ctx(), xy.data(), xy.size()/2, 0, 0);
    require(seq, "Invalid geographic coordinates");
    return checked(GEOSGeom_createLinearRing_r(ctx(), seq));
}

Geometry polygon(xmlNode* poly) {
    Geometry outer;
    Parts holes;
    double first{};
    descendants(poly, [&](xmlNode* n, std::string_view key) {
        if (key == "exterior") outer = ring(n, first, false);
        if (key == "interior") holes.push_back(ring(n, first, true));
    });
    require(outer != nullptr, "Missing exterior ring");
    std::vector<GEOSGeometry*> parts;
    parts.reserve(holes.size());
    for (auto& hole : holes) parts.push_back(hole.release());
    return checked(GEOSGeom_createPolygon_r(ctx(), outer.release(), parts.data(), parts.size()));
}

Geometry wrapped(Geometry g) {
    if (!predicate(GEOSisValid_r(ctx(), g.get()))) g = checked(GEOSMakeValid_r(ctx(), g.get()));
    double lo, south, hi, north;
    require(GEOSGeom_getExtent_r(ctx(), g.get(), &lo, &south, &hi, &north) &&
            south >= -90 && south < north && north <= 90 && hi > lo && hi-lo <= 360 &&
            lo >= -720 && hi <= 720, "Invalid NOAA extent");
    if (lo >= -180 && hi <= 180) return g;
    auto world = rectangle(-180,-90,180,90);
    Parts pieces;
    for (int k = std::floor((lo+180)/360); k <= std::floor((hi+180)/360); ++k) {
        auto moved = checked(GEOSGeom_transformXY_r(ctx(), g.get(),
            [](double* x, double*, void* p) { *x -= 360 * *static_cast<int*>(p); return 1; }, &k));
        pieces.push_back(checked(GEOSIntersection_r(ctx(), moved.get(), world.get())));
    }
    return combine(std::move(pieces));
}

struct Cell {
    std::string id, revision;
    Parts include, exclude;
};

bool withdrawn(const std::string& status) {
    return status == "obsolete" || status == "withdrawn" || status == "canceled" || status == "cancelled";
}

std::vector<Cell> noaa(const Path& source, const Active& known) {
    std::vector<Cell> cells;
    std::map<std::string, size_t> indices;
    auto add = [&](const std::string& id, const std::string& rev, bool exclusion, Geometry geom) {
        auto [pos, fresh] = indices.emplace(id, cells.size());
        if (fresh) cells.push_back({id, rev, {}, {}});
        auto& row = cells[pos->second];
        require(row.revision == rev, "Conflicting editions for " + id);
        (exclusion ? row.exclude : row.include).push_back(wrapped(std::move(geom)));
    };
    std::ifstream stream(source);
    std::string version;
    stream >> version;
    if (version == "NOAA-ENC-COVERAGE-2") {
        unsigned count{};
        stream >> count;
        for (unsigned i = 0; i < count; ++i) {
            std::string id, edition, date, status, hex;
            double bound;
            int exclusion;
            unsigned scale;
            require((stream >> id >> bound >> bound >> bound >> bound >> std::quoted(edition)
                     >> std::quoted(date) >> std::quoted(status) >> scale >> exclusion >> hex) &&
                     validCell(id) && (exclusion == 0 || exclusion == 1), "Invalid NOAA index");
            if (!withdrawn(status)) {
                add(id, edition + "@" + date, exclusion, checked(GEOSGeomFromHEX_buf_r(
                    ctx(), reinterpret_cast<const unsigned char*>(hex.data()), hex.size())));
            }
        }
        require(count && !(stream >> version) && stream.eof(), "Invalid NOAA index length");
    } else {
        records(source, "MD_DataIdentification", [&](xmlNode* record) {
            std::string id, status, edition, date;
            std::vector<xmlNode*> extents;
            descendants(record, [&](xmlNode* n, std::string_view key) {
                if (key == "title" && n->parent->parent && n->parent->parent->parent == record && id.empty()) {
                    auto title = content(n);
                    if (validCell(title)) id = title;
                }
                if (key == "edition" && edition.empty()) edition = content(n);
                if (key == "Date") date = std::max(date, content(n));
                if (key == "MD_ProgressCode" && status.empty()) status = content(n);
                if (key == "EX_BoundingPolygon") extents.push_back(n);
            });
            if (id.empty() || withdrawn(status)) return;
            bool found = false;
            for (auto* e : extents) {
                bool exclusion = false;
                std::vector<xmlNode*> polygons;
                descendants(e, [&](xmlNode* n, std::string_view key) {
                    if (key == "extentTypeCode") {
                        auto val = content(n);
                        exclusion = val == "false" || val == "0";
                    }
                    if (key == "Polygon") polygons.push_back(n);
                });
                for (auto* p : polygons) {
                    add(id, edition + "@" + date, exclusion, polygon(p));
                    found = true;
                }
            }
            if (!found && (known.empty() || known.contains(id))) throw CatalogueMismatch("Missing footprint for " + id);
        });
    }
    if (!known.empty()) {
        for (auto& row : cells) {
            auto it = known.find(row.id);
            if (it == known.end() || row.revision.substr(0,row.revision.find('@')) != it->second)
                throw CatalogueMismatch("NOAA active inventory mismatch for " + row.id);
        }
        if (known.size() != cells.size()) throw CatalogueMismatch("NOAA active inventory mismatch");
    }
    return cells;
}

std::string checksum(const Json& value) {
    auto s = value.get<std::string>();
    require(s.size() == 64 && s.find_first_not_of("0123456789abcdef") == std::string::npos,
            "Invalid OSEA checksum");
    return s;
}

template<class Add>
void osea(const std::string& collection, const Path& source, Add add) {
    const auto cat = oseaCatalogue(source);
    require(cat.at("releases").at("charts") == std::string(oseaBase) + "tiles-" + collection + "-v7-",
            "OSEA catalogue of another region");
    std::map<std::string, uint64_t> packs;
    for (const auto& tile : cat.at("tiles")) {
        auto id = tile.at("id").get<std::string>();
        require(id.size() >= 11 && id.starts_with('b') && id[1] >= '1' && id[1] <= '4' &&
                id[2] == '_' && id.ends_with(".osea"), "Invalid OSEA tile");
        int band = id[1] - '0';
        auto step = std::array{150000000,50000000,12500000,2500000}[band-1];
        const char* next = id.data()+3;
        const char* end = id.data()+id.size()-5;
        auto coordinate = [&](int limit, bool last) {
            int n{};
            auto [p, ec] = std::from_chars(next, end, n);
            require(ec == std::errc{} && n % step == 0 && n >= -limit && n <= limit-step &&
                    (last ? p == end : p < end && *p == '_') &&
                    std::string_view(next, p-next) == std::to_string(n), "Invalid OSEA grid");
            next = p+1;
            return n;
        };
        int x = coordinate(1800000000, false);
        int y = coordinate(900000000, true);
        auto geometry = rectangle(x/1e7, y/1e7, (x+step)/1e7, (y+step)/1e7);
        auto asset = tile.at("pack").get<std::string>();
        auto& entry = cat.at("assets").at(asset);
        require(checksum(entry.at("sha256"))+".pack" == asset && entry.at("band") == band &&
                tile.at("features").is_array() && tile.at("features").size() == (band == 4 ? 2u : 1u),
                "Invalid OSEA pack or view");
        packs[asset] = tile.at("offset").get<uint64_t>() + tile.at("length").get<uint64_t>();
        Json depth = nullptr;
        if (tile.contains("depth")) depth = checksum(tile.at("depth").at("sha256")) + ".depth.pack";
        add(id.substr(0,id.size()-5), geometry, checksum(tile.at("sha256")), asset, depth);
    }
    for (const auto& [name, entry] : cat.at("assets").items()) {
        if (!entry.contains("band")) continue;
        require(packs.contains(name), "Missing OSEA asset");
        require(entry.at("bytes") == packs.at(name), "Incomplete OSEA source coverage");
    }
}
} // namespace

Json oseaCatalogue(const Path& source) {
    std::ifstream input(source, std::ios::binary);
    std::string text(std::istreambuf_iterator<char>(input), {});
    require(input && !text.empty(), "Cannot read OSEA catalogue");
    if (text.starts_with("\x28\xb5\x2f\xfd")) {
        // A frame with a signature can follow. It holds no content.
        const auto size = ZSTD_getFrameContentSize(text.data(), text.size());
        require(size <= (256u << 20), "Invalid OSEA catalogue size");
        std::string plain(size, '\0');
        const auto read = ZSTD_decompress(plain.data(), plain.size(), text.data(), text.size());
        require(!ZSTD_isError(read) && read == size, "Damaged OSEA catalogue");
        text = std::move(plain);
    }
    auto cat = Json::parse(text);
    require(cat.at("format") == 7 && cat.at("schema") == 7 && cat.at("coveragePolicy") == 3 &&
            cat.at("tiles").is_array() && cat.at("assets").is_object(), "Expected OSEA v7");
    require(!cat.contains("progress") || cat.at("progress").value("complete", true),
            "Incomplete upstream publication");
    const auto charts = cat.at("releases").at("charts").get<std::string>();
    require(charts.starts_with(oseaBase), "Invalid OSEA address");
    for (auto& [name, entry] : cat.at("assets").items()) {
        const auto square = entry.at("square").get<std::string>();
        // The name becomes a file. A kind to come may have any plain ending.
        require(name.starts_with(checksum(entry.at("sha256")) + ".") && name.size() > 65 &&
                name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789", 65) == std::string::npos && square.size() <= 8 &&
                square.find_first_not_of("nsew-0123456789") == std::string::npos &&
                entry.at("bytes").is_number_unsigned() && entry.at("bytes") > 0 && entry.at("bytes") <= (128u << 20),
                "Invalid OSEA asset");
        entry["url"] = charts + square + "/" + name;
    }
    const auto range = [](const Json& part, uint64_t offset, const char* key, const Json& asset) {
        require(part.at(key).is_number_unsigned() && part.at(key) > 0, "Invalid OSEA asset length");
        const auto length = part.at(key).get<uint64_t>(), size = asset.at("bytes").get<uint64_t>();
        require(offset <= size && length <= size - offset, "Invalid OSEA asset length");
        return offset + length;
    };
    std::map<std::string, uint64_t> ends;
    for (auto& tile : cat.at("tiles")) {
        // Slices lie back to back.
        const auto& asset = cat.at("assets").at(tile.at("pack").get<std::string>());
        auto& end = ends[tile.at("pack").get<std::string>()];
        require(tile.value("offset", end) == end, "Invalid OSEA pack or view");
        tile["offset"] = end;
        end = range(tile, end, "length", asset);
        if (!tile.contains("depth")) continue;
        const auto& depth = tile.at("depth");
        const auto& group = cat.at("assets").at(depth.at("pack").get<std::string>());
        require(group.at("kind") == "depth" && group.at("square") == asset.at("square") &&
                depth.at("offset").is_number_unsigned(), "Invalid OSEA depth");
        checksum(depth.at("sha256"));
        range(depth, depth.at("offset").get<uint64_t>(), "bytes", group);
    }
    return cat;
}

std::map<std::string, std::string> verifyNoaaCatalogues(const Path& polygons, const Path& active) {
    const auto known = activeCells(active);
    noaa(polygons, known);
    return {known.begin(), known.end()};
}

nlohmann::json plan(const std::string& collection, const Path& source, const Path& active) {
    auto rows = Json::parse(std::ifstream(root() / "regions/catalog.json"));
    Json packs = Json::object(), inventory = Json::object();
    std::map<std::string, Mask> masks;
    Parts parts;
    for (const auto& row : rows.at("packs")) {
        if (row.at("collection") != collection || row.at("type") != "vector") continue;
        auto name = row.at("id").get<std::string>();
        auto g = read(row.at("coverage"));
        parts.push_back(checked(GEOSGeom_clone_r(ctx(), g.get())));
        require(masks.try_emplace(name, std::move(g)).second, "Duplicate region");
        packs[name] = Json::array();
    }
    require(!masks.empty(), "Unknown vector collection");
    Mask footprint(combine(std::move(parts)));
    Owner<GEOSWKBWriter, GEOSWKBWriter_destroy_r> writer(GEOSWKBWriter_create_r(ctx()));
    require(writer != nullptr, "Cannot initialize WKB writer");
    GEOSWKBWriter_setByteOrder_r(ctx(), writer.get(), GEOS_WKB_NDR);
    std::map<std::string, size_t> bands, counts;
    size_t references = 0;
    auto add = [&](std::string name, Geometry& g, const std::string& rev,
                   const std::string& asset, const Json& depth) {
        require(area(g) > 0, "Empty coverage for " + name);
        require(footprint.covers(g) ||
                area(checked(GEOSDifference_r(ctx(), g.get(), footprint.geometry.get()))) <= 1e-12,
                "Extend regional masks to cover " + name);
        std::vector<std::string> owners;
        for (const auto& [key, mask] : masks)
            if (mask.overlapsArea(g)) owners.push_back(key);
        require(!owners.empty(), "Unassigned chart " + name);
        require(GEOSNormalize_r(ctx(), g.get()) == 0, "Failed to normalize footprint");
        size_t size{};
        Owner<unsigned char, GEOSFree_r> wkb(GEOSWKBWriter_write_r(ctx(), writer.get(), g.get(), &size));
        require(wkb != nullptr, "Cannot serialize footprint");
        Digest digest;
        digest.add(wkb.get(), size);
        auto hash = digest.finish();
        // OSEA logical bands 4 and 5 reference one physical frame.
        bool shared = name.starts_with("b4_");
        for (int i = 0; i <= int(shared); ++i) {
            if (i) name[1] = '5';
            int band = name[collection == "noaa" ? 2 : 1] - '0';
            require(!inventory.contains(name), "Duplicate chart " + name);
            inventory[name] = {{"bands", Json::array({band})}, {"asset", asset}, {"depth", depth},
                               {"revision", rev}, {"footprint_sha256", hash}};
            ++bands[std::to_string(band)];
            for (const auto& key : owners) {
                packs[key].push_back(name);
                ++references;
            }
        }
    };
    if (collection == "noaa") {
        auto cells = noaa(source, active.empty() ? Active{} : activeCells(active));
        for (auto& cell : cells) {
            auto shape = combine(std::move(cell.include));
            if (!cell.exclude.empty()) {
                auto excluded = combine(std::move(cell.exclude));
                shape = checked(GEOSDifference_r(ctx(), shape.get(), excluded.get()));
            }
            add(cell.id, shape, cell.revision, cell.id+".zip", nullptr);
        }
    } else {
        require(active.empty(), "Only NOAA supports the active list");
        osea(collection, source, add);
    }
    require(!inventory.empty(), "Missing source coverage");
    for (const auto& [key, ids] : packs.items()) counts[key] = ids.size();
    Json result = {{"source_sha256",sha256(source)}, {"counts",counts}, {"bands",bands},
                   {"unique_cells",inventory.size()}, {"shared_references",references-inventory.size()}};
    result["packs"] = std::move(packs);
    result["inventory"] = std::move(inventory);
    return result;
}

void verifyCoverage(const Json& expected, const Json& actual) {
    require(actual.is_object() && expected.at("packs").size() == actual.size(), "Missing or extra region");
    for (const auto& [region, ids] : expected.at("packs").items()) {
        const auto& records = actual.at(region);
        require(records.is_object() && records.size() == ids.size(), "Cell mismatch in " + region);
        for (const auto& key : ids) {
            auto cell = key.get<std::string>();
            for (auto field : {"revision", "bands", "footprint_sha256", "depth"})
                require(expected.at("inventory").at(cell).at(field) == records.at(cell).at(field),
                        region + "/" + cell + ": mismatch in " + field);
        }
    }
}
} // namespace bbnpack
