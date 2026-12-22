#include "generation.hpp"
#include "visual.hpp"

#include <cstdlib>
#include <iostream>

namespace {
using namespace bbnpack::generation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void reject(auto&& action) {
    try {
        action();
    } catch (const std::exception&) {
        return;
    }
    throw std::runtime_error("Accepted invalid input");
}

void schedule() {
    const auto packs = catalogue();
    for (const auto& [id, item] : packs.items())
        check(bbnpack::hasSnapshots(id) == (item.at("type") == "vector"), "Unexpected visual test coverage");
    Ids ids;
    for (int day = 0; day < 7; ++day) {
        const auto selection = select(packs, "weekly", day);
        if (!day) check(selection.empty(), "Sunday must be reserved for maintenance");
        for (const auto& id : selection) ids.insert(id.get<std::string>());
    }
    check(ids.size() == packs.size(), "Incomplete schedule");
    check(select(packs, "europe", 1).size() == 10, "European selection");
    check(select(packs, "region:noaa-east", 1).size() == 2, "Regional selection");
    check(select(packs, "terrain", 1).size() == 15, "Terrain selection");
    check(select(packs, "osea-japan", 1) == Json::array({"osea-japan"}), "Single selection");
    reject([&]{ select(packs, "../typo", 1); });
}

void assets(const fs::path& dir) {
    writeText(dir / "test", "test");
    const auto checksum = bbnpack::sha256(dir / "test");
    const auto name = checksum + ".pack";
    const auto file = dir / "catalog.json";
    Json catalog;
    catalog["tiles"] = Json::array({Json{{"pack", name}}, Json{{"pack", name}}});
    catalog["assets"][name] = {{"url", oseaBase + "tag/" + name}, {"bytes", 4}, {"sha256", checksum}};
    writeText(file, catalog.dump());
    writeText(dir / name, "bad!");
    reject([&]{ fetchOsea(file, dir, {name}); });
    writeText(dir / name, "test");
    fetchOsea(file, dir, {name});
    reject([&]{ fetchOsea(file, dir, {"unknown"}); });
    catalog["progress"]["complete"] = false;
    writeText(file, catalog.dump());
    reject([&]{ fetchOsea(file, dir, {name}); });
}

void inventory(const fs::path& dir) {
    sqlite3* db{};
    check(sqlite3_open((dir / "chart-inventory.sqlite").c_str(), &db) == SQLITE_OK, "Open fixture");
    check(sqlite3_exec(db, R"(
        CREATE TABLE head(collection, identity, active);
        CREATE TABLE revision(id, generation_manifest, fingerprint);
        INSERT INTO head VALUES('installed', 'chart', 1);
        INSERT INTO revision VALUES(1,'manifest','digest');
    )", nullptr, nullptr, nullptr) == SQLITE_OK, "Create fixture");
    sqlite3_close(db);
    reject([&]{ verifyInventory(dir, {"chart"}); });
    writeText(dir / "manifest", "manifest");
    check(verifyInventory(dir, {"chart"}) == Json{{"chart", "digest"}}, "Inventory mismatch");
    reject([&]{ verifyInventory(dir, {"chart", "missing"}); });
    reject([&]{ verifyInventory(dir, {"other"}); });
}
} // namespace

int main() {
    schedule();
    auto work = (fs::temp_directory_path() / "bbnpak-test-XXXXXX").string();
    if (!mkdtemp(work.data())) throw std::runtime_error("Cannot create test directory");
    try {
        assets(work);
        inventory(work);
    } catch (...) {
        fs::remove_all(work);
        throw;
    }
    fs::remove_all(work);
    std::cout << "Schedule, inventory and OSEA integrity tests passed\n";
}
