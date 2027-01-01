// Copyright (c) 2026 Mikhail Grushinskiy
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
// Wall seconds of a pack running alone and its CPU seconds, averaged over the
// complete rebuilds of December 24. Straits, Finland and Norway North are
// estimates since their borders moved. Britain and Norway use the CPU time of
// December 27 with their current border. A European pack that exceeds 2 GB at
// first takes about 10 minutes longer for a second, slower compression.
// Unknown IDs remain schedulable.
struct Cost { int wall, cpu; };
Cost cost(const std::string& id) {
    static const std::map<std::string,Cost> measured{
        {"noaa-east",{310,810}},{"noaa-north",{245,600}},{"noaa-lakes-rivers",{200,490}},
        {"noaa-gulf",{150,385}},{"noaa-west",{110,280}},{"noaa-pacific",{65,170}},
        {"osea-europe-norway",{330,650}},{"osea-europe-norway-north",{330,450}},
        {"osea-europe-britain",{330,670}},{"osea-europe-straits",{330,420}},
        {"osea-europe-finland",{330,420}},{"osea-europe-southwest",{270,390}},
        {"osea-europe-north-sea",{310,385}},{"osea-europe-southeast",{235,345}},
        {"osea-japan",{225,270}},{"osea-australia-west",{185,215}},
        {"osea-australia-east",{150,150}},{"osea-australia-other",{48,50}},
        {"world-3d",{415,245}},{"world-shapes",{97,210}},
        {"brazil-raster",{30,60}},{"peru-raster",{13,15}},{"tides-currents",{2,5}}
    };
    auto it=measured.find(id);
    return it==measured.end() ? Cost{200,300} : it->second;
}

// A batch runs up to four packs at once, so CPU time decides how much fits.
// Starting another runner costs a queue slot and a minute of setup. Ask for
// one only when it takes over about five minutes of work, and never hold more
// than three of the organization's shared runners for charts.
constexpr int packsPerRunner=4, maximumRunners=3, runnerCpu=1200;

// Seconds for a region that starts from its copy in the private relief cache,
// from the complete runs of December 24 and 25. Australia-other and NOAA West
// had no copy yet, so theirs leave out most of the measured acquisition. Without
// any copies the regions take about twice as long, and the fullest group ends
// about 20 minutes after the longest region. This is a scheduling hint only. The
// catalogue controls membership.
int terrainSeconds(const std::string& id) {
    static const std::map<std::string,int> estimated{
        {"noaa-north-3d",3200},
        {"noaa-pacific-3d",800},
        {"noaa-lakes-rivers-3d",800},
        {"noaa-east-3d",360},
        {"noaa-west-3d",300},
        {"noaa-gulf-3d",140},
        {"osea-europe-southeast-3d",2450},
        {"osea-europe-norway-north-3d",1200},
        {"osea-europe-finland-3d",750},
        {"osea-europe-southwest-3d",550},
        {"osea-europe-straits-3d",320},
        {"osea-europe-britain-3d",200},
        {"osea-europe-north-sea-3d",190},
        {"osea-europe-norway-3d",180},
        {"osea-australia-other-3d",1200},
        {"osea-australia-west-3d",320},
        {"osea-australia-east-3d",180},
        {"osea-japan-3d",870}
    };
    auto it=estimated.find(id);
    return it==estimated.end() ? 1000 : it->second;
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

    // The longest region decides when the matrix ends. Give the others as many
    // runners as they need to finish well before it, since these times are
    // estimates. More runners would not end the matrix any sooner. Packs of a
    // batch run one after another. Each already uses all processors.
    std::stable_sort(terrain.begin(),terrain.end(),[](const auto& a,const auto& b){
        return terrainSeconds(a)>terrainSeconds(b);
    });
    struct Batch { Names packs; int seconds; };
    std::vector<Batch> batches;
    for (const auto& id:terrain) {
        const int limit=terrainSeconds(terrain.front())*3/4, seconds=terrainSeconds(id);
        auto slot=std::find_if(batches.begin(),batches.end(),[&](const auto& b){ return b.seconds+seconds<=limit; });
        if (slot==batches.end()) slot=batches.insert(batches.end(),{{},0});
        slot->packs.push_back(id);
        slot->seconds+=seconds;
    }
    for (std::size_t i=0; i<batches.size(); ++i)
        result.push_back({{"name","terrain-"+std::to_string(i+1)},{"packs",batches[i].packs},{"lanes",1}});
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
