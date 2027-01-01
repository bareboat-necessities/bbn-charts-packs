// Copyright (c) 2026 Mikhail Grushinskiy
#include "common.hpp"
#include "package.hpp"
#include <charconv>
#include <fstream>
#include <iostream>
#include <map>

int benchmark(int, char**);
int generate(int, char**);
int publish(int, char**);

template<class T> T number(std::string_view text) {
    T value{};
    auto [end,error]=std::from_chars(text.data(),text.data()+text.size(),value);
    if(error!=std::errc{} || end!=text.data()+text.size()) throw std::invalid_argument("Invalid number");
    return value;
}

int main(int argc,char** argv) try {
    std::string_view action=argc>1?argv[1]:"";
    if(action=="measure-child") return bbnpack::measureChild(argc,argv);
    if(action=="audit" || action=="jobs" || action=="build" || action=="noaa-lists" || action=="noaa-verify") return generate(argc,argv);
    if(action=="publish") return publish(argc,argv);
    if(action=="benchmark") return benchmark(argc,argv);
    if(action=="package") {
        std::map<std::string,std::string> args;
        for(int i=2;i<argc;i+=2) {
            std::string_view name=argv[i];
            if(i+1==argc || (name!="--root" && name!="--metadata" && name!="--output" &&
                name!="--level" && name!="--volume-size") || !args.emplace(name,argv[i+1]).second)
                throw std::invalid_argument("Invalid or duplicate package option");
        }
        auto meta=nlohmann::json::parse(std::ifstream(args.at("--metadata")));
        auto result=bbnpack::package(args["--root"],std::move(meta),args.at("--output"),
            args.contains("--level")?number<int>(args.at("--level")):9,
            args.contains("--volume-size")?number<std::uint64_t>(args.at("--volume-size")):1800ULL<<20);
        std::cout<<result.dump()<<'\n';
        return 0;
    }
    std::cerr<<"bbn-pack jobs SELECTION\nbbn-pack audit REPORTS\n"
        "bbn-pack build --id ID --binary PATH [--incremental] [--report DIR] [--output DIR]\n"
        "bbn-pack noaa-lists DIR\nbbn-pack noaa-verify LISTS INDEX\n"
        "bbn-pack package --metadata FILE --output DIR [--root CACHE] [--level N] [--volume-size BYTES]\n"
        "bbn-pack benchmark CACHE [--level N]\n"
        "bbn-pack publish selftest|upload|promote|maintain\n";
    return action=="--help"?0:2;
} catch(const std::exception& error) {
    std::cerr<<"bbn-pack: "<<error.what()<<'\n';
    return 1;
}
