// Copyright (c) 2026 Mikhail Grushinskiy
// Exercise the production review path offline using the already reviewed
// regional fixture. No release token, provider traffic or clock dependency.
void weeklyTests(auto reject) {
    using namespace weekly;
    auto ledger=readJson(bbnpack::root()/"reviews.json");
    const auto& record=ledger.at(pin());
    const auto& packs=record.at("packs");
    Json initial={{"noaa",{{"sha256",std::string(64,'1')},{"active_sha256",std::string(64,'2')},
                            {"terms_sha256","fixed"},{"url","fixed"}}},{"refresh_week","2026-W53"}};
    auto next=initial;
    next["noaa"]["sha256"]=std::string(64,'3');
    next["noaa"]["active_sha256"]=std::string(64,'4');
    next["refresh_week"]="2027-W01";
    editions(initial,next,"2027-W01");
    reject([&]{editions(initial,next,"2027-W02");});
    for (auto key:{"terms_sha256","url","extra","sha256"}) {
        auto bad=next;
        bad["noaa"][key]="changed";
        reject([&]{editions(initial,bad,"2027-W01");});
    }
    auto extra=next;
    extra["new-provider"]=Json::object();
    reject([&]{editions(initial,extra,"2027-W01");});
    Json cat={{"format",7},{"schema",7},{"coveragePolicy",3},{"releases",Json::object()},
              {"profile","regional"},{"attribution","fixed"},{"hydrography",{{"source",{{"datum","LAT"}}}}},
              {"tiles",Json::array({Json{{"depth",{{"sources",Json::array({"source"})}}}}})}};
    const auto scope=profile(cat);
    cat["generation"]="new";
    check(profile(cat)==scope,"Ordinary OSEA refresh changed scope");
    auto changed=cat;
    changed["hydrography"]["source"]["datum"]="other";
    check(profile(changed)!=scope,"Accepted changed depth source");
    changed=cat;
    changed["tiles"][0]["depth"]["sources"].push_back("unreviewed");
    reject([&]{profile(changed);});
    auto rights=record.at("source_reviews");
    const auto baseline=readJson(bbnpack::root()/"ci/osea-profiles.json").at("europe");
    Json updated={{"sha256",std::string(64,'a')}};
    reject([&]{bindProfile(rights,"europe",updated,baseline,"different");});
    if (rights.at("osea-v7").at("catalogue_sha256").at("europe")==baseline.at("catalogue")) {
        bindProfile(rights,"europe",updated,baseline,field(baseline,"profile"));
        check(rights.at("emodnet-dtm-2024").at("catalogue_sha256")==updated.at("sha256"),
              "European supplement pin did not follow verified catalogue");
    }
    Json vector={{"type","vector"},{"collection","noaa"},{"generator",pin()},
                 {"sources",initial},{"input_sha256","same"},{"chart_inventory_sha256","charts"},
                 {"chart_count",2},{"revision","active"}};
    Index active{{"noaa-east",vector}}, changes=active;
    changes.at("noaa-east")["revision"]="redundant";
    std::map<std::string,std::string> retained{{"noaa-gulf","unchanged"}};
    retainDuplicateBuilds(active,{"noaa"},changes,retained);
    check(changes.empty() && retained.at("noaa-east")=="active","Lost the public revision of a duplicate build");
    for (auto key:{"input_sha256","chart_inventory_sha256","generator","sources","chart_count"}) {
        changes=active;
        changes.at("noaa-east")[key]="different";
        reject([&]{retainDuplicateBuilds(active,{"noaa"},changes,retained);});
    }
    check(expand(Json::array(),record).empty(),"Sunday must remain idle");
    reject([&]{expand(Json::array({"unknown"}),record);});
    if (packs.size()!=definitions().size()) return;
    auto connected=expand(Json::array({"osea-japan"}),record).get<std::set<std::string>>();
    check(connected.contains("noaa-north-3d") && connected.contains("noaa-east") &&
          connected.contains("osea-australia-other-3d") && !connected.contains("osea-europe-britain"),
          "Incomplete cross-collection selection");
    const auto id="noaa-east-3d";
    const auto staged=bbnpack::root()/"docs/results/staged"/id;
    auto item=readJson(staged/manifestName(definitions().at(id)));
    auto sources=item.at("sources");
    check(inputHash(item,sources)==field(item,"input_sha256"),"Baseline fingerprint mismatch");
    sources["refresh_week"]="2027-W01";
    sources["noaa"]["sha256"]=std::string(64,'e');
    item["sources"]=sources;
    item["input_sha256"]=inputHash(item,sources);
    item["revision"]="20270104070000-"+field(item,"input_sha256").substr(0,12);
    Workspace w;
    const auto path=w.path/manifestName(item);
    fs::copy_file(staged/"installed.json",w.path/"installed.json");
    fs::copy_file(staged/"verified.txt",w.path/"verified.txt");
    std::ofstream(path)<<item;
    review(item,path,ledger,"2027-W01");
    reject([&]{validate(item,ledger,path);}); // manual approval remains exact
    auto changedLedger=ledger;
    changedLedger[pin()]["packs"][id]["input_sha256"]=std::string(64,'0');
    reject([&]{review(item,path,changedLedger,"2027-W01");});
    changedLedger=ledger;
    changedLedger[pin()]["source_reviews"]["noaa-enc"]["decision"]="pending";
    reject([&]{review(item,path,changedLedger,"2027-W01");});
    auto corrupt=item;
    corrupt["input_sha256"]=std::string(64,'1');
    reject([&]{review(corrupt,path,ledger,"2027-W01");});
    fs::remove(w.path/"verified.txt");
    reject([&]{review(item,path,ledger,"2027-W01");});
}
