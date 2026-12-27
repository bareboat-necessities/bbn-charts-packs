// BBN universal release orchestration. Linux amd64 generation only.
#pragma once

#include "common.hpp"
#include "coverage.hpp"
#include <nlohmann/json.hpp>
#include <sqlite3.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace bbnpack::generation {
namespace fs = std::filesystem;
using Json = nlohmann::json;
using Ids = std::set<std::string>;

inline Json readJson(const fs::path& file) {
    std::ifstream stream(file);
    if (!stream) throw std::runtime_error("Cannot open " + file.string());
    return Json::parse(stream);
}

inline void writeText(const fs::path& path, const std::string& data) {
    std::ofstream stream;
    stream.exceptions(std::ios::failbit | std::ios::badbit);
    stream.open(path);
    stream << data;
    stream.close();
}

inline Json catalogue() {
    const Json catalog = readJson(root() / "regions/catalog.json");
    Json result = Json::object();
    for (const auto& item : catalog.at("packs")) {
        result[item.at("id").get<std::string>()] = item;
    }
    if (result.empty() || result.size() > 1024 || result.size() != catalog.at("packs").size())
        throw std::runtime_error("Invalid catalogue size or duplicate pack ID");
    return result;
}

inline Json select(const Json& index, const std::string& selector, int weekday) {
    if (index.contains(selector)) return Json::array({selector});
    Json ids = Json::array();
    for (auto& [id, item] : index.items()) {
        auto& group = item.at("collection");
        auto& type = item.at("type");
        bool matches = false;
        if (selector == "weekly") {
            switch (weekday) { // Sunday is 0, reserved for catalogue maintenance.
            case 1: matches = type == "virtual" || group == "noaa"; break;
            case 2: matches = group == "japan"; break;
            case 3: matches = type == "hydro" || group == "world"; break;
            case 4: matches = group == "europe"; break;
            case 5: matches = group == "noaa"; break;
            case 6: matches = group == "australia"; break;
            }
        } else {
            matches = selector == "all" || type == selector || group == selector ||
                      item.at("provider") == selector || "region:" + item.at("region").get<std::string>() == selector;
        }
        if (matches) ids.push_back(id);
    }
    if (ids.empty() && selector != "weekly") throw std::invalid_argument("Unknown pack, region or category");
    // Start smaller jobs before the long terrain builds in a full matrix.
    std::stable_partition(ids.begin(), ids.end(), [&](const Json& id) {
        return index.at(id.get<std::string>()).at("type") != "terrain";
    });
    return ids;
}

class Query {
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db{nullptr, sqlite3_close};
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement{nullptr, sqlite3_finalize};
public:
    Query(const fs::path& file, const char* sql) {
        sqlite3* handle = nullptr;
        const int status = sqlite3_open_v2(file.c_str(), &handle, SQLITE_OPEN_READONLY, nullptr);
        db.reset(handle);
        if (status != SQLITE_OK) throw std::runtime_error("Cannot read " + file.string());
        sqlite3_stmt* stmt = nullptr;
        if (sqlite3_prepare_v2(handle, sql, -1, &stmt, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(handle));
        statement.reset(stmt);
    }
    bool next() {
        const int result = sqlite3_step(statement.get());
        if (result == SQLITE_DONE) return false;
        if (result != SQLITE_ROW) throw std::runtime_error(sqlite3_errmsg(db.get()));
        return true;
    }
    std::string text(int column) const {
        const auto* value = sqlite3_column_text(statement.get(), column);
        if (!value) throw std::runtime_error("Missing inventory field");
        return reinterpret_cast<const char*>(value);
    }
    std::int64_t count() {
        if (!next()) throw std::runtime_error("Missing aggregate");
        return sqlite3_column_int64(statement.get(), 0);
    }
};

// A previous generator may provide only outlines. Never advertise a mesh
// based on the command-line option or the presence of routing.sqlite alone.
inline Json routingMetrics(const fs::path& db) {
    Json result = {{"routing_bytes", fs::file_size(db)}};
    if (!Query(db, "SELECT count(*) FROM sqlite_schema WHERE type='table' AND name='mesh_v1'").count())
        return result;
    if (Query(db, "SELECT count(*) FROM mesh_v1 WHERE typeof(portals)!='blob' OR length(portals)=0 "
                  "OR length(portals)%24!=0 OR typeof(checksum)!='integer'").count())
        throw std::runtime_error("Invalid routing mesh record");
    result["routing_mesh_schema"] = 1;
    result["routing_triangles"] = Query(db, "SELECT coalesce(sum(length(portals)/24),0) FROM mesh_v1").count();
    result["routing_mesh_bytes"] = Query(db, "SELECT coalesce(sum(length(portals)),0) FROM mesh_v1").count();
    return result;
}

inline Json verifyInventory(const fs::path& cache, const Ids& expected) {
    Query query(cache / "chart-inventory.sqlite", R"(
        SELECT h.identity, r.generation_manifest, r.fingerprint FROM head h
        JOIN revision r ON r.id=h.active WHERE h.collection='installed')");
    Json result = Json::object();
    // The reader rejects a pack whose meshes differ from its mesh_format.
    const auto order = "/p/" + std::string(meshFormat.substr(meshFormat.rfind('-') + 1)) + "-";
    while (query.next()) {
        auto id = query.text(0);
        fs::path relative = query.text(1);
        auto digest = query.text(2);
        if (!query.text(1).starts_with("dataset-generations/" + digest + order))
            throw std::runtime_error("Unexpected prepared mesh format for " + id);
        if (!expected.contains(id) || result.contains(id) || relative.empty() ||
            relative.has_root_path() || std::find(relative.begin(), relative.end(), "..") != relative.end() ||
            !fs::is_regular_file(cache / relative) || digest.empty())
            throw std::runtime_error("Unexpected or incomplete publication record for " + id);
        result[id] = digest;
    }
    if (result.empty() || result.size() != expected.size())
        throw std::runtime_error("Installed coverage mismatch, expected " + std::to_string(expected.size()) +
                                 ", found " + std::to_string(result.size()));
    return result;
}

// Copies of one file can be up to a day old on NOAA's servers, which keep a
// separate one for each content encoding. Ask for the others until the polygons
// and the active list come from the same release. GET(file, encoding, target)
// downloads one of the two.
template<class Get>
void matchingCatalogues(const fs::path& polygons, const fs::path& active, const Get& get) {
    static constexpr std::array encodings{"", "gzip", "br"};
    const auto copy = [](const fs::path& file, std::size_t index) {
        return fs::path(file.string() + "." + encodings.at(index));
    };
    for (std::size_t last = 0; last < encodings.size(); ++last) {
        auto list = std::async(std::launch::async, [&] { get(active, encodings[last], copy(active, last)); });
        get(polygons, encodings[last], copy(polygons, last));
        list.get();
        for (std::size_t i = 0; i < 2 * last + 1; ++i) {
            // The new copies together first, then each with the earlier ones.
            const auto first = copy(polygons, i <= last ? last : i - last - 1);
            const auto second = copy(active, i == 0 || i > last ? last : i - 1);
            try { verifyNoaaCatalogues(first, second); }
            catch (const CatalogueMismatch& error) {
                if (last + 1 == encodings.size() && i == 2 * last) throw;
                if (i == 0) std::cerr << error.what() << ". Asking for other copies.\n";
                continue;
            }
            fs::rename(first, polygons);
            fs::rename(second, active);
            return;
        }
    }
}

struct Download {
    std::string url;
    std::uint64_t bytes;
    std::string digest;
};

// Stores the required packs in `target`. Depths of a 15 degree square share a
// file, which stays beside the catalogue. Chartplotter reads them one by one.
inline void fetchOsea(const fs::path& source, const fs::path& target, const Ids& required) {
    const Json catalog = oseaCatalogue(source);
    const auto shared = source.parent_path() / "depths";
    fs::create_directories(target);
    fs::create_directories(shared);
    std::map<fs::path, Download> tasks;
    std::map<std::string, const Json*> depths;
    const auto add = [&](const fs::path& directory, const std::string& name) {
        const auto& asset = catalog.at("assets").at(name);
        tasks.try_emplace(directory / name, Download{asset.at("url"), asset.at("bytes"), asset.at("sha256")});
    };
    // An upstream container may be shared by many logical chart identities.
    for (const auto& tile : catalog.at("tiles")) {
        const auto name = tile.at("pack").get<std::string>();
        if (!required.contains(name)) continue;
        add(target, name);
        if (!tile.contains("depth")) continue;
        const auto& depth = tile.at("depth");
        add(shared, depth.at("pack"));
        depths.try_emplace(depth.at("sha256"), &depth);
    }
    for (const auto& name : required)
        if (!tasks.contains(target / name)) throw std::runtime_error("Missing OSEA asset " + name);
    std::vector<std::map<fs::path, Download>::const_iterator> queue;
    for (auto it = tasks.cbegin(); it != tasks.cend(); ++it) queue.push_back(it);
    std::atomic_size_t next{};
    std::vector<std::future<void>> workers;
    for (std::size_t i = 0; i < std::min<std::size_t>(4, queue.size()); ++i) {
        workers.emplace_back(std::async(std::launch::async, [&] {
            for (;;) {
                const auto pos = next.fetch_add(1);
                if (pos >= queue.size()) break;
                auto& [path, asset] = *queue[pos];
                if (!fs::exists(path)) fetch(asset.url, path, asset.bytes);
                if (fs::file_size(path) != asset.bytes || sha256(path) != asset.digest)
                    throw std::runtime_error("Invalid OSEA bytes for " + path.filename().string());
            }
        }));
    }
    for (auto& worker : workers) worker.get();
    for (const auto& [digest, depth] : depths) {
        std::ifstream input(shared / depth->at("pack").get<std::string>(), std::ios::binary);
        input.seekg(depth->at("offset").get<std::streamoff>());
        std::string bytes(depth->at("bytes").get<std::size_t>(), '\0');
        input.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        const auto path = target / (digest + ".depth.pack");
        writeText(path, bytes);
        if (!input || sha256(path) != digest) throw std::runtime_error("Invalid OSEA depth " + digest);
    }
}
} // namespace bbnpack::generation
