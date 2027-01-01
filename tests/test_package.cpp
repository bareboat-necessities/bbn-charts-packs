// Copyright (c) 2026 Mikhail Grushinskiy
// Exercise the Linux writer independently and, with BBN_READER set, consume
// its unchanged multipart output using the native offline installer.
#include "common.hpp"
#include "package.hpp"
#include <sqlite3.h>
#include <zstd.h>

#include <cstdint>
#include <string>
#include <vector>
#include <iterator>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace {
namespace fs = std::filesystem;
using nlohmann::json;
using bbnpack::sha256;

void expect(bool valid, const std::string& reason) {
    if (!valid) throw std::runtime_error(reason);
}

template<class F>
void rejected(std::string_view reason, F&& work) {
    try {
        work();
    } catch (const std::exception&) {
        return;
    }
    throw std::runtime_error("Expected rejection of " + std::string(reason));
}

struct Workspace {
    fs::path path = fs::temp_directory_path() / ("bbn-package-" + std::to_string(std::random_device{}()));
    Workspace() { expect(fs::create_directory(path), "Temporary directory collision"); }
    ~Workspace() {
        std::error_code ignored;
        fs::remove_all(path, ignored);
    }
};

void write(const fs::path& path, std::string_view bytes) {
    std::ofstream stream(path, std::ios::binary);
    stream.exceptions(std::ios::badbit | std::ios::failbit);
    stream.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    stream.close();
}

using Connection = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;
Connection open(const fs::path& file, int mode) {
    sqlite3* raw{};
    int rc = sqlite3_open_v2(file.c_str(), &raw, mode, nullptr);
    Connection db(raw, sqlite3_close);
    expect(rc == SQLITE_OK, "Cannot open fixture database");
    return db;
}

void station(const fs::path& file) {
    auto db = open(file, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE);
    int rc = sqlite3_exec(db.get(), R"(
        PRAGMA journal_mode=WAL;
        CREATE VIRTUAL TABLE station USING rtree(id,w,e,s,n);
        INSERT INTO station VALUES(1,-75,-74,40,41);
    )", nullptr, nullptr, nullptr);
    expect(rc == SQLITE_OK, sqlite3_errmsg(db.get()));
}

void checkStation(const fs::path& file) {
    auto db = open(file, SQLITE_OPEN_READONLY);
    constexpr auto query = "SELECT id FROM station WHERE w<=-74.5 AND e>=-74.5 AND s<=40.5 AND n>=40.5 "
                           "AND (SELECT journal_mode FROM pragma_journal_mode)='delete'";
    sqlite3_stmt* raw{};
    auto rc = sqlite3_prepare_v2(db.get(), query, -1, &raw, nullptr);
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> stmt(raw, sqlite3_finalize);
    expect(rc == SQLITE_OK && sqlite3_step(raw) == SQLITE_ROW && sqlite3_column_int(raw, 0) == 1 &&
           sqlite3_step(raw) == SQLITE_DONE, "Lost station index or WAL checkpoint");
}

// Emulate an interrupted generator with committed pages still in the WAL.
// The source connection stays open and idle while we copy the database pair.
void walRecovery(const fs::path& base) {
    auto dir=base/"unclean";
    fs::create_directories(dir);
    const auto file=base/"live.sqlite";
    const auto copy=dir/"recovered.sqlite";
    auto source=open(file,SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE);
    expect(sqlite3_exec(source.get(),
        "PRAGMA journal_mode=WAL; PRAGMA wal_autocheckpoint=0;"
        "CREATE TABLE data(id INTEGER PRIMARY KEY); INSERT INTO data VALUES(42);",
        nullptr,nullptr,nullptr)==SQLITE_OK, "Cannot write WAL fixture");
    fs::copy_file(file,copy);
    fs::copy_file(file.string()+"-wal",copy.string()+"-wal");
    const auto result=bbnpack::package(dir,{{"id","wal-test"},{"type","sample"}},base/"wal-output");
    expect(result.at("file_count")==1 && !fs::exists(copy.string()+"-wal") &&
           !fs::exists(copy.string()+"-shm"), "Packaged SQLite sidecars");
    auto db=open(copy,SQLITE_OPEN_READONLY);
    sqlite3_stmt* raw=nullptr;
    const int rc=sqlite3_prepare_v2(db.get(),"SELECT id FROM data",-1,&raw,nullptr);
    std::unique_ptr<sqlite3_stmt,decltype(&sqlite3_finalize)> stmt(raw,sqlite3_finalize);
    expect(rc==SQLITE_OK && sqlite3_step(raw)==SQLITE_ROW && sqlite3_column_int(raw,0)==42,
           "Lost committed pages during WAL checkpoint");
}

void testCompressionRetry(const fs::path& base) {
    const auto cache = base / "vector";
    fs::create_directory(cache);
    for (auto name : {"chart-inventory.sqlite","features.sqlite","features.sqlite.part-0.sqlite",
                      "features.sqlite.part-1.sqlite","features.sqlite.part-2.sqlite","features.sqlite.part-3.sqlite"})
        station(cache / name);
    json meta{{"id","test-north"},{"type","vector"},{"collection","europe"}};
    rejected("missing vector indexes", [&] { bbnpack::package(cache, meta, base/"missing", 9); });
    const auto index = [&](const char* name, const char* sql) {
        auto db = open(cache/name,SQLITE_OPEN_READWRITE|SQLITE_OPEN_CREATE);
        expect(sqlite3_exec(db.get(),sql,nullptr,nullptr,nullptr)==SQLITE_OK,"Cannot create chart fixture");
    };
    index("depths.sqlite","PRAGMA user_version=5;CREATE TABLE shapes(id,cell,kind,ordinal,datum);"
          "CREATE TABLE cells(id,name,fingerprint,source,member,band,datum,plane);"
          "CREATE TABLE kinds(id,name);CREATE TABLE datums(id,name);"
          "CREATE VIRTUAL TABLE bounds USING rtree(id,w,e,s,n)");
    rejected("missing routing", [&] { bbnpack::package(cache,meta,base/"missing-routing",9); });
    station(cache / "routing.sqlite");
    rejected("unversioned routing", [&] { bbnpack::package(cache,meta,base/"old-routing",9); });
    index("routing.sqlite","PRAGMA user_version=5");
    rejected("unrelated routing schema", [&] { bbnpack::package(cache,meta,base/"invalid-routing",9); });
    fs::remove(cache / "routing.sqlite");
    index("routing.sqlite","PRAGMA user_version=5;CREATE TABLE sources(id,fingerprint);"
          "CREATE TABLE geometry(source,hash,outline,mesh,triangles,checksum)");
    const auto indexed = bbnpack::package(cache, meta, base/"indexed", 9);
    expect(indexed.at("components").at("routing.sqlite") == fs::file_size(cache/"routing.sqlite") &&
           indexed.at("routing_schema")==5 && indexed.at("depth_reference_schema")==5,
           "Required chart index metadata missing");
    index("routing.sqlite","INSERT INTO sources VALUES(1,'test')");
    const auto original = bbnpack::package(cache, meta, base/"standard", 9);
    expect(indexed.at("content_sha256") != original.at("content_sha256"), "Routing data outside content digest");
    const auto dense = bbnpack::package(cache, meta, base/"dense", 19);
    const auto size = original.at("compressed_size").get<std::uint64_t>();
    const auto out = base / "retry";
    fs::create_directory(out);
    auto malformed = meta;
    malformed.erase("collection");
    rejected("missing vector collection", [&] { bbnpack::packageForRelease(cache, malformed, out); });
    expect(fs::is_empty(out), "Malformed collection left output");
    write(out/"other.bbnpak.001", "keep");
    const auto collision = out/"test-north.manifest.json";
    write(collision, "existing manifest");
    const auto preserved = sha256(collision);
    rejected("manifest collision", [&] { bbnpack::packageForRelease(cache, meta, out, size); });
    expect(sha256(collision)==preserved && !fs::exists(out/"test-north.bbnpak.001") &&
           std::distance(fs::directory_iterator(out),fs::directory_iterator())==2,
           "Failed retry damaged existing output or left partial files");
    fs::remove(collision);
    auto retry = bbnpack::packageForRelease(cache, meta, out, size);
    expect(original.at("volumes") != dense.at("volumes"), "Indistinguishable compression fixture");
    expect(retry.at("volumes")==dense.at("volumes") &&
           retry.at("content_sha256")==original.at("content_sha256") &&
           json::parse(std::ifstream(out/"test-north.manifest.json"))==retry &&
           fs::file_size(out/"other.bbnpak.001")==4, "Invalid compression retry");
    expect(bbnpack::packageForRelease(cache, meta, base/"fits", size+1).at("volumes")==original.at("volumes"),
           "Recompressed a pack below the threshold");
    meta["collection"]="australia";
    expect(bbnpack::packageForRelease(cache, meta, base/"other", 1).at("volumes")==original.at("volumes"),
           "Applied European budget to another collection");
}

json metadata() {
    auto catalog = json::parse(std::ifstream(bbnpack::root() / "regions/catalog.json"));
    for (auto& entry : catalog.at("packs")) {
        if (entry.at("id") != "tides-currents") continue;
        entry.update({{"compatibility", "bbn-cache-5"}, {"revision", "test-1"},
                      {"generator", std::string(40, 'a')}, {"sources", json::array({"test"})},
                      {"attribution", "Synthetic"}});
        return entry;
    }
    throw std::runtime_error("Missing tides-currents definition");
}

void testWriter(const fs::path& base, const fs::path& cache, const fs::path& usb, const json& meta,
                const json& manifest) {
    expect(manifest.at("file_count") == 2, "Unwanted intermediate files");
    expect(manifest.at("volumes").size() > 30, "Fixture did not exercise multipart output");
    std::uint64_t total{};
    for (const auto& volume : manifest.at("volumes")) {
        const auto path = usb / volume.at("name").get<std::string>();
        const auto size = fs::file_size(path);
        expect(size && size <= 1024 && size == volume.at("size"), "Wrong volume size");
        expect(sha256(path) == volume.at("sha256").get<std::string>(), "Wrong volume hash");
        total += size;
    }
    expect(total == manifest.at("compressed_size"), "Incorrect compressed byte count");
    checkStation(cache / "hydro/hydro.sqlite");
    for (auto name : {".bbn-index", ".BBN-INDEX/sub", "../x", "C:/data", "/root", "a//b", "con.db", "a/PRN", "file.", "NUL",
                      "sub/../x", "a\\b", "COM1.txt", "x/Lpt9", "file ", ".", "a/", ""})
        expect(!bbnpack::portable(name), std::string("Accepted unsafe path ") + name);
    expect(bbnpack::portable("hydro/points"), "Valid payload path rejected");
    int serial{};
    auto output = [&] { return base / ("failed-" + std::to_string(++serial)); };
    for (auto id : {"", "../escape", "a/b", "C:drive", "/invalid", "id.foo", "name with space"}) {
        auto invalid = meta;
        invalid["id"] = id;
        rejected("unsafe ID", [&] { bbnpack::package(cache, invalid, output()); });
    }
    for (auto limit : {0ULL, (1800ULL << 20) + 1})
        rejected("invalid volume size", [&] { bbnpack::package(cache, meta, output(), 9, limit); });
    fs::create_symlink(cache / "hydro/points", cache / "alias");
    rejected("symlink", [&] { bbnpack::package(cache, meta, output()); });
    fs::remove(cache / "alias");
    fs::create_hard_link(cache / "hydro/points", cache / "link");
    auto aliases = bbnpack::package(cache, meta, output());
    expect(aliases.at("file_count")==3, "Regular source aliases must become independent records");
    fs::remove(cache / "link");
    fs::create_hard_link(cache / "hydro/hydro.sqlite", cache / "duplicate.sqlite");
    rejected("mutable shared database", [&] { bbnpack::package(cache, meta, output()); });
    fs::remove(cache / "duplicate.sqlite");
    write(cache / "hydro/POINTS", "ambiguous");
    rejected("case-insensitive duplicate", [&] { bbnpack::package(cache, meta, output()); });
    fs::remove(cache / "hydro/POINTS");
    write(cache / "broken.sqlite", "x");
    rejected("corrupt SQLite", [&] { bbnpack::package(cache, meta, output()); });
    fs::remove(cache / "broken.sqlite");
}

// Build records independently of the writer. Both hashes are
// correct, so these exercise the reader's own path and length checks.
void customFrame(const fs::path& usb, json manifest, const std::vector<std::string>& names) {
    std::string raw("BBNPAK5\0", 8);
    auto append = [&](std::uint64_t value, int bytes) {
        for (int i = 0; i < bytes; ++i) raw.push_back(static_cast<char>((value >> (i*8)) & 255));
    };
    auto record = [&](std::string_view name, std::string_view contents) {
        append(name.size(), 4);
        append(contents.size(), 8);
        raw += name;
        raw += contents;
    };
    std::ifstream db(usb.parent_path() / "cache/hydro/hydro.sqlite", std::ios::binary);
    const std::string stationData(std::istreambuf_iterator<char>{db}, {});
    expect(!stationData.empty(), "Missing station fixture");
    record("hydro/hydro.sqlite", stationData);
    const std::string payload(1024, 'x');
    for (const auto& name : names) record(name, payload);
    write(usb / "uncompressed", raw);
    std::string compressed(ZSTD_compressBound(raw.size()), '\0');
    auto size = ZSTD_compress(compressed.data(), compressed.size(), raw.data(), raw.size(), 3);
    expect(!ZSTD_isError(size), "Cannot build record fixture");
    compressed.resize(size);
    const std::string name = "tides-currents.bbnpak.001";
    write(usb / name, compressed);
    manifest["revision"] = "handmade";
    manifest["volumes"] = json::array({{{"name", name}, {"size", size}, {"sha256", sha256(usb / name)}}});
    manifest["content_sha256"] = sha256(usb / "uncompressed");
    manifest["file_count"] = 1 + names.size();
    manifest["installed_size"] = stationData.size() + payload.size() * names.size();
    manifest["compressed_size"] = size;
    write(usb / "tides-currents.manifest.json", manifest.dump());
}

void testReader(const char* reader, const fs::path& base, const fs::path& cache, const fs::path& usb,
                json meta, const json& first) {
    auto target = base / "installed";
    auto invoke = [&](std::vector<std::string> args) {
        args.insert(args.begin(), {reader, "--packs-dir", target.string(), "--offline"});
        return bbnpack::capture(args);
    };
    auto active = [&](const std::string& revision) {
        const auto state = json::parse(invoke({"--list-installed-packs", "--json"})).at("packs");
        expect(state.size() == 1 && state.at(0).at("id") == "tides-currents" &&
               state.at(0).at("installed_revision").get<std::string>() == revision, "Unexpected active revision");
    };
    const std::string file = "tides-currents.manifest.json";
    auto install = [&](const fs::path& path) { invoke({"--install-pack", path.string()}); };
    invoke({"--install-pack-dir", usb.string()});
    fs::rename(target, base / u8"移動 packs");
    target = base / u8"移動 packs";
    auto folder = target / "tides-currents";
    active("test-1");
    invoke({"--verify-packs"});
    checkStation(folder / "test-1/hydro/hydro.sqlite");
    expect(sha256(folder / "test-1/hydro/points") == sha256(cache / "hydro/points"), "Changed installed data");

    const auto bad = base / "invalid";
    fs::create_directory(bad);
    // Prove the independent encoder itself produces a valid, installable frame.
    customFrame(bad, first, {"hydro/valid"});
    install(bad / file);
    active("handmade");
    install(usb / file);
    invoke({"--prune-packs"});
    active("test-1");
    for (const auto& names : std::vector<std::vector<std::string>>{
            {".BBN-INDEX"}, {"../escaped"}, {"hydro/../../escaped"}, {"C:/data"}, {"hydro/CON"}, {"a//b"},
            {"hydro\\data"}, {"same", "same"}, {"broken.sqlite"}}) {
        customFrame(bad, first, names);
        rejected("malformed record " + names.front(), [&] { install(bad / file); });
        expect(!fs::exists(folder / "escaped"), "Wrote outside staging");
    }
    for (auto id : {"../escape", "/unknown", "unlisted-id"}) {
        auto invalid = first;
        invalid["id"] = id;
        write(bad / file, invalid.dump());
        rejected("unsafe manifest ID", [&] { install(bad / file); });
    }
    active("test-1");

    const auto next = base / "update";
    meta["revision"] = "test-2";
    write(cache / "hydro/points", std::string(32000, 'z'));
    const auto second = bbnpack::package(cache, meta, next, 9, 1024);
    // Replaying the active revision with changed bytes must never replace it.
    auto conflict = second;
    conflict["revision"] = "test-1";
    write(next / file, conflict.dump());
    rejected("changed bytes under an active revision", [&] { install(next / file); });
    active("test-1");
    const json invalidFields{{"feature_shards", 8}, {"version", 1}, {"byte_order", "big"},
                             {"portable", false}, {"architecture", "arm64"}, {"os", "linux"},
                             {"dependencies", json::array({"missing-id"})}, {"revision", "../unsafe"},
                             {"file_count", 2000001}, {"installed_size", 1},
                             {"content_sha256", std::string(64, '0')}};
    for (const auto& [key, value] : invalidFields.items()) {
        auto invalid = second;
        invalid[key] = value;
        write(next / file, invalid.dump());
        rejected("invalid manifest " + key, [&] { install(next / file); });
    }
    active("test-1");
    write(next / file, second.dump());
    const auto volume = next / second.at("volumes").back().at("name").get<std::string>();
    std::ifstream input(volume, std::ios::binary);
    std::string data(std::istreambuf_iterator<char>{input}, {});
    expect(!data.empty(), "Missing final volume");
    input.close();
    write(volume, data.substr(0, data.size()-1));
    rejected("truncated volume", [&] { install(next / file); });
    active("test-1");
    auto corrupt = data;
    corrupt.front() ^= 1;
    write(volume, corrupt);
    rejected("damaged volume", [&] { install(next / file); });
    active("test-1");
    expect(!fs::exists(folder / "test-2"), "Failed installation was published");
    write(volume, data);

    // Model abrupt termination after staging began and before activation.
    const auto interrupted = folder / ".stage-test-2";
    fs::create_directories(interrupted);
    write(interrupted / "incomplete", "never activate");
    active("test-1");
    install(next / file);
    active("test-2");
    expect(!fs::exists(interrupted) && !fs::exists(folder / "test-2/incomplete"), "Stale staging was activated");
    expect(fs::exists(folder / "test-1/hydro/points"), "Update removed previous revision");
    invoke({"--verify-pack", "tides-currents"});

    // Reactivate the previously verified revision, then restore the update.
    install(usb / file);
    active("test-1");
    invoke({"--verify-packs"});
    install(next / file);
    active("test-2");
    invoke({"--prune-packs"});
    expect(!fs::exists(folder / "test-1") && fs::exists(folder / "test-2"), "Pruned wrong revision");
    write(folder / "test-2/hydro/points", std::string(32000, 'x'));
    rejected("installed corruption", [&] { invoke({"--verify-packs"}); });
    invoke({"--remove-pack", "tides-currents"});
    expect(json::parse(invoke({"--list-installed-packs", "--json"})).at("packs").empty(), "Removal failed");
}
} // namespace

int main() try {
    Workspace workspace;
    walRecovery(workspace.path);
    testCompressionRetry(workspace.path);
    const auto cache = workspace.path / "cache";
    const auto usb = workspace.path / "usb";
    fs::create_directories(cache / "hydro");
    station(cache / "hydro/hydro.sqlite");
    std::mt19937 rng(12345);
    std::string data(32000, '\0');
    for (auto& byte : data) byte = static_cast<char>(rng() & 255);
    write(cache / "hydro/points", data);
    write(cache / "hydro/omit.lock", "");
    const auto meta = metadata();
    const auto first = bbnpack::package(cache, meta, usb, 9, 1024);
    testWriter(workspace.path, cache, usb, meta, first);
    std::cout << "Writer tests passed with " << first.at("volumes").size() << " volumes\n";
    if (auto reader = std::getenv("BBN_READER"); reader && *reader) {
        testReader(reader, workspace.path, cache, usb, meta, first);
        std::cout << "Native offline installation, recovery and rollback passed\n";
    } else std::cout << "Native installer skipped (BBN_READER unset)\n";
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
