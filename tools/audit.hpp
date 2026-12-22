#pragma once
#include "digest.hpp"
#include "generation.hpp"

namespace bbnpack::generation {
// JSON arrays delimit identities unambiguously. Object keys and Ids are sorted.
inline std::string identityHash(const Ids& ids) {
    const auto bytes = Json(ids).dump();
    Digest digest;
    digest.add(bytes.data(), bytes.size());
    return digest.finish();
}

inline std::string inventoryHash(const Json& upstream) {
    Ids ids;
    for (auto& [id, record] : upstream.items()) ids.insert(id);
    return identityHash(ids);
}

// Audit independent jobs only after each native installer reopened its own pack.
// Compare the union to the full upstream inventory, counting shared cells once.
inline Json audit(const Json& index, const fs::path& reports) {
    Json summary = Json::object();
    std::map<std::string, Ids> unions;
    for (auto& [id, item] : index.items()) {
        if (item.at("type") != "vector") continue;
        const auto group = item.at("collection").get<std::string>();
        const auto dir = reports / ("report-" + id);
        const auto coverage = readJson(dir / "coverage.json").at(group);
        const auto manifest = readJson(dir / (id + ".manifest.json"));
        const auto installed = readJson(dir / "installed.json");
        const auto& source = manifest.at("sources").at(group);
        if (manifest.at("id") != id || manifest.at("type") != "vector" ||
            source.at("sha256") != coverage.at("source_sha256") ||
            coverage.at("unassigned") != 0 || !installed.is_object() || installed.empty() ||
            installed.size() != coverage.at("regional_counts").at(id) ||
            installed.size() != coverage.at("assigned") || installed.size() != manifest.at("chart_count") ||
            installed != readJson(dir / "prepared.json"))
            throw std::runtime_error("Invalid installed coverage for " + id);
        const Json snapshot = {{"source", source}, {"inventory_sha256", coverage.at("inventory_sha256")},
            {"eligible", coverage.at("eligible")}, {"shared_references", coverage.at("shared_references")},
            {"bands", coverage.at("collection_bands")}, {"regions", coverage.at("regional_counts")},
            {"generator", manifest.at("generator")}};
        auto& row = summary[group];
        if (row.is_null()) row = {{"snapshot", snapshot}, {"references", 0u}};
        if (row.at("snapshot") != snapshot)
            throw std::runtime_error("Mixed catalogue or generator revisions in " + group);
        row["references"] = row.at("references").get<std::size_t>() + installed.size();
        for (auto& [key, fingerprint] : installed.items()) {
            std::string_view name = key;
            if (group != "noaa") {
                constexpr std::string_view prefix = "openseamap:";
                if (!name.starts_with(prefix)) throw std::runtime_error("Wrong provider for " + key);
                name.remove_prefix(prefix.size());
            }
            if (name.empty() || !fingerprint.is_string() || fingerprint.get_ref<const std::string&>().empty())
                throw std::runtime_error("Invalid inventory entry for " + id);
            unions[group].emplace(name);
        }
    }
    if (unions.empty()) throw std::runtime_error("No vector regions to audit");
    for (const auto& [group, ids] : unions) {
        auto& row = summary.at(group);
        const auto& snapshot = row.at("snapshot");
        if (snapshot.at("eligible") != ids.size() || snapshot.at("inventory_sha256") != identityHash(ids) ||
            snapshot.at("shared_references") != row.at("references").get<std::size_t>() - ids.size())
            throw std::runtime_error("Installed chart union differs from source for " + group);
        row["unique_installed"] = ids.size();
    }
    return summary;
}
} // namespace bbnpack::generation
