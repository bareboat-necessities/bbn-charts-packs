// Copyright (c) 2026 Mikhail Grushinskiy
// Included in the publisher only. A weekly chart edition may change tile
// bytes, but cannot silently add an unreviewed supplement or change its datum.
namespace weekly {
std::string hash(const Json& data) {
    const auto bytes=data.dump();
    bbnpack::Digest h;
    h.add(bytes.data(),bytes.size());
    return h.finish();
}

std::string profile(const Json& cat) {
    const auto& hydro=cat.at("hydrography");
    check(hydro.is_object() && !hydro.empty(),"Missing OSEA depth provenance");
    for (const auto& tile:cat.at("tiles")) {
        if (!tile.contains("depth")) continue;
        const auto& sources=tile.at("depth").at("sources");
        check(sources.is_array() && !sources.empty(),"Missing depth contributors");
        for (const auto& source:sources)
            check(hydro.contains(source.get<std::string>()),"Unknown OSEA depth contributor");
    }
    Json policy=Json::object();
    for (const auto key:{"format","schema","coveragePolicy","releases","profile","attribution","hydrography"})
        policy[key]=cat.at(key);
    return hash(policy);
}

std::string profileFor(const std::string& group,const Json& source) {
    static std::map<std::string,std::string> cache;
    const auto sha=field(source,"sha256");
    const auto prefix=std::string(bbnpack::oseaBase)+"tiles-"+group+"-catalog-v7/";
    check(std::regex_match(sha,digestPattern) && source.at("url")==prefix+"charts.json.zst",
          "Unexpected OSEA source");
    const auto key=group+"/"+sha+"/"+field(source,"generation");
    if (cache.contains(key)) return cache.at(key);
    Workspace w;
    auto path=w.path/"charts.json.zst";
    bbnpack::fetch(prefix+sha+".charts.json.zst",path);
    check(bbnpack::sha256(path)==sha,"Incorrect immutable OSEA catalogue");
    const auto cat=bbnpack::oseaCatalogue(path);
    check(cat.at("generation")==source.at("generation") &&
          cat.at("releases").at("charts")==std::string(bbnpack::oseaBase)+"tiles-"+group+"-v7-",
          "Incorrect OSEA generation or collection");
    return cache[key]=profile(cat);
}

// Run when reviewing a new baseline. Only a human-reviewed catalogue may
// supply these pins. Scheduled jobs never rewrite them.
Json profiles(const Json& review) {
    Json result=Json::object();
    for (const auto group:{"europe","japan","australia"}) {
        const auto sha=review.at("source_reviews").at("osea-v7").at("catalogue_sha256").at(group);
        for (const auto& pack:review.at("packs")) {
            if (!pack.at("sources").contains(group)) continue;
            const auto& source=pack.at("sources").at(group);
            check(sha==source.at("sha256"),"Unreviewed reference catalogue");
            result[group]={{"catalogue",sha},{"profile",profileFor(group,source)}};
            break;
        }
        check(result.contains(group),"No approved baseline for "+std::string(group));
    }
    return result;
}
}
