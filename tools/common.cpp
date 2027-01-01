// Copyright (c) 2026 Mikhail Grushinskiy
#include "common.hpp"
#include "digest.hpp"
#include <array>
#include <curl/curl.h>
#include <fstream>
#include <thread>
#include <spawn.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <chrono>
#include <fcntl.h>
#include <unistd.h>

namespace bbnpack {
namespace fs=std::filesystem;
const fs::path& root() {
    static const fs::path path=BBN_PACK_ROOT;
    return path;
}
std::string sha256(const fs::path& file) {
    Digest digest;
    std::ifstream in(file,std::ios::binary);
    std::array<char,262144> block;
    while(in) {
        in.read(block.data(),block.size());
        digest.add(block.data(),in.gcount());
    }
    if(!in.eof() || in.bad()) throw std::runtime_error("Cannot hash "+file.string());
    return digest.finish();
}

struct Sink {
    std::ofstream stream;
    std::uint64_t left;
    static size_t write(char* ptr,size_t n,size_t size,void* user) {
        auto& self=*static_cast<Sink*>(user);
        const auto bytes=n*size;
        if(bytes>self.left || !self.stream.write(ptr,bytes)) return 0;
        self.left-=bytes;
        return bytes;
    }
};
void fetch(const std::string& url,const fs::path& file,std::uint64_t limit,const std::string& encoding) {
    static const auto init=curl_global_init(CURL_GLOBAL_DEFAULT);
    if(init!=CURLE_OK) throw std::runtime_error("curl initialization failed");
    thread_local std::unique_ptr<CURL,decltype(&curl_easy_cleanup)> handle(curl_easy_init(),curl_easy_cleanup);
    auto c=handle.get();
    if(!c) throw std::runtime_error("curl handle failed");
    auto tmp=file;
    tmp+=".part";
    for(int attempt=0;attempt<4;++attempt) {
        Sink sink{std::ofstream(tmp,std::ios::binary),limit};
        if(!sink.stream) throw std::runtime_error("Cannot create "+tmp.string());
        curl_easy_reset(c);
        curl_easy_setopt(c,CURLOPT_URL,url.c_str());
        if(attempt) curl_easy_setopt(c,CURLOPT_FRESH_CONNECT,1L);
        curl_easy_setopt(c,CURLOPT_PROTOCOLS_STR,"https");
        curl_easy_setopt(c,CURLOPT_REDIR_PROTOCOLS_STR,"https");
        curl_easy_setopt(c,CURLOPT_FOLLOWLOCATION,1L);
        curl_easy_setopt(c,CURLOPT_MAXREDIRS,5L);
        curl_easy_setopt(c,CURLOPT_NOSIGNAL,1L);
        curl_easy_setopt(c,CURLOPT_CONNECTTIMEOUT,30L);
        curl_easy_setopt(c,CURLOPT_LOW_SPEED_TIME,90L);
        curl_easy_setopt(c,CURLOPT_LOW_SPEED_LIMIT,1024L);
        curl_easy_setopt(c,CURLOPT_FAILONERROR,1L);
        curl_easy_setopt(c,CURLOPT_USERAGENT,"BBN-Pack/1");
        if(!encoding.empty()) curl_easy_setopt(c,CURLOPT_ACCEPT_ENCODING,encoding.c_str());
        curl_easy_setopt(c,CURLOPT_WRITEFUNCTION,Sink::write);
        curl_easy_setopt(c,CURLOPT_WRITEDATA,&sink);
        auto status=curl_easy_perform(c);
        long code=0;
        curl_easy_getinfo(c,CURLINFO_RESPONSE_CODE,&code);
        sink.stream.close();
        if(status==CURLE_OK && code==200 && sink.stream) { fs::rename(tmp,file); return; }
        fs::remove(tmp);
        if(attempt==3 || status==CURLE_WRITE_ERROR || !retryHttp(url,code))
            throw std::runtime_error("Download failed "+url+" HTTP "+std::to_string(code)+" "+curl_easy_strerror(status));
        std::this_thread::sleep_for(std::chrono::seconds((code==404 ? 5 : 1)<<attempt));
    }
}

static void invoke(const std::vector<std::string>& args,const fs::path& log,bool merge,const fs::path& metrics={}) {
    if(args.empty()) throw std::invalid_argument("Empty command");
    std::vector<char*> argv;
    for(auto& s:args) argv.push_back(const_cast<char*>(s.c_str()));
    argv.push_back(nullptr);
    posix_spawn_file_actions_t actions;
    if(posix_spawn_file_actions_init(&actions)) throw std::runtime_error("spawn init failed");
    int rc=0;
    if(!log.empty()) {
        rc=posix_spawn_file_actions_addopen(&actions,1,log.c_str(),O_WRONLY|O_CREAT|O_TRUNC,0600);
        if(!rc && merge) rc=posix_spawn_file_actions_adddup2(&actions,1,2);
    }
    const auto start=std::chrono::steady_clock::now();
    pid_t pid;
    if(!rc) rc=posix_spawnp(&pid,argv[0],&actions,nullptr,argv.data(),environ);
    posix_spawn_file_actions_destroy(&actions);
    if(rc) throw std::system_error(rc,std::generic_category(),args.front());
    int status;
    // Measure this child alone, including when it fails. Other pack
    // workers can finish concurrently, so cumulative child usage is unsafe.
    rusage usage{};
    while(wait4(pid,&status,0,&usage)<0)
        if(errno!=EINTR) throw std::system_error(errno,std::generic_category(),"wait4");
    if(!metrics.empty()) {
        const std::chrono::duration<double> wall=std::chrono::steady_clock::now()-start;
        std::ofstream output(metrics);
        output << "wall=" << std::fixed << wall.count() << " rss_kib=" << usage.ru_maxrss
               << " reads=" << usage.ru_inblock << " writes=" << usage.ru_oublock << '\n';
        output.close();
        if(!output) throw std::runtime_error("Cannot write "+metrics.string());
    }
    if(!WIFEXITED(status) || WEXITSTATUS(status)!=0) {
        std::string tail;
        if(!log.empty() && merge) {
            std::ifstream input(log);
            if(fs::file_size(log)>4096) input.seekg(-4096,std::ios::end);
            tail.assign(std::istreambuf_iterator<char>(input),{});
        }
        throw std::runtime_error(args.front()+" failed "+tail);
    }
}
void run(const std::vector<std::string>& args,const fs::path& log) { invoke(args,log,true); }
void runTimed(const std::vector<std::string>& args,const fs::path& log,const fs::path& metrics) {
    if(args.empty() || metrics.empty()) throw std::invalid_argument("Missing timed command or metrics path");
    // Linux includes the parent's resident pages at spawn in the new process's
    // high-water mark. Launch from a clean image so the packer's working set
    // cannot inflate the installer's or verifier's peak memory measurement.
    std::vector<std::string> observer{"/proc/self/exe","measure-child",metrics.string()};
    observer.insert(observer.end(),args.begin(),args.end());
    invoke(observer,log,true);
}
int measureChild(int argc,char** argv) {
    if(argc<4 || !*argv[2]) throw std::invalid_argument("Expected metrics path and command");
    // stdout and stderr already point to the caller's phase log.
    invoke(std::vector<std::string>(argv+3,argv+argc),{},true,argv[2]);
    return 0;
}
std::string capture(const std::vector<std::string>& args) {
    auto tmp=(fs::temp_directory_path()/"bbn-capture-XXXXXX").string();
    int fd=mkstemp(tmp.data());
    if(fd<0) throw std::runtime_error("Cannot create capture");
    close(fd);
    try { invoke(args,tmp,false); } catch(...) { fs::remove(tmp); throw; }
    std::ifstream input(tmp);
    fs::remove(tmp);
    if(!input) throw std::runtime_error("Cannot read capture");
    return {std::istreambuf_iterator<char>(input),{}};
}
}
