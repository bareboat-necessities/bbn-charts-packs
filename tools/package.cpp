// Copyright (c) 2026 Mikhail Grushinskiy
#include "package.hpp"
#include "common.hpp"
#include "digest.hpp"
#include <sqlite3.h>
#include <zstd.h>
#include <array>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fcntl.h>
#include <fstream>
#include <future>
#include <set>
#include <thread>

namespace bbnpack {
namespace fs=std::filesystem;
using nlohmann::json;

static std::string lower(std::string_view name) {
    std::string result(name);
    for(auto& c:result) if(c>='A' && c<='Z') c+='a'-'A';
    return result;
}

bool portable(std::string_view name) {
    // The installer owns its verification index on every platform.
    if(name.size()>1024 || lower(name.substr(0,name.find('/')))==".bbn-index") return false;
    for(;;) {
        auto end=name.find('/');
        auto part=name.substr(0,end);
        if(part.empty() || part.size()>200 || part.back()=='.' || part.back()==' ' ||
           part.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.@+ =,-")!=part.npos)
            return false;
        auto stem=lower(part.substr(0,part.find('.')));
        while(stem.ends_with(' ')) stem.pop_back();
        if(stem=="con" || stem=="prn" || stem=="nul" || stem=="aux" ||
           (stem.size()==4 && (stem.starts_with("com") || stem.starts_with("lpt")) &&
            stem.back()>='0' && stem.back()<='9')) return false;
        if(end==name.npos) return true;
        name.remove_prefix(end+1);
    }
}

static void checkpoint(const fs::path& file) {
    if(fs::hard_link_count(file)!=1) throw std::runtime_error("Cannot checkpoint shared database "+file.string());
    {
        char header[16];
        std::ifstream input(file,std::ios::binary);
        if(!input.read(header,sizeof(header)) || std::memcmp(header,"SQLite format 3",16))
            throw std::runtime_error("Invalid SQLite header "+file.string());
    }
    sqlite3* raw=nullptr;
    int rc=sqlite3_open_v2(file.c_str(),&raw,SQLITE_OPEN_READWRITE,nullptr);
    std::unique_ptr<sqlite3,decltype(&sqlite3_close)> db(raw,sqlite3_close);
    if(rc!=SQLITE_OK) throw std::runtime_error("Cannot open "+file.string());
    sqlite3_busy_timeout(raw,5000);
    auto expect=[&](const char* sql,std::string_view value) {
        sqlite3_stmt* stmt=nullptr;
        const auto status=sqlite3_prepare_v2(raw,sql,-1,&stmt,nullptr);
        std::unique_ptr<sqlite3_stmt,decltype(&sqlite3_finalize)> hold(stmt,sqlite3_finalize);
        if(status!=SQLITE_OK || sqlite3_step(stmt)!=SQLITE_ROW || !sqlite3_column_text(stmt,0) ||
           value!=reinterpret_cast<const char*>(sqlite3_column_text(stmt,0)) || sqlite3_step(stmt)!=SQLITE_DONE)
            throw std::runtime_error(file.string()+" failed "+sql);
    };
    expect("PRAGMA wal_checkpoint(TRUNCATE)","0");
    expect("PRAGMA journal_mode=DELETE","delete");
    if (file.filename()=="routing.sqlite" || file.filename()=="depths.sqlite") {
        expect("PRAGMA user_version","5");
        // Preparing the projection checks all required columns without another table scan.
        if (file.filename()=="routing.sqlite") {
            expect("SELECT count(*) FROM (SELECT s.fingerprint,g.hash,g.outline,g.mesh,g.triangles,g.checksum "
                   "FROM geometry g JOIN sources s ON s.id=g.source LIMIT 0)","0");
        } else {
            expect("SELECT count(*) FROM (SELECT c.name,c.fingerprint,c.source,c.member,c.band,c.datum,c.plane,"
                   "k.name,s.ordinal,d.name,b.w,b.e,b.s,b.n FROM shapes s JOIN cells c ON s.cell=c.id "
                   "JOIN kinds k ON k.id=s.kind JOIN datums d ON d.id=s.datum JOIN bounds b ON s.id=b.id LIMIT 0)","0");
        }
    }
    expect("PRAGMA integrity_check","ok");
}

static bool databaseName(const fs::path& file) {
    return file.extension()==".sqlite" || file.extension()==".sqlite3";
}

// The databases have no shared writers. Check each whole file on one
// connection and join every worker before opening the first volume.
static void validateDatabases(const fs::path& root,const std::vector<fs::path>& files) {
    std::vector<fs::path> databases;
    for(const auto& path:files)
        if(databaseName(path)) databases.push_back(root/path);
    std::atomic_size_t next{};
    auto worker=[&] {
        for(;;) {
            const auto i=next.fetch_add(1);
            if(i>=databases.size()) return;
            checkpoint(databases[i]);
        }
    };
    std::vector<std::future<void>> workers;
    for(std::size_t i=1;i<std::min<std::size_t>(4,databases.size());++i)
        workers.push_back(std::async(std::launch::async,worker));
    worker();
    for(auto& task:workers) task.get();
}

static std::vector<fs::path> snapshot(const fs::path& root) {
    std::set<std::string> seen;
    std::vector<fs::path> files;
    for(auto& entry:fs::recursive_directory_iterator(root)) {
        auto path=entry.path().lexically_relative(root);
        auto key=lower(path.native());
        if(entry.is_symlink() || !portable(path.native()) || !seen.insert(key).second)
            throw std::runtime_error("Unsafe or duplicate path "+path.string());
        if(entry.is_directory()) continue;
        if(!entry.is_regular_file())
            throw std::runtime_error("Unexpected file type "+path.string());
        bool skip=key.starts_with("fingerprints/");
        for(auto suffix:{"-wal","-shm","-journal",".lock",".log",".tmp",".part",".validator",".pipeline",".pid",".lease"})
            if(key.ends_with(suffix)) skip=true;
        if(!skip) files.push_back(path);
    }
    if(files.empty() || files.size()>2000000) throw std::runtime_error("Invalid file count");
    std::sort(files.begin(),files.end());
    return files;
}

static size_t checked(size_t result) {
    if(ZSTD_isError(result)) throw std::runtime_error(ZSTD_getErrorName(result));
    return result;
}

// One frame spans all volumes. Only compressed bytes cross volume boundaries.
class Encoder {
    std::unique_ptr<ZSTD_CCtx,decltype(&ZSTD_freeCCtx)> ctx{ZSTD_createCCtx(),ZSTD_freeCCtx};
    std::vector<char> buffer=std::vector<char>(ZSTD_CStreamOutSize());
    const fs::path output;
    const std::string id;
    const std::uint64_t limit;
    std::string name;
    struct Close { void operator()(FILE* stream) const { fclose(stream); } };
    std::unique_ptr<FILE,Close> file;
    Digest part;
    std::uint64_t used=0;

    void close() {
        if(!file) return;
        if(fclose(file.release())) throw std::runtime_error("Volume close failed");
        volumes.push_back({{"name",name},{"size",used},{"sha256",part.finish()}});
        used=0;
    }
    void write(const char* data,size_t bytes) {
        while(bytes) {
            if(!file) {
                if(volumes.size()>=999) throw std::runtime_error("Release asset limit exceeded");
                name=id+".bbnpak."+std::to_string(1001+volumes.size()).substr(1);
                file.reset(fopen((output/name).c_str(),"wbx"));
                if(!file) throw std::runtime_error("Cannot create "+name);
                part=Digest{};
            }
            const auto n=std::min<std::uint64_t>(bytes,limit-used);
            if(fwrite(data,1,n,file.get())!=n) throw std::runtime_error("Volume write failed");
            part.add(data,n);
            bytes-=n;
            data+=n;
            used+=n;
            compressed+=n;
            if(used==limit) close();
        }
    }
public:
    Digest content;
    json volumes=json::array();
    std::uint64_t compressed=0;
    Encoder(const fs::path& out,std::string pack,std::uint64_t size,int level):
        output(out),id(std::move(pack)),limit(size) {
        if(!ctx) throw std::bad_alloc();
        auto param=[&](ZSTD_cParameter key,int value){ checked(ZSTD_CCtx_setParameter(ctx.get(),key,value)); };
        param(ZSTD_c_compressionLevel,level);
        param(ZSTD_c_checksumFlag,1);
        param(ZSTD_c_windowLog,level>=19?23:22);
        param(ZSTD_c_nbWorkers,std::min(level>=15?2u:4u,std::thread::hardware_concurrency()));
        param(ZSTD_c_jobSize,4<<20);
    }
    void send(const void* data=nullptr,size_t size=0) {
        if(size) content.add(data,size);
        ZSTD_inBuffer in{data,size,0};
        size_t remaining;
        do {
            ZSTD_outBuffer out{buffer.data(),buffer.size(),0};
            remaining=checked(ZSTD_compressStream2(ctx.get(),&out,&in,data?ZSTD_e_continue:ZSTD_e_end));
            write(buffer.data(),out.pos);
        } while(in.pos<size || (!data && remaining));
        if(!data) close();
    }
};

json package(const fs::path& root,json meta,const fs::path& output,int level,std::uint64_t limit) {
    auto id=meta.at("id").get<std::string>();
    if(id.empty() || id.size()>100 || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=id.npos ||
       !limit || limit>(1800ULL<<20) || (level!=6 && level!=9 && level!=12 && level!=15 && level!=19))
        throw std::invalid_argument("Invalid ID, level or volume size");
    if(root.empty()!=(meta.at("type")=="virtual")) throw std::invalid_argument("Only virtual packs omit the root");
    fs::create_directories(output);
    Encoder encoder(output,id,limit,level);
    json components=json::object();
    std::uint64_t total=0,count=0;
    if(!root.empty()) {
        auto rel=fs::canonical(output).lexically_relative(fs::canonical(root));
        if(rel.empty() || *rel.begin()!=".." || fs::is_symlink(root))
            throw std::invalid_argument("Invalid cache or output location");
        if(meta.at("type")=="vector") {
            meta["routing_schema"]=5;
            meta["depth_reference_schema"]=5;
            for(auto name:{"routing.sqlite","depths.sqlite","chart-inventory.sqlite","features.sqlite","features.sqlite.part-0.sqlite",
                           "features.sqlite.part-1.sqlite","features.sqlite.part-2.sqlite","features.sqlite.part-3.sqlite"})
                if(!fs::is_regular_file(root/name)) throw std::runtime_error(std::string("Missing ")+name);
        }
        const auto files=snapshot(root);
        if (meta.at("type")!="vector")
            for (const auto& path : files)
                if (path.filename()=="depths.sqlite" || path.filename()=="routing.sqlite")
                    throw std::runtime_error("Chart indexes belong only in vector packs");
        validateDatabases(root,files);
        encoder.send("BBNPAK5",8);
        std::vector<char> block(256<<10);
        for(auto& path:files) {
            const auto& name=path.native();
            auto file=root/path;
            std::ifstream input(file,std::ios::binary);
            // Probe during the first sequential read. An extensionless database
            // still needs a checkpoint before its byte count can be committed.
            input.read(block.data(),block.size());
            if(!databaseName(path) && input.gcount()>=16 && !std::memcmp(block.data(),"SQLite format 3",16)) {
                input.close();
                checkpoint(file);
                input.open(file,std::ios::binary);
                input.read(block.data(),block.size());
            }
            const std::uint64_t size=fs::file_size(file);
            std::array<unsigned char,12> header{};
            for(unsigned i=0;i<4;i++) header[i]=name.size()>>(8*i);
            for(unsigned i=0;i<8;i++) header[i+4]=size>>(8*i);
            encoder.send(header.data(),header.size());
            encoder.send(name.data(),name.size());
            std::uint64_t actual=0;
            for(;;) {
                if(auto n=input.gcount()) { encoder.send(block.data(),n); actual+=n; }
                if(!input) break;
                input.read(block.data(),block.size());
            }
            if(!input.eof() || input.bad() || actual!=size) throw std::runtime_error("Cache changed "+name);
            auto key=name.substr(0,name.find('/'));
            components[key]=components.value(key,std::uint64_t{})+size;
            total+=size;
            ++count;
        }
        encoder.send();
    }
    auto now=std::time(nullptr);
    std::tm utc{};
    char timestamp[32];
    std::strftime(timestamp,sizeof(timestamp),"%FT%TZ",gmtime_r(&now,&utc));
    meta.update({{"format","bbn-pack"},{"version",packVersion},{"portable",true},{"byte_order","little"},
                 {"feature_shards",4},{"depth_shades",4},{"file_count",count},{"installed_size",total},
                 {"generated_utc",timestamp},{"compressed_size",encoder.compressed},{"volumes",encoder.volumes},
                 {"content_sha256",encoder.content.finish()},{"components",components}});
    auto tmp=output/(id+".manifest.tmp");
    std::ofstream writer(tmp);
    writer.exceptions(std::ios::failbit|std::ios::badbit);
    writer<<meta;
    writer.close();
    fs::rename(tmp,output/(id+".manifest.json"));
    return meta;
}

json packageForRelease(const fs::path& root, const json& meta, const fs::path& output,
                       std::uint64_t retryAt) {
    if (meta.at("type") != "vector") return package(root, meta, output);
    const auto& collection = meta.at("collection").get_ref<const std::string&>();
    if (collection.empty()) throw std::invalid_argument("Missing vector collection");
    if (collection != "europe") return package(root, meta, output);

    // Both attempts stay private until the last content comparison succeeds.
    // Keep them on the output filesystem so finalization never copies volumes.
    fs::create_directories(output);
    auto pattern = (output / ".compress-XXXXXX").string();
    if (!mkdtemp(pattern.data())) throw std::runtime_error("Cannot stage compression");
    struct Stage {
        fs::path path;
        ~Stage() {
            std::error_code ignored;
            fs::remove_all(path, ignored);
        }
    } stage{pattern};
    auto result = package(root, meta, stage.path);
    const auto manifest = meta.at("id").get<std::string>() + ".manifest.json";
    if (result.at("compressed_size").get<std::uint64_t>() >= retryAt) {
        const auto expected = result.at("content_sha256");
        fs::remove(stage.path / manifest);
        for (const auto& volume : result.at("volumes"))
            fs::remove(stage.path / volume.at("name").get<std::string>());
        result = package(root, meta, stage.path, 19);
        if (result.at("content_sha256") != expected)
            throw std::runtime_error("Prepared payload changed during compression retry");
    }

    // Linux production writer. Move the manifest last, never clobber a
    // sibling and roll back only names this invocation successfully moved.
    std::vector<fs::path> paths;
    for (const auto& volume : result.at("volumes"))
        paths.push_back(output / volume.at("name").get<std::string>());
    paths.push_back(output / manifest);
    std::size_t moved = 0;
    try {
        for (const auto& path : paths) {
            const auto from = stage.path / path.filename();
            if (renameat2(AT_FDCWD, from.c_str(), AT_FDCWD, path.c_str(), RENAME_NOREPLACE))
                throw std::system_error(errno, std::generic_category(), "Cannot publish compressed output");
            ++moved;
        }
    } catch (...) {
        std::error_code ignored;
        while (moved) fs::remove(paths[--moved], ignored);
        throw;
    }
    return result;
}
}
