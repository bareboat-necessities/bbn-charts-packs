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
// Wall seconds of a pack running alone and its CPU seconds, both from complete
// rebuilds on the December 23 tiles. The CPU times of both Norway packs are
// estimated. Britain, Straits and Finland exceed 2 GB at first and spend most
// of their time in a second, slower compression.
// Unknown IDs remain schedulable.
struct Cost { int wall, cpu; };
Cost cost(const std::string& id) {
    static const std::map<std::string,Cost> measured{
        {"noaa-east",{356,870}},{"noaa-north",{220,565}},{"noaa-lakes-rivers",{187,540}},
        {"noaa-gulf",{178,360}},{"noaa-west",{126,300}},{"noaa-pacific",{75,160}},
        {"osea-europe-norway",{310,400}},{"osea-europe-norway-north",{330,450}},
        {"osea-europe-britain",{917,1900}},
        {"osea-europe-straits",{890,2120}},{"osea-europe-finland",{881,1985}},
        {"osea-europe-southwest",{297,345}},{"osea-europe-north-sea",{288,400}},
        {"osea-europe-southeast",{243,370}},{"osea-japan",{214,290}},
        {"osea-australia-west",{193,260}},{"osea-australia-east",{135,150}},
        {"osea-australia-other",{46,55}},{"world-3d",{523,240}},{"world-shapes",{104,220}},
        {"brazil-raster",{32,60}},{"peru-raster",{13,15}},{"tides-currents",{2,5}}
    };
    auto it=measured.find(id);
    return it==measured.end() ? Cost{200,300} : it->second;
}

// A batch runs up to four packs at once, so CPU time decides how much fits.
// Starting another runner costs a queue slot and a minute of setup. Ask for
// one only when it takes over about five minutes of work, and never hold more
// than three of the organization's shared runners for charts.
constexpr int packsPerRunner=4, maximumRunners=3, runnerCpu=1200;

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
    for (const auto& id:ids) {
        if (id.empty() || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=id.npos ||
            !seen.insert(id).second) throw std::runtime_error("Invalid or duplicate pack ID");
        if (id.ends_with("-3d") && id!="world-3d") terrain.push_back(id);
        else charts.push_back(id);
    }
    // Longest pack first. One slow pack sets the finish time of its batch, so
    // it has to start immediately and share the runner with the least work.
    std::stable_sort(charts.begin(),charts.end(),[](const auto& a,const auto& b){
        return cost(a).wall>cost(b).wall;
    });
    int total=0;
    for (const auto& id:charts) total+=cost(id).cpu;
    const auto runners=std::min<std::size_t>({maximumRunners,charts.size(),
        static_cast<std::size_t>((total+runnerCpu-1)/runnerCpu)});
    std::vector<Names> groups(runners);
    std::vector<int> load(runners);
    for (const auto& id:charts) {
        const auto slot=std::min_element(load.begin(),load.end())-load.begin();
        groups[slot].push_back(id);
        load[slot]+=cost(id).cpu;
    }
    // Queue all chart batches before terrain. Otherwise slow relief downloads
    // can leave the final chart and raster reports waiting for hours.
    for (std::size_t i=0; i<groups.size(); ++i)
        result.push_back({{"name","charts-"+std::to_string(i+1)},{"packs",groups[i]},{"lanes",packsPerRunner}});
    // The offline fixtures run once per matrix. Keep them off the batch that
    // holds the slowest pack, which already decides when the workflow ends.
    if (runners) result[std::min_element(load.begin()+(runners>1),load.end())-load.begin()]["fixtures"]=true;

    std::stable_sort(terrain.begin(),terrain.end(),[](const auto& a,const auto& b){
        return terrainWeight(a)>terrainWeight(b);
    });
    // Reserve the whole job clock for the largest masks. Pair only
    // smaller regions, within a combined raw-input budget. Each one still
    // runs alone. Their disk and memory needs side by side are unmeasured.
    constexpr int budget=300000;
    std::size_t first=0,last=terrain.size(),batch=0;
    while (first<last) {
        Names pair{terrain[first++]};
        if (first<last && terrainWeight(pair.front())+terrainWeight(terrain[last-1])<=budget) {
            pair.push_back(terrain[--last]);
            if (terrainWeight(pair.back())<terrainWeight(pair.front())) std::swap(pair[0],pair[1]);
        }
        result.push_back({{"name","terrain-"+std::to_string(++batch)},{"packs",pair},{"lanes",1}});
    }
    if (!runners && !result.empty()) result[0]["fixtures"]=true;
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
