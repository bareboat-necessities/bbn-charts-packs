// Copyright (c) 2026 Mikhail Grushinskiy
// The build fingerprint covers the recipe, notices, region and source snapshot.
// Verify both sides of an edition change. The old digest must still reproduce
// from this checkout before the new one is eligible for routine review.
namespace weekly {
std::string inputHash(const Json& item,const Json& sources) {
    static const Json recipe=[] {
        Json files=Json::object();
        const auto& root=bbnpack::root();
        for (const auto dir:{"tools","LICENSES"}) {
            for (const auto& file:fs::directory_iterator(root/dir)) {
                auto name=file.path().filename();
                if (name=="publish.cpp" || name=="benchmark.cpp" || name=="region_map.cpp" ||
                    name=="coverage_main.cpp") continue;
                auto ext=file.path().extension();
                if (file.is_regular_file() && (ext==".cpp" || ext==".hpp" || ext==".md"))
                    files[file.path().lexically_relative(root).generic_string()]=bbnpack::sha256(file.path());
            }
        }
        return files;
    }();
    auto spec=definitions().at(field(item,"id"));
    for (const auto key:{"generator","compatibility","feature_schema","inventory_schema","mesh_format",
                         "terrain_schema","portrayal_catalogue","safety_profile","attribution","disclosure","notice_sha256"})
        spec[key]=item.at(key);
    spec["sources"]=sources;
    return hash(Json::array({spec,recipe}));
}

void scheduledMain() {
    const auto env=[](const char* name) {
        const char* value=std::getenv(name);
        return std::string(value ? value : "");
    };
    check(env("GITHUB_EVENT_NAME")=="schedule" && env("GITHUB_REF")=="refs/heads/main" &&
          env("GITHUB_REPOSITORY")==repo,"Weekly publication requires scheduled main");
}

// Compare complete JSON objects after substituting only the fields allowed
// to roll. In particular, NOAA agreement digests and all URLs stay pinned.
void editions(const Json& before,const Json& after,const std::string& week) {
    auto expected=before;
    if (before.contains("refresh_week")) expected["refresh_week"]=week;
    for (const auto group:{"noaa","europe","australia","japan"}) {
        if (!before.contains(group)) continue;
        for (const auto key:{"sha256",std::string_view(group)=="noaa" ? "active_sha256" : "generation"}) {
            auto value=field(after.at(group),key);
            check(std::regex_match(value,digestPattern),"Invalid weekly source digest");
            expected.at(group).at(key)=value;
        }
    }
    check(expected==after,"Changed source scope, terms, resolution or edition requires review");
}

void bindProfile(Json& rights,const std::string& group,const Json& source,
                 const Json& baseline,const std::string& actual) {
    auto& reviewed=rights.at("osea-v7").at("catalogue_sha256").at(group);
    check(reviewed==baseline.at("catalogue") && actual==field(baseline,"profile"),
          "Changed OSEA attribution, profile or hydrography requires review");
    if (group=="europe") {
        for (auto& record:rights)
            if (record.contains("catalogue_sha256") && record.at("catalogue_sha256")==reviewed)
                record["catalogue_sha256"]=source.at("sha256");
    }
    reviewed=source.at("sha256");
}

// Build one transient review, never a wildcard or a write to reviews.json.
// Both the upload job and the catalogue job run this code independently.
void review(const Json& item,const fs::path& path,const Json& ledger,const std::string& week) {
    candidate(item);
    const auto id=field(item,"id");
    const auto& current=item.at("sources");
    auto record=ledger.at(pin());
    auto& approval=record.at("packs").at(id);
    const auto& prior=approval.at("sources");
    const auto& report=path.parent_path();
    check(path.filename()==manifestName(item),"Wrong weekly manifest name");
    check(field(item,"revision").substr(15)==field(item,"input_sha256").substr(0,12),
          "Weekly revision does not match its input");
    verifiedReport(report,item);
    if (item.at("type")=="vector") {
        bbnpack::generation::ChartRevisions{}.report(item,report);
        check(bbnpack::sha256(report/"prepared.json")==field(item,"chart_inventory_sha256"),
              "Changed chart inventory");
        const auto visual=readJson(report/"visual.json");
        check(visual.is_object() && !visual.empty(),"Missing chart comparisons");
        for (const auto& frame:visual) {
            const auto value=field(frame.at("local"),"sha256");
            check(frame.at("match")==true && std::regex_match(value,digestPattern) &&
                  frame.at("installed").at("sha256")==value,"Installed chart image differs");
        }
    }
    if (item.at("type")=="vector" || item.at("type")=="terrain") {
        editions(prior,current,week);
        check(inputHash(item,prior)==field(approval,"input_sha256") &&
              inputHash(item,current)==field(item,"input_sha256"),"Recipe or reviewed input changed for "+id);
        auto& rights=record.at("source_reviews");
        for (const auto group:{"europe","japan","australia"}) {
            if (!prior.contains(group) || prior.at(group)==current.at(group)) continue;
            const auto profiles=readJson(bbnpack::root()/"ci/osea-profiles.json");
            check(prior.at(group).at("sha256")==rights.at("osea-v7").at("catalogue_sha256").at(group),
                  "Missing original OSEA approval");
            bindProfile(rights,group,current.at(group),profiles.at(group),profileFor(group,current.at(group)));
        }
        approval["sources"]=current;
        approval["input_sha256"]=item.at("input_sha256");
        if (regionalTerrain(item)) {
            check(approval.contains("staged_manifest_sha256"),"No reviewed terrain baseline");
            approval["staged_manifest_sha256"]=bbnpack::sha256(path);
        }
    }
    validate(item,Json{{pin(),record}},path);
    std::cout<<"Verified weekly candidate "<<id<<" input="<<field(item,"input_sha256")
             <<" manifest="<<bbnpack::sha256(path)<<'\n';
}

std::string currentWeek() {
    const auto now=std::time(nullptr);
    std::tm utc{};
    char week[16];
    check(gmtime_r(&now,&utc) && std::strftime(week,sizeof(week),"%G-W%V",&utc),"Invalid UTC week");
    return week;
}

void stage(const fs::path& dir,const Json& ledger) {
    scheduledMain();
    const auto report=dir/"report";
    const auto dist=dir/"dist";
    std::vector<fs::path> paths;
    for (const auto& file:fs::directory_iterator(dist))
        if (file.path().filename().string().ends_with(".manifest.json")) paths.push_back(file.path());
    check(paths.size()==1,"Expected exactly one weekly manifest");
    const auto& path=paths.front();
    auto item=readJson(path);
    const auto copy=report/manifestName(item);
    check(bbnpack::sha256(copy)==bbnpack::sha256(path),"Weekly report differs from archive");
    review(item,copy,ledger,currentWeek());
    upload(item,path);
}

// A regional mask can intersect several chart collections. Follow those
// dependencies in both directions before the batch planner splits the work.
// Shoreline editions stay pinned. They cannot roll in this weekly path.
Json expand(const Json& selected,const Json& review) {
    auto ids=selected.get<std::set<std::string>>();
    const auto& packs=review.at("packs");
    std::set<std::string> groups;
    for (;;) {
        const auto size=ids.size();
        for (const auto& id:ids) {
            check(definitions().contains(id) && packs.contains(id),"Missing reviewed pack "+id);
            for (auto key:{"noaa","europe","australia","japan"})
                if (packs.at(id).at("sources").contains(key)) groups.insert(key);
        }
        for (const auto& [id,pack]:packs.items())
            for (const auto& group:groups)
                if (pack.at("sources").contains(group)) ids.insert(id);
        if (size==ids.size()) return ids;
    }
}

// If one incremental lookup failed, a runner may have rebuilt an already
// public vector while peers returned only a revision. Keep the existing
// publication in that case. A real change still needs the entire collection.
void retainDuplicateBuilds(const Index& active,const std::set<std::string>& mixed,
                           Index& changes,std::map<std::string,std::string>& unchanged) {
    for (auto it=changes.begin();it!=changes.end();) {
        const auto& [id,item]=*it;
        if (item.at("type")!="vector" || !mixed.contains(field(item,"collection"))) {
            ++it;
            continue;
        }
        const auto& published=active.at(id);
        for (const auto key:{"generator","sources","input_sha256","chart_count","chart_inventory_sha256"})
            check(published.at(key)==item.at(key),"Incomplete weekly collection for "+id);
        // promote() rechecks this exact revision and the retained public assets.
        unchanged.emplace(id,field(published,"revision"));
        std::cout<<"Keeping identical public inputs for "<<id<<'\n';
        it=changes.erase(it);
    }
}

void finish(const fs::path& reports,const Json& ledger,const Json& planned,bool publishChanges) {
    if (publishChanges) scheduledMain();
    check(planned.is_array() && !planned.empty(),"Missing weekly plan");
    Index changes;
    std::map<std::string,fs::path> paths;
    std::map<std::string,std::string> unchanged;
    std::set<std::string> groups;
    for (const auto& selected:planned) {
        const auto id=selected.get<std::string>();
        const auto& spec=definitions().at(id);
        const auto dir=reports/("report-"+id);
        auto path=dir/manifestName(spec);
        check(!fs::exists(dir/"held.txt") && !fs::exists(dir/"failure.txt"),"Unverified weekly report "+id);
        if (fs::exists(dir/"unchanged")) {
            std::ifstream in(dir/"unchanged");
            std::string revision,extra;
            check(!fs::exists(path) && (in>>revision) && !(in>>extra) &&
                  std::regex_match(revision,revisionPattern) && unchanged.emplace(id,revision).second,
                  "Invalid unchanged report "+id);
            continue;
        }
        auto item=readJson(path);
        check(field(item,"id")==id && changes.emplace(id,item).second,"Incorrect weekly report "+id);
        review(item,path,ledger,currentWeek());
        paths.emplace(id,path);
        if (spec.at("type")=="vector") groups.insert(field(spec,"collection"));
    }
    std::set<std::string> mixed;
    for (const auto& [id,revision]:unchanged) {
        const auto& spec=definitions().at(id);
        const auto group=field(spec,"collection");
        if (spec.at("type")=="vector" && groups.contains(group)) mixed.insert(group);
    }
    if (!mixed.empty()) {
        // A local rehearsal may supply a copy of the active catalogue. Only
        // GitHub's digest-checked release is accepted during promotion.
        Workspace work;
        auto active=publishChanges ? getCatalogue(findRelease(stable),work)
                                   : indexPacks(readJson(reports/"catalog.json"));
        retainDuplicateBuilds(active,mixed,changes,unchanged);
        for (const auto& group:mixed) groups.erase(group);
    }
    // All vectors sharing a changed catalogue have a new input digest. Require
    // the full installed union, including shared cells, before releasing any.
    if (!groups.empty()) {
        Json vectors=Json::object();
        for (const auto& [id,spec]:definitions())
            if (spec.at("type")=="vector" && groups.contains(field(spec,"collection")))
                vectors[id]=spec;
        std::cout<<bbnpack::generation::audit(vectors,reports).dump()<<'\n';
    }
    consistent(changes);
    if (publishChanges) promote(changes,paths,unchanged);
}
}
