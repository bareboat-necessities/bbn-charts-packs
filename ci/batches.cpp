// CI scheduling only. The native generator owns selection and pack contents.
#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using Json = nlohmann::json;
using Names = std::vector<std::string>;

namespace {
// Rounded phase totals in seconds from Actions run 50972692471.
// European split weights are estimates until the first per-region timings arrive.
// Split NOAA regions divide their former combined weights by cell count. These are weights, not timeouts. Unknown regions get a neutral weight.
int weight(const std::string& id) {
    static const std::map<std::string,int> seconds{
        {"noaa-east",299},{"noaa-gulf",127},{"noaa-west",111},{"noaa-north",143},{"noaa-lakes-rivers",125},{"noaa-pacific",59},
        {"osea-europe-norway",116},{"osea-europe-straits",108},{"osea-europe-finland",100},
        {"osea-europe-britain",110},{"osea-europe-north-sea",130},{"osea-europe-southwest",132},
        {"osea-europe-southeast",101},{"osea-japan",56},{"osea-australia-east",40},
        {"osea-australia-west",25},{"osea-australia-other",10},
        {"brazil-raster",28},{"peru-raster",12},{"world-3d",17},{"world-shapes",7}
    };
    auto it=seconds.find(id);
    return it==seconds.end() ? 60 : it->second;
}

Json plan(const Names& ids) {
    Names charts,terrain;
    std::set<std::string> seen;
    Json result=Json::array();
    auto add=[&](std::string name, const Names& packs) {
        result.push_back({{"name",name},{"packs",packs}});
    };
    for (const auto& id:ids) {
        if (id.empty() || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=id.npos ||
            !seen.insert(id).second) throw std::runtime_error("Invalid or duplicate pack ID");
        if (id=="tides-currents") add("forecasts",{id});
        else if (id.ends_with("-3d") && id!="world-3d") terrain.push_back(id);
        else charts.push_back(id);
    }
    std::stable_sort(charts.begin(),charts.end(),[](const auto& a,const auto& b){
        return weight(a)>weight(b);
    });
    // Longest processing time first, bounded by the matrix concurrency cap.
    std::vector<Names> groups(std::min<std::size_t>(4,charts.size()));
    std::vector<int> load(groups.size());
    for (const auto& id:charts) {
        const auto slot=std::min_element(load.begin(),load.end())-load.begin();
        groups[slot].push_back(id);
        load[slot]+=weight(id);
    }
    // Pair large and small regions using parent preparation as a rough proxy.
    // Limit retries and exposure to the hosted runner's six-hour limit.
    std::stable_sort(terrain.begin(),terrain.end(),[](const auto& a,const auto& b){
        return weight(a.substr(0,a.size()-3))>weight(b.substr(0,b.size()-3));
    });
    const auto count=(terrain.size()+1)/2;
    for (std::size_t i=0; i<std::max(count,groups.size()); ++i) {
        if (i<count) {
            Names pair{terrain[i]};
            if (i+count<terrain.size()) pair.push_back(terrain[terrain.size()-1-i]);
            add("terrain-"+std::to_string(i+1),pair);
        }
        if (i<groups.size()) add("charts-"+std::to_string(i+1),groups[i]);
    }
    return result;
}
}

int main() try {
    const auto ids=Json::parse(std::cin).get<Names>();
    const auto batches=plan(ids);
    std::multiset<std::string> emitted;
    for (const auto& batch:batches)
        for (const auto& id:batch.at("packs")) emitted.insert(id.get<std::string>());
    if (emitted!=std::multiset<std::string>(ids.begin(),ids.end()))
        throw std::runtime_error("Batch plan changed the selection");
    std::cout<<batches.dump()<<'\n';
} catch (const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}
