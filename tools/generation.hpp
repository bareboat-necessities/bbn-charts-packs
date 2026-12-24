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
inline const std::string oseaBase = "https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/";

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

inline void fetchOsea(const fs::path& source, const fs::path& target, const Ids& required) {
    const Json catalog = readJson(source);
    if (catalog.contains("progress") && !catalog.at("progress").value("complete", true))
        throw std::runtime_error("Incomplete upstream publication");
    fs::create_directories(target);
    std::map<std::string, Download> tasks;
    const auto add = [&](const std::string& filename, const std::string& url, const Json& entry, bool depth) {
        const auto hash = entry.at("sha256").get<std::string>();
        const auto bytes = entry.at("bytes").get<std::uint64_t>();
        if (hash.size() != 64 || hash.find_first_not_of("0123456789abcdef") != std::string::npos ||
            filename != hash + (depth ? ".depth.pack" : ".pack") || !url.starts_with(oseaBase) ||
            !url.ends_with("/" + filename) || bytes == 0 || bytes > (128u << 20))
            throw std::runtime_error("Invalid OSEA package descriptor");
        tasks.try_emplace(filename, Download{url, bytes, hash});
    };
    // An upstream container may be shared by many logical chart identities.
    for (const auto& tile : catalog.at("tiles")) {
        const auto name = tile.at("pack").get<std::string>();
        if (!required.contains(name)) continue;
        const Json& asset = catalog.at("assets").at(name);
        const auto url = asset.at("url").get<std::string>();
        add(name, url, asset, false);
        if (tile.contains("depth")) {
            const auto& depth = tile.at("depth");
            const auto file = depth.at("sha256").get<std::string>() + ".depth.pack";
            add(file, url.substr(0, url.rfind('/') + 1) + file, depth, true);
        }
    }
    for (const auto& name : required)
        if (!tasks.contains(name)) throw std::runtime_error("Missing OSEA asset " + name);
    std::vector<std::map<std::string, Download>::const_iterator> queue;
    for (auto it = tasks.cbegin(); it != tasks.cend(); ++it) queue.push_back(it);
    std::atomic_size_t next{};
    std::vector<std::future<void>> workers;
    for (std::size_t i = 0; i < std::min<std::size_t>(4, queue.size()); ++i) {
        workers.emplace_back(std::async(std::launch::async, [&] {
            for (;;) {
                const auto pos = next.fetch_add(1);
                if (pos >= queue.size()) break;
                auto& [name, asset] = *queue[pos];
                auto path = target / name;
                if (!fs::exists(path)) fetch(asset.url, path, asset.bytes);
                if (fs::file_size(path) != asset.bytes || sha256(path) != asset.digest)
                    throw std::runtime_error("Invalid OSEA bytes for " + name);
            }
        }));
    }
    for (auto& worker : workers) worker.get();
}
} // namespace bbnpack::generation
