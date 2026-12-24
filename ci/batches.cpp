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
// Sum of measured phase seconds from run 51000870383 where available.
// Other values use prior pilot estimates. Unknown IDs remain schedulable.
int weight(const std::string& id) {
    static const std::map<std::string,int> seconds{
        {"noaa-east",243},{"noaa-gulf",153},{"noaa-west",111},{"noaa-north",267},{"noaa-lakes-rivers",165},{"noaa-pacific",59},
        {"osea-europe-norway",80},{"osea-europe-norway-north",80},{"osea-europe-straits",131},{"osea-europe-finland",144},
        {"osea-europe-britain",124},{"osea-europe-north-sea",120},{"osea-europe-southwest",129},
        {"osea-europe-southeast",65},{"osea-japan",65},{"osea-australia-east",40},
        {"osea-australia-west",25},{"osea-australia-other",10},
        {"brazil-raster",33},{"peru-raster",7},{"world-3d",17},{"world-shapes",7}
    };
    auto it=seconds.find(id);
    return it==seconds.end() ? 60 : it->second;
}

// Unique provider tile requests from terrain-plan on the zoom-7 windows.
// This is a scheduling hint only. The catalogue controls membership.
int terrainWeight(const std::string& id) {
    static const std::map<std::string,int> requests{
        {"noaa-east-3d",185187},
        {"noaa-gulf-3d",73988},
        {"noaa-lakes-rivers-3d",164897},
        {"noaa-west-3d",140426},
        {"noaa-north-3d",1135163},
        {"noaa-pacific-3d",553079},
        // The former Norway mask needed 326,941, shared here by Mercator area.
        {"osea-europe-norway-3d",20235},
        {"osea-europe-norway-north-3d",306706},
        {"osea-europe-straits-3d",109219},
        {"osea-europe-finland-3d",325849},
        {"osea-europe-britain-3d",151004},
        {"osea-europe-north-sea-3d",49322},
        {"osea-europe-southwest-3d",206962},
        {"osea-europe-southeast-3d",474692},
        {"osea-australia-east-3d",87240},
        {"osea-australia-west-3d",118054},
        {"osea-australia-other-3d",637790},
        {"osea-japan-3d",297693}
    };
    auto it=requests.find(id);
    return it==requests.end() ? 150000 : it->second;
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
        if (id=="tides-currents") add("harmonics",{id});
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
    // Queue all chart batches before terrain. Otherwise four slow relief
    // downloads can leave the final chart and raster reports waiting for hours.
    for (std::size_t i=0; i<groups.size(); ++i)
        add("charts-"+std::to_string(i+1),groups[i]);

    std::stable_sort(terrain.begin(),terrain.end(),[](const auto& a,const auto& b){
        return terrainWeight(a)>terrainWeight(b);
    });
    // Reserve the whole job clock for the largest masks. Pair only
    // smaller regions, within a combined raw-input budget. Keep the
    // matrix capped at four concurrent workers in both workflows.
    constexpr int budget=300000;
    std::size_t first=0,last=terrain.size(),batch=0;
    while (first<last) {
        Names pair{terrain[first++]};
        if (first<last && terrainWeight(pair.front())+terrainWeight(terrain[last-1])<=budget) {
            pair.push_back(terrain[--last]);
            if (terrainWeight(pair.back())<terrainWeight(pair.front())) std::swap(pair[0],pair[1]);
        }
        add("terrain-"+std::to_string(++batch),pair);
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
