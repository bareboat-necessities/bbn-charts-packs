// Copyright (c) 2026 Mikhail Grushinskiy
#include "common.hpp"
#include "audit.hpp"
#include "coverage_geometry.hpp"
#include "support.hpp"

#include <nlohmann/json.hpp>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <regex>
#include <iterator>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using Json = nlohmann::json;
using Args = std::vector<std::string>;
using Index = std::map<std::string, Json>;
namespace fs = std::filesystem;

const std::string repo = "bareboat-necessities/bbn-charts-packs";
const std::string releases = "repos/" + repo + "/releases";
const std::string marker =
    "BBN universal chart packs v3\n\n"
    "**This product is not to be used for navigation.** Free, unofficial evaluation data.\n\n"
    "[Source credits, licences and disclaimers](https://github.com/bareboat-necessities/bbn-charts-packs/blob/main/docs/release-notices.md). "
    "See the matching manifest for pack-specific data.\n\n"
    "Before accessing any NOAA ENC content, read and accept the [NOAA User Agreement]"
    "(https://charts.noaa.gov/ENCs/Agreement.shtml) ([reviewed text]"
    "(https://github.com/bareboat-necessities/bbn-charts-packs/blob/main/LICENSES/NOAA-ENC.txt)).";
const std::string stable(bbnpack::catalogueTag);
constexpr const char* platforms[]{"linux-amd64", "linux-arm64", "windows-amd64", "windows-arm64"};
const std::regex revisionPattern("[0-9]{14}-[a-f0-9]{12}");
const std::regex digestPattern("[a-f0-9]{64}");

void check(bool ok, const std::string& message) {
    if (!ok) throw std::runtime_error(message);
}

Json readJson(const fs::path& path) {
    check(!fs::is_symlink(path) && fs::is_regular_file(path) && fs::file_size(path) <= (8u << 20),
          "Invalid or oversized metadata " + path.string());
    return Json::parse(std::ifstream(path, std::ios::binary));
}

std::string field(const Json& value, const char* key) {
    return value.at(key).get<std::string>();
}

std::string pin() {
    std::ifstream input(bbnpack::root() / "generator.sha");
    std::string sha, extra;
    input >> sha;
    check(std::regex_match(sha, std::regex("[0-9a-f]{40}")) && !(input >> extra), "Invalid generator pin");
    return sha;
}

Index indexPacks(const Json& source) {
    Index result;
    check(source.at("packs").is_array(), "Invalid pack list");
    for (const auto& pack : source.at("packs"))
        check(result.emplace(field(pack, "id"), pack).second, "Duplicate pack ID");
    return result;
}

const Index& definitions() {
    static const Index index = indexPacks(readJson(bbnpack::root() / "regions/catalog.json"));
    check(!index.empty() && index.size() <= 1024, "Invalid catalogue size");
    return index;
}

std::string tag(const Json& item) {
    return field(item, "id") + "-v3-" + field(item, "revision");
}

std::string manifestName(const Json& item) { return field(item, "id") + ".manifest.json"; }

constexpr std::string_view emptyContent =
    "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";

// When the mesh format changes, keep the previous version here while the reader
// still opens it. A public pack may then keep it until it is rebuilt. candidate()
// requires the current version from the pinned compiler.
bool retainedMesh(std::string_view version) {
    return version == bbnpack::meshFormat;
}

// A public pack may keep the definition from before its region was split until
// the parts replace it. candidate() requires the current definition.
const Json& formerRegions() {
    static const Json splits = readJson(bbnpack::root() / "regions/former.json").at("splits");
    return splits;
}

bool matches(const Json& item, const Json& definition) {
    for (const auto& [key, value] : definition.items())
        if (!item.contains(key) || item.at(key) != value) return false;
    return true;
}

bool formerRegion(const Json& item) {
    for (const auto& split : formerRegions())
        if (matches(item, split.at("definition"))) return true;
    return false;
}

// Every part keeps a public ID, so publishing the smaller region alone would
// drop the area that moved to another pack from the catalogue.
void completeSplits(const Index& current, const Index& proposed) {
    for (const auto& split : formerRegions()) {
        const auto& definition = split.at("definition");
        const auto id = field(definition, "id");
        if (!current.contains(id) || !matches(current.at(id), definition) ||
            (proposed.contains(id) && matches(proposed.at(id), definition))) continue;
        for (const auto& part : split.at("into")) {
            const auto name = part.get<std::string>();
            check(proposed.contains(name) && !formerRegion(proposed.at(name)),
                  "Publish every part of the former " + id + " together, missing " + name);
        }
    }
}

void validateFormat(const Json& item) {
    const auto id = field(item, "id");
    const auto& expected = definitions().at(id);
    if (!formerRegion(item))
        for (const auto& [key, value] : expected.items())
            check(item.at(key) == value, "Catalogue mismatch for " + id + " field " + key);
    for (auto key : {"architecture", "os", "platform", "gpu"})
        check(!item.contains(key), "Non-universal pack");
    check(item.at("version") == bbnpack::packVersion && item.at("compatibility") == "bbn-cache-1" &&
          std::regex_match(field(item, "revision"), revisionPattern), "Invalid version, revision or compatibility");
    for (auto key : {"input_sha256", "content_sha256"})
        check(std::regex_match(field(item, key), digestPattern), "Invalid digest");
    if (item.at("type") == "vector") {
        check(item.at("feature_schema") == 11 && item.at("inventory_schema") == 5 &&
              retainedMesh(field(item, "mesh_format")) &&
              item.at("portrayal_catalogue") == "33cd0ac8bb883eb4484ab8c7e538f6701247e28ce02abd45326d50412bbbce6c" &&
              item.at("safety_profile") == Json{{"shallow_contour",5},{"safety_contour",30},
                                               {"safety_depth",30},{"deep_contour",30}},
              "Incompatible vector reader contract");
    }
    if (item.at("type") == "terrain")
        check(item.at("terrain_schema") == 3, "Incompatible terrain reader contract");
    const auto& volumes = item.at("volumes");
    const bool raster = item.at("type") == "virtual";
    check(volumes.is_array() && volumes.size() <= 999 && raster == volumes.empty(), "Invalid volume count");
    std::uint64_t total = 0;
    unsigned part = 0;
    for (const auto& volume : volumes) {
        std::ostringstream name;
        name << id << ".bbnpak." << std::setfill('0') << std::setw(3) << ++part;
        check(volume.at("name") == name.str() && volume.at("size").is_number_unsigned() &&
              volume.at("size") > 0 && volume.at("size") <= (1800ULL << 20) &&
              std::regex_match(field(volume, "sha256"), digestPattern), "Unexpected volume");
        total += volume.at("size").get<std::uint64_t>();
    }
    check(item.at("compressed_size") == total, "Incorrect compressed size");
    if (item.at("collection")=="europe" && item.at("type")=="vector")
        check(total < 2000000000ULL, "European chart pack exceeds aggregate download budget: "+id);
    if (raster) {
        check(item.at("installed_size") == 0 && item.at("file_count") == 0 && item.at("operation") == id &&
              item.at("redistribution") == false && item.at("components") == Json::object() &&
              field(item,"content_sha256") == emptyContent,
              "Virtual packs cannot contain raster data or custom operations");
    } else {
        check(item.at("installed_size").is_number_unsigned() && item.at("installed_size") > 0 &&
              item.at("installed_size") <= (1ULL << 40) && item.at("file_count").is_number_unsigned() &&
              item.at("file_count") > 0 && item.at("file_count") <= 2000000, "Invalid installed size or file count");
    }
}

void harmonicData(const Json& item) {
    check(item.at("harmonic_schema")==1 && item.at("sources").size()==1 &&
          item.at("sources").contains("xtide") && !item.contains("expires") &&
          !item.contains("forecast_days") && !item.contains("valid_from") &&
          item.at("station_counts")==Json{{"tides",3349},{"currents",4715},{"subordinate",3979}} &&
          item.at("notice_sha256").at("XTide.txt")=="25bc11c5e5415b75e169e0d7edfbf6353911a40b27ab3ec0898ca17361e5b6a2",
          "Expected the reviewed free harmonic database and notice");
}

void checkEncAgreement(const Json& item) {
    const auto& sources = item.at("sources");
    if (!field(item,"id").starts_with("noaa-") && !sources.contains("noaa")) return;
    const auto& enc = sources.at("noaa");
    check(field(enc,"terms_url")==bbnpack::encTerms &&
          field(enc,"terms_sha256")==bbnpack::reviewedEncTerms() &&
          field(enc,"original_terms_sha256")==bbnpack::encOriginalTermsSha256,
          "Missing or changed NOAA ENC agreement");
}

void checkTerrainCoverage(const Json& item) {
    const auto& zoom=item.at("maximum_zoom");
    const bool world=item.at("id")=="world-3d";
    check(zoom.is_number_integer() && (world ? zoom==9 : zoom>=12 && zoom<=17) &&
          item.at("sources").at("maximum_zoom")==zoom &&
          item.at("terrain_sources").is_array() && !item.at("terrain_sources").empty(),
          "Incomplete terrain candidate");
    const auto expected=bbnpack::terrainCoverage(bbnpack::terrainRuns(item.at("coverage"),zoom.get<int>()));
    for (const auto& [key,value]:expected.items())
        check(item.at(key)==value, "Terrain coverage mismatch for "+key);
}



// Apply these checks both before rotating the catalogue and on public readback.
// A retained compatible release can have a different generator from a new build.
void validateEntry(const Json& item) {
    validateFormat(item);
    check(!field(item,"attribution").empty() && field(item,"disclosure").find("Not for navigation")!=std::string::npos,
          "Missing attribution or navigation warning");
    if (item.at("type")!="virtual") checkEncAgreement(item);
    if (item.at("type")=="terrain") checkTerrainCoverage(item);
    if (item.at("type")=="shapes")
        check(item.at("basemap_levels")==Json::array({"low","medium","high","full"}), "Missing basemap levels");
    if (item.at("type") == "hydro")
        harmonicData(item);
}

void candidate(const Json& item) {
    validateEntry(item);
    check(field(item,"generator")==pin(), "Mismatched compiler");
    check(matches(item,definitions().at(field(item,"id"))), "Outdated region definition");
    if (item.at("type")=="vector")
        check(field(item,"mesh_format")==bbnpack::meshFormat, "Outdated prepared mesh format");
    if (item.at("type")!="virtual") {
        for (const auto& notice : fs::directory_iterator(bbnpack::root()/"LICENSES")) {
            if (!notice.is_regular_file()) continue;
            const auto name=notice.path().filename().string();
            check(field(item.at("notice_sha256"),name.c_str())==bbnpack::sha256(notice.path()),
                  "Outdated or missing source credit "+name);
        }
    }
}

// A rights decision only covers the documented use. The second gate binds
// that decision to a concrete source inventory and a reviewed generation.
void sourceTerms(const Json& item, const Json& review) {
    const auto id=field(item,"id");
    const auto& required=review.at("source_requirements").at(id);
    check(required.is_array() && !required.empty(), "No source inventory for "+id);
    for (const auto& key:required) {
        const auto name=key.get<std::string>();
        const auto& record=review.at("source_reviews").at(name);
        check(record.at("decision")=="approved" && field(record,"terms_url").starts_with("https://") &&
              !field(record,"scope").empty() && !field(record,"conditions").empty(),
              "Source review outstanding for "+id+" / "+name);
    }
    const auto& sources=item.at("sources");
    // Check actual inputs too. Terrain halos may cross provider boundaries.
    auto needs=[&](const char* key) {
        check(std::find(required.begin(),required.end(),key)!=required.end(),
              id+" missing source requirement "+key);
    };
    if (sources.contains("noaa")) {
        needs("noaa-enc");
        needs("noaa-public-download");
    }
    if (sources.contains("shapes")) {
        needs("osmshp");
        needs("osm-odbl");
        check(sources.at("shapes").at("sha256")==review.at("source_reviews").at("osmshp").at("catalogue_sha256"),
              "Unreviewed shoreline catalogue");
    }
    for (auto group:{"japan","australia","europe"}) {
        if (!sources.contains(group)) continue;
        needs("osea-v7");
        needs("osm-odbl");
        if (std::string_view(group)=="japan") {
            for (auto key:{"nied-gttm-2020","gebco-2026","gmrt-2026"}) needs(key);
        }
        if (std::string_view(group)=="australia") {
            for (auto key:{"ga-australia-2026","ga-perth-2026","gebco-2026","ausseabed-grids-2026",
                           "ga-darwin-2012","csiro-estuaries-2025","imas-eez-2026","nsw-oeh-2015",
                           "victoria-nearshore-2009","gmrt-2026"}) needs(key);
        }
        if (std::string_view(group)=="europe") {
            needs("pangaea-972152");
            needs("pangaea-972153");
            needs("gebco-2026");
            needs("gmrt-2026");
            for (auto key:{"no-kartverket-50m","fi-syke-2016","pangaea-938628",
                           "es-socib-2026","emodnet-dtm-2024","nl-rws-grids","bsh-terrain-2026",
                           "baw-trave-2023","trilawatt-2021","emodnet-hr-2026","shom-coastal-2026",
                           "infomar-2026","jncc-bassurelle-2013"}) {
                needs(key);
                check(sources.at(group).at("sha256")==review.at("source_reviews").at(key).at("catalogue_sha256"),
                      id+" has an unreviewed European depth catalogue for "+key);
            }
        }
        check(sources.at(group).at("sha256")==review.at("source_reviews").at("osea-v7").at("catalogue_sha256").at(group),
              "Unreviewed OSEA catalogue");
    }
    if (item.at("type")=="virtual")
        check(item.at("redistribution")==false && item.at("volumes").empty(),
              "Only provider instructions are approved");
    if (id=="world-3d")
        check(sources.at("world_grid")=="GEBCO_2026" &&
              item.at("terrain_sources")==Json::array({Json::array({"GEBCO","2026","Approximate mean sea level"})}),
              "Worldwide relief contains unreviewed inputs");
    if (id=="tides-currents") {
        needs("xtide");
        harmonicData(item);
        check(sources.at("xtide").at("sha256")==review.at("source_reviews").at("xtide").at("archive_sha256"),
              "Unreviewed TCD edition");
    }
}
// A draft stays private while the exact installed inventory is reviewed.
void sourceApproval(const Json& item, const Json& review) {
    sourceTerms(item,review);
    const auto id=field(item,"id");
    const auto& required=review.at("source_requirements").at(id);
    const auto& sources=item.at("sources");
    check(review.at("packs").contains(id), "No reviewed build for "+id);
    const auto& approval=review.at("packs").at(id);
    check(approval.at("sources")==sources && approval.at("source_ids")==required &&
          approval.at("input_sha256")==item.at("input_sha256"),"Changed sources require review");
    if (id=="world-shapes")
        check(approval.at("basemap_sources")==item.at("basemap_sources"),
              "Changed basemap editions or mesh fingerprints");
    if (item.at("type")=="terrain")
        check(approval.at("terrain_sources")==item.at("terrain_sources"),"Changed terrain inventory");
}

bool regionalTerrain(const Json& item) {
    return item.at("type")=="terrain" && item.at("id")!="world-3d";
}

void validate(const Json& item, const Json& reviews, const fs::path& manifest = {}) {
    candidate(item);
    const auto generator = field(item, "generator");
    check(reviews.contains(generator), "Missing generator approval");
    const auto& review = reviews.at(generator);
    const auto https = [](const Json& object, const char* key) {
        return std::regex_match(object.value(key, ""), std::regex("https://[^/[:space:]]+[^[:space:]]*"));
    };
    sourceApproval(item,review);
    for (auto key : {"reference_sha256","reference_manifest_list_sha256"})
        check(std::regex_match(review.value(key,""),digestPattern),std::string("Missing reference digest for ")+key);
    // The four native jobs consume the same artifact from a single generation job.
    static const std::regex nativeJob(
        R"(^https://github\.com/bareboat-necessities/bbn-chartplotter/actions/runs/([1-9][0-9]*)/job/([1-9][0-9]*)$)");
    std::set<std::string> jobs;
    std::string runId;
    for (auto platform : platforms) {
        const auto report=review.at("platform_reports").value(platform,"");
        std::smatch match;
        check(std::regex_match(report,match,nativeJob),std::string("Missing native report for ")+platform);
        if (runId.empty()) runId=match[1].str();
        check(match[1].str()==runId && jobs.insert(match[2].str()).second,
              "Reader evidence must identify four jobs from the same reference build");
    }
    auto id = field(item, "id");
    const auto& approval = review.at("packs").at(id);
    check(https(approval, "review_url"), "Missing redistribution and coverage review");
    // A rebuild can reuse the same source fingerprints while producing
    // different volumes. Bind all publication routes to the reviewed bytes,
    // including fresh builds and the final promotion from CI artifacts.
    if (regionalTerrain(item)) {
        check(manifest.filename()==manifestName(item) && !fs::is_symlink(manifest) &&
              fs::is_regular_file(manifest), "Missing regional manifest for "+id);
        check(approval.contains("staged_manifest_sha256") &&
              approval.at("staged_manifest_sha256")==bbnpack::sha256(manifest),
              "Reviewed staged manifest digest differs for "+id);
    } else {
        check(!approval.contains("staged_manifest_sha256"),"Only regional terrain may be staged");
    }
}

// Exit 3 is reserved for valid candidates awaiting an exact review.
// Malformed or incompatible payloads must fail the job, even in automatic mode.
bool awaitingReview(const Json& item,const Json& reviews,const fs::path& manifest = {}) {
    candidate(item);
    try {
        validate(item,reviews,manifest);
        return false;
    } catch (const std::runtime_error& e) {
        std::cerr << field(item,"id") << " held for review: " << e.what() << '\n';
        return true;
    }
}

void consistent(const Index& packs) {
    Index references;
    for (const auto& [id, item] : packs) {
        for (const auto& dep : item.at("dependencies"))
            check(packs.contains(dep.get<std::string>()), "Missing dependency for " + id);
        if (regionalTerrain(item) && item.contains("chart_inventory_sha256")) {
            const auto charts=field(item,"charts");
            if (packs.contains(charts))
                check(item.at("chart_inventory_sha256")==packs.at(charts).at("chart_inventory_sha256"),
                      "Relief built from other chart generations for "+id);
        }
        const auto group = field(item, "collection");
        const auto& inputs = item.at("sources");
        // Terrain can use adjoining charts from other collections, including
        // for virtual raster regions. Compare every shared source independently.
        for (const std::string key : {"japan", "australia", "noaa", "europe", "shapes"}) {
            const bool own = group == key && (item.at("type") == "terrain" || item.at("type") == "vector");
            const bool basemap = key == "shapes" && id != "world-3d" && (item.at("type") == "terrain" || item.at("type") == "shapes");
            if (!own && !basemap && !inputs.contains(key)) continue;
            const auto& source = inputs.at(key);
            check(source.is_object() && std::regex_match(field(source, "sha256"), digestPattern) &&
                  references.emplace(key, source).first->second == source,
                  "Inconsistent " + key + " snapshot in " + id + ", rebuild the cohort");
        }
    }
}

Json api(const std::string& suffix, Args options = {}) {
    Args command{"gh", "api", releases + suffix};
    command.insert(command.end(), options.begin(), options.end());
    auto output = bbnpack::capture(command);
    if (output.find_first_not_of(" \r\n\t") == std::string::npos) {
        check(options == Args{"-X", "DELETE"}, "Missing GitHub API response");
        return nullptr;
    }
    return Json::parse(output);
}

std::string resource(const Json& object) {
    auto id = object.at("id").get<std::uint64_t>();
    check(object.at("id").is_number_unsigned() && id > 0, "Invalid GitHub resource ID");
    return "/" + std::to_string(id);
}

std::string releaseBody(const std::string& tag) {
    if (tag.starts_with("tides-currents-v3-"))
        return "Harmonic station data for on-demand tide and current calculations.\n\n"+marker;
    return marker;
}

bool managedBody(const Json& info, const std::string& expected) {
    if (info.value("tag_name", "")!=expected || !info.contains("body") || !info.at("body").is_string())
        return false;
    return field(info,"body")==releaseBody(expected);
}

void managed(const Json& info, const std::string& expected) {
    check(managedBody(info,expected),"Refusing to modify an unmanaged release " + expected);
}

struct PackTag { std::string id, revision; };

// Split the tag of a defined pack. Any other tag gives an empty ID.
PackTag packTag(const std::string& name) {
    static const std::regex pattern("([a-z0-9-]+)-v3-([0-9]{14}-[a-f0-9]{12})");
    std::smatch parsed;
    if (!std::regex_match(name,parsed,pattern) || !definitions().contains(parsed[1].str())) return {};
    return {parsed[1].str(),parsed[2].str()};
}

// Every release including drafts, which need a token with write access.
std::vector<Json> listReleases() {
    std::vector<Json> all;
    for (unsigned page=1;;++page) {
        check(page<=100,"Too many pages of release metadata");
        auto rows=api("?per_page=100&page="+std::to_string(page));
        check(rows.is_array() && rows.size()<=100,"Invalid release metadata");
        all.insert(all.end(),rows.begin(),rows.end());
        if (rows.size()<100) return all;
    }
}

// A failed 'gh api' may mean denied access, rate limiting or an outage.
// Only a successful query with a visible repository and explicit null release
// may start a new draft. Never turn command failure into permission to create.
Json findRelease(const std::string& name) {
    const auto response = Json::parse(bbnpack::capture({"gh", "api", "graphql", "-f",
        R"(query=query($tag:String!){repository(owner:"bareboat-necessities",name:"bbn-charts-packs"){nameWithOwner release(tagName:$tag){databaseId tagName}}})",
        "-f", "tag=" + name}));
    check(!response.contains("errors"), "GitHub release query failed");
    const auto& repository = response.at("data").at("repository");
    check(repository.at("nameWithOwner") == repo, "Repository unavailable");
    const auto& result = repository.at("release");
    if (result.is_null()) return nullptr;
    check(result.at("tagName") == name, "Unexpected release tag");
    auto info = api(resource({{"id", result.at("databaseId")}}));
    managed(info, name);
    return info;
}

Json draft(const std::string& name) {
    auto info = api("", {"-f", "tag_name=" + name, "-f", "body=" + releaseBody(name),
                         "-F", "draft=true", "-f", "make_latest=false"});
    managed(info, name);
    check(info.at("draft") == true, "New release is not a draft");
    return info;
}

void publishDraft(const Json& info) {
    auto result = api(resource(info), {"-X", "PATCH", "-F", "draft=false", "-f", "make_latest=false"});
    managed(result, field(info, "tag_name"));
    check(result.at("draft") == false, "Release remained a draft");
}

Index assets(const Json& info) {
    Index result;
    for (unsigned i = 1; i <= 10; ++i) {
        const auto page = api(resource(info) + "/assets?per_page=100&page=" + std::to_string(i));
        check(page.is_array() && page.size() <= 100, "Invalid release asset response");
        for (const auto& a : page)
            check(result.emplace(field(a, "name"), a).second, "Duplicate release asset");
        if (page.size() < 100) break;
    }
    return result;
}

struct Digest { std::uintmax_t size; std::string hash; };
using Files = std::map<std::string, Digest>;

Digest digest(const fs::path& path) {
    check(!fs::is_symlink(path) && fs::is_regular_file(path), "Invalid file " + path.string());
    return {fs::file_size(path), bbnpack::sha256(path)};
}

void verifyAssets(const Index& actual, const Files& expected) {
    for (const auto& [name, d] : expected) {
        check(actual.contains(name), "Missing release asset " + name);
        const auto& a = actual.at(name);
        check(a.at("state") == "uploaded" && a.at("size") == d.size &&
              a.at("digest") == "sha256:" + d.hash, "Release asset integrity failure " + name);
    }
}

Files expectedFiles(const Json& item, const fs::path& manifest) {
    check(manifest.filename() == manifestName(item), "Unexpected manifest filename");
    Files files{{manifestName(item), digest(manifest)}};
    for (const auto& v : item.at("volumes"))
        files.emplace(field(v, "name"), Digest{v.at("size").get<std::uint64_t>(), field(v, "sha256")});
    return files;
}

void publicRelease(const Json& info,const std::string& name) {
    managed(info,name);
    check(info.at("draft")==false && info.at("prerelease")==false &&
          info.at("published_at").is_string() && !field(info,"published_at").empty(),
          "Release is not public: "+name);
}

void checkRelease(const Json& item, const fs::path& manifest) {
    auto info = api("/tags/" + tag(item));
    publicRelease(info,tag(item));
    auto actual = assets(info);
    auto expected = expectedFiles(item, manifest);
    check(actual.size() == expected.size(), "Unexpected pack release assets");
    verifyAssets(actual, expected);
}

void upload(const Json& item, const fs::path& manifest, bool draftOnly=false) {
    auto files = expectedFiles(item, manifest);
    for (const auto& [name, d] : files) {
        if (name == manifestName(item)) continue;
        auto local = digest(manifest.parent_path() / name);
        check(local.size == d.size && local.hash == d.hash, "Local volume integrity failure " + name);
    }
    auto name = tag(item);
    auto info = findRelease(name);
    if (info.is_null()) info = draft(name);
    if (info.at("draft") == true) {
        auto existing = assets(info);
        for (const auto& [file, d] : files) {
            if (existing.contains(file)) verifyAssets(existing, {{file,d}});
            else bbnpack::run({"gh", "release", "upload", name,
                               fs::absolute(manifest.parent_path() / file).string(), "--repo", repo});
        }
        auto uploaded = assets(info);
        check(uploaded.size() == files.size(), "Unexpected draft assets");
        verifyAssets(uploaded, files);
        // The promotion job checks every staged asset and the combined
        // catalogue before making any new release public.
        return;
    }
    check(!draftOnly,"Unreviewed candidate must not target a public release");
    checkRelease(item, manifest);
}

struct Workspace {
    fs::path path = fs::temp_directory_path() / ("bbn-release-" + std::to_string(std::random_device{}()));
    Workspace() { check(fs::create_directory(path), "Cannot create temporary directory"); }
    ~Workspace() { std::error_code ec; fs::remove_all(path, ec); }
};

void download(const std::string& name, const fs::path& path) {
    bbnpack::run({"gh", "release", "download", name, "--repo", repo,
                  "-p", path.filename().string(), "--dir", path.parent_path().string()});
}

Index getCatalogue(const Json& info, const Workspace& work, std::string filename = "catalog.json") {
    if (info.is_null()) return {};
    managed(info, stable);
    auto path = work.path / filename;
    download(stable, path);
    verifyAssets(assets(info), {{filename, digest(path)}});
    auto data = readJson(path);
    check(data.at("version") == bbnpack::packVersion, "Unknown catalogue schema");
    auto index = indexPacks(data);
    check(!index.empty(), "Empty catalogue");
    for (const auto& [id, item] : index) validateFormat(item);
    consistent(index);
    return index;
}

// Read the same unauthenticated URLs as a new installation. The API digest
// provides a separate check on the bytes GitHub accepted for each release.
void verifySnapshot(const Index& actual, const Index* promoted) {
    check(!actual.empty(),"Empty public catalogue");
    if (promoted) check(actual==*promoted,"Public catalogue differs from promoted snapshot");
}

void verifyPublicPack(const Json& item, const Workspace& work, bool downloadVolumes, bool report) {
    const auto id=field(item,"id");
    const auto base="https://github.com/"+repo+"/releases/download/";
    const auto release=tag(item);
    const auto metadata=api("/tags/"+release);
    publicRelease(metadata,release);
    const auto files=assets(metadata);
    const auto url=base+release+"/";
    const auto manifest=work.path/manifestName(item);
    bbnpack::fetch(url+manifestName(item),manifest,8u<<20);
    check(readJson(manifest)==item,"Public manifest differs from catalogue for "+id);
    const auto required=expectedFiles(item,manifest);
    check(required.size()==files.size(),"Unexpected public release assets for "+id);
    verifyAssets(files,required);
    if (item.at("type")=="virtual")
        check(item.at("redistribution")==false && files.size()==1,"Unexpected raster payload");
    for (const auto& [name,d]:required) {
        check(files.at(name).at("browser_download_url")==url+name,"Unexpected URL for "+name);
        if (downloadVolumes && name!=manifestName(item)) {
            const auto part=work.path/name;
            bbnpack::fetch(url+name,part,d.size);
            const auto bytes=digest(part);
            check(bytes.size==d.size && bytes.hash==d.hash,"Public volume mismatch "+name);
            fs::remove(part);
        }
    }
    if (report) std::cout<<Json{{"id",id},{"tag",release},{"download_bytes",item.at("compressed_size")},
        {"installed_bytes",item.at("installed_size")},{"assets",files.size()},
        {"manifest_sha256",required.at(manifestName(item)).hash},
        {"volume_check",downloadVolumes?"download":"github-digest"}}.dump()<<'\n';
}

void verifyPublic(bool downloadVolumes, const Index* promoted=nullptr) {
    Workspace work;
    const auto base="https://github.com/"+repo+"/releases/download/";
    const auto path=work.path/"catalog.json";
    const auto info=api("/tags/"+stable);
    publicRelease(info,stable);
    bbnpack::fetch(base+stable+"/catalog.json",path,8u<<20);
    const Files expectedCatalogue{{"catalog.json",digest(path)}};
    const auto catalogueFiles=assets(info);
    verifyAssets(catalogueFiles,expectedCatalogue);
    check(catalogueFiles.at("catalog.json").at("browser_download_url")==base+stable+"/catalog.json",
          "Unexpected public catalogue URL");
    const auto data=readJson(path);
    check(data.at("version")==bbnpack::packVersion,"Unknown catalogue schema");
    const auto index=indexPacks(data);
    verifySnapshot(index,promoted);
    consistent(index);
    for (const auto& [id,item]:index) {
        validateEntry(item);
        verifyPublicPack(item,work,downloadVolumes,true);
    }
    verifyAssets(assets(info),expectedCatalogue);
    for (const auto& [id,definition]:definitions())
        if (!index.contains(id)) std::cerr<<"Missing public pack "<<id<<'\n';
    std::cerr<<"Verified "<<index.size()<<" of "<<definitions().size()<<" public packs\n";
    // An incremental promotion must match every intended entry, even when
    // only part of the catalogue is ready. Standalone audits require all IDs.
    if (!promoted) check(index.size()==definitions().size(),"Incomplete public catalogue");
}

void renameAsset(const Json& asset, const std::string& name) {
    auto response = api("/assets" + resource(asset), {"-X", "PATCH", "-f", "name=" + name});
    check(response.at("name") == name && response.at("id") == asset.at("id"), "Failed to rename asset");
}

using bbnpack::generation::ChartRevisions;

void promote(const Index& changes, const std::map<std::string, fs::path>& files) {
    Workspace work;
    auto info = findRelease(stable);
    Index current;
    if (!info.is_null() && (info.at("draft") == false || assets(info).contains("catalog.json")))
        current = getCatalogue(info, work);
    auto proposed = current;
    ChartRevisions revisions;
    for (const auto& [id, item] : changes) {
        revisions.report(item,files.at(id).parent_path());
        if (current.contains(id) && current.at(id) != item)
            check(field(item,"revision") > field(current.at(id),"revision"), "Refusing catalogue regression " + id);
        proposed[id] = item;
    }
    completeSplits(current, proposed);
    std::vector<Json> drafts;
    for (const auto& [id,item]:changes) {
        auto staged=findRelease(tag(item));
        check(!staged.is_null(), "Missing staged release for "+id);
        auto expected=expectedFiles(item,files.at(id));
        auto actual=assets(staged);
        check(actual.size()==expected.size(),"Unexpected staged assets for "+id);
        verifyAssets(actual,expected);
        if (staged.at("draft")==true) drafts.push_back(std::move(staged));
        else publicRelease(staged,tag(item));
    }
    if (proposed == current) {
        check(drafts.empty(),"Current catalogue references a draft");
        if (!info.is_null() && info.at("draft") == true) publishDraft(info);
        verifyPublic(false,&proposed);
        return;
    }
    consistent(proposed);
    // A previous manifest may now reference expired forecasts, a withdrawn
    // release or damaged assets. Detect this before publishing any draft.
    for (const auto& [id,item]:proposed) {
        validateEntry(item);
        if (!changes.contains(id)) verifyPublicPack(item,work,false,false);
    }
    Json entries = Json::array();
    for (const auto& [id, item] : proposed) entries.push_back(item);
    auto candidate = work.path / "pending.json";
    {
        std::ofstream stream;
        stream.exceptions(std::ios::badbit | std::ios::failbit);
        stream.open(candidate, std::ios::binary);
        stream << Json{{"version", bbnpack::packVersion}, {"packs", entries}};
        stream.close();
    }
    auto expected = digest(candidate);
    check(expected.size <= (8u << 20), "Catalogue exceeds reader limit");
    for (const auto& staged:drafts) publishDraft(staged);
    for (const auto& [id,item]:changes) checkRelease(item,files.at(id));
    if (info.is_null()) info = draft(stable);
    bbnpack::run({"gh", "release", "upload", stable, candidate.string(), "--repo", repo, "--clobber"});
    auto actual = assets(info);
    verifyAssets(actual, {{"pending.json", expected}});
    if (!current.empty()) {
        // Detect a concurrent change before rotating the rollback copy.
        verifyAssets(actual, {{"catalog.json", digest(work.path / "catalog.json")}});
        if (actual.contains("previous.json"))
            api("/assets" + resource(actual.at("previous.json")), {"-X", "DELETE"});
        renameAsset(actual.at("catalog.json"), "previous.json");
    }
    try {
        renameAsset(actual.at("pending.json"), "catalog.json");
    } catch (...) {
        if (!current.empty() && !assets(info).contains("catalog.json"))
            renameAsset(actual.at("catalog.json"), "catalog.json");
        throw;
    }
    verifyAssets(assets(info), {{"catalog.json", expected}});
    if (info.at("draft") == true) publishDraft(info);
    verifyPublic(false,&proposed);
}

bool obsolete(const Json& release, const Index& current, const Index& previous,
              const std::set<std::string>& retained) {
    if (!managedBody(release,field(release,"tag_name"))) return false;
    const auto name = field(release, "tag_name");
    const auto [id, revision] = packTag(name);
    if (id.empty() || retained.contains(name)) return false;
    // created_at may predate the upload by months. Drafts have no publication
    // timestamp, so retain them until both build and last edit are old enough.
    using namespace std::chrono;
    auto oldEnough = [](const std::string& stamp, bool compact=false) {
        if (stamp.size()!=(compact ? 14u : 20u)) return false;
        std::tm utc{};
        std::istringstream time(stamp);
        time >> std::get_time(&utc, compact ? "%Y%m%d%H%M%S" : "%Y-%m-%dT%H:%M:%SZ");
        if (time.fail() || time.peek()!=std::char_traits<char>::eof()) return false;
        auto date=year{utc.tm_year+1900}/(utc.tm_mon+1)/utc.tm_mday;
        if (!date.ok() || utc.tm_sec>59) return false;
        auto when=sys_days(date)+hours(utc.tm_hour)+minutes(utc.tm_min)+seconds(utc.tm_sec);
        return when + days(14) <= floor<seconds>(system_clock::now());
    };
    if (!release.contains("draft") || !release.at("draft").is_boolean()) return false;
    const bool draft=release.at("draft");
    auto stamp=release.find(draft ? "updated_at" : "published_at");
    if (stamp==release.end() || !stamp->is_string() || !oldEnough(stamp->get<std::string>())) return false;
    if (draft) return oldEnough(revision.substr(0,14),true);
    if (!current.contains(id) || !previous.contains(id)) return false;
    const auto a = field(current.at(id), "revision"), b = field(previous.at(id), "revision");
    return release.at("draft") == false && a != b && revision < std::min(a,b);
}

void maintain() {
    auto info = findRelease(stable);
    if (info.is_null()) return;
    check(info.at("draft") == false, "Catalogue unavailable");
    Workspace work;
    auto current = getCatalogue(info, work);
    for (const auto& [id, item] : current) {
        auto manifest = work.path / manifestName(item);
        download(tag(item), manifest);
        check(readJson(manifest) == item, "Manifest mismatch " + id);
        checkRelease(item, manifest);
    }
    if (!assets(info).contains("previous.json")) return;
    auto previous = getCatalogue(info, work, "previous.json");
    std::set<std::string> retained;
    for (const auto* index : {&current, &previous})
        for (const auto& [id, item] : *index) retained.insert(tag(item));
    // Bound cleanup to one page and recheck ownership immediately before deletion.
    auto page = api("?per_page=100");
    check(page.is_array() && page.size() <= 100, "Invalid maintenance response");
    for (const auto& release : page) {
        if (!obsolete(release, current, previous, retained)) continue;
        auto latest = api(resource(release));
        managed(latest, field(release, "tag_name"));
        if (obsolete(latest, current, previous, retained)) api(resource(release), {"-X", "DELETE"});
    }
}

// Select every managed release older than the newest two of its pack. Drafts
// use storage too and count the same as public releases. The build time in the
// revision gives the order, since GitHub reports a commit date as created_at.
// Retained tags stay in addition to those two, whatever their age.
constexpr std::size_t keptRevisions=2;
std::vector<Json> superseded(const std::vector<Json>& all, const std::set<std::string>& retained) {
    // Keyed by revision, so that a release listed twice is counted once.
    std::map<std::string,std::map<std::string,Json,std::greater<>>> packs;
    for (const auto& info:all) {
        const auto name=field(info,"tag_name");
        const auto [id,revision]=packTag(name);
        if (!id.empty() && managedBody(info,name)) packs[id].emplace(revision,info);
    }
    std::vector<Json> result;
    for (const auto& [id,revisions]:packs) {
        std::size_t position{};
        for (const auto& [revision,info]:revisions)
            if (++position>keptRevisions && !retained.contains(field(info,"tag_name"))) result.push_back(info);
    }
    return result;
}

// Tags the public catalogue, its rollback copy and the committed reviews of
// staged terrain still need. Any doubt about them stops the cleanup.
std::set<std::string> referencedReleases() {
    const auto info=api("/tags/"+stable);
    publicRelease(info,stable);
    Workspace work;
    std::set<std::string> tags;
    Files snapshot;
    for (const std::string name:{"catalog.json","previous.json"}) {
        for (const auto& [id,item]:getCatalogue(info,work,name)) tags.insert(tag(item));
        snapshot.emplace(name,digest(work.path/name));
    }
    // A promotion between the two downloads would leave a gap.
    verifyAssets(assets(info),snapshot);
    const auto staged=bbnpack::root()/"docs/results/staged";
    // Git drops the folder once no staged report is left.
    if (fs::exists(staged)) for (const auto& entry:fs::directory_iterator(staged)) {
        const auto id=entry.path().filename().string();
        const auto item=readJson(entry.path()/(id+".manifest.json"));
        check(item.at("id")==id,"Incorrect staged report identity");
        tags.insert(tag(item));
    }
    return tags;
}

void prune(bool preview) {
    const auto retained=referencedReleases();
    const auto all=listReleases();
    const auto old=superseded(all,retained);
    std::uint64_t bytes{};
    for (const auto& candidate:old) {
        const auto name=field(candidate,"tag_name");
        std::uint64_t size{};
        for (const auto& asset:candidate.at("assets")) size+=asset.at("size").get<std::uint64_t>();
        if (!preview) {
            // Recheck identity and ownership immediately before deletion.
            const auto latest=api(resource(candidate));
            managed(latest,name);
            api(resource(latest),{"-X","DELETE"});
        }
        bytes+=size;
        std::cout<<(preview ? "Would delete " : "Deleted ")<<name
                 <<(candidate.at("draft")==true ? " (draft, " : " (public, ")<<size<<" bytes)\n";
    }
    std::cout<<(preview ? "Would delete " : "Deleted ")<<old.size()<<" of "<<all.size()
             <<" releases, "<<bytes<<" bytes\n";
}

void installedTerrainReport(const Json& item, const Json& installed) {
    if (regionalTerrain(item)) {
        const auto& depths=item.at("chart_depths");
        check(depths==installed.at("chart_depths") && depths.at("schema")==1 &&
              depths.at("cells")>0 && depths.at("records")>0 &&
              std::regex_match(field(depths,"sha256"),digestPattern) &&
              std::regex_match(field(item,"chart_inventory_sha256"),digestPattern),
              "Missing or inconsistent installed chart depths");
    }
    // Require every field from verifyTerrain, including the source and datum
    // inventory read back from the installed database.
    for (const char* key:{"maximum_zoom","terrain_index_sha256","terrain_tiles","tiles_per_zoom","terrain_sources"})
        check(installed.at(key)==item.at(key), "Installed terrain mismatch for "+field(item,"id")+" / "+key);
}

// Matching the upstream union cannot detect a missing upstream destination.
// Check the actual installed IDs, using the same southwest quarter-degree
// origin as the OSEA catalogue. A shared overview never satisfies this test.
void verifyOseaDetail(const Json& item, const Json& installed) {
    using namespace bbnpack::geo;
    const auto id = field(item, "id");
    for (const auto& [key, digest] : installed.items()) {
        if (!key.starts_with("openseamap:b4_") && !key.starts_with("openseamap:b5_")) continue;
        auto other = key;
        auto& band = other[std::string_view("openseamap:b").size()];
        band = band == '4' ? '5' : '4';
        check(installed.contains(other), id + " missing paired view " + other);
    }
    struct Location { const char* name; double lon, lat; };
    static constexpr Location locations[] = {
        {"Gdansk",18.66,54.38}, {"Gdynia",18.55,54.53}, {"Szczecin",14.55,53.42},
        {"Gizycko",21.77,54.04}, {"Mikolajki",21.57,53.8}, {"Warsaw",21.03,52.24},
        {"Portsmouth",-1.1,50.8}, {"Reykjavik",-21.94,64.15}, {"Stavanger",5.73,58.97},
        {"Amsterdam",4.9,52.38}, {"Helsinki",24.96,60.17}, {"Venice",12.34,45.43},
        {"Palma",2.65,39.56}, {"Hamburg",9.99,53.55}, {"Bremen",8.8,53.08},
        {"Manchester",-2.29,53.47}, {"Dublin",-6.26,53.35}, {"Brussels",4.35,50.86},
        {"Seville",-6.01,37.37}, {"Rome",12.47,41.89}, {"Belgrade",20.45,44.82},
        {"Tampere",23.76,61.5}, {"Tokyo",139.78,35.64}, {"Osaka",135.42,34.63},
        {"Cocos",96.85,-12.16}, {"Sydney",151.21,-33.86}, {"Fremantle",115.74,-32.05}
    };
    const Mask mask(read(item.at("coverage")));
    const auto origin = [](double x) { return std::to_string(static_cast<int>(std::floor(x * 4)) * 2500000); };
    for (const auto& [name, lon, lat] : locations) {
        if (!mask.covers(checked(GEOSGeom_createPointFromXY_r(ctx(),lon,lat)))) continue;
        const auto key = "openseamap:b4_" + origin(lon) + "_" + origin(lat);
        check(installed.contains(key), id + " missing detail at " + name + " (" + key + ")");
    }
}

void verifiedReport(const fs::path& dir, const Json& item) {
    const auto id=field(item,"id");
    const auto path=dir/"verified.txt";
    check(!fs::is_symlink(path) && fs::is_regular_file(path) &&
          fs::file_size(path)==id.size()+1, "Missing verification record for "+id);
    std::ifstream record(path,std::ios::binary);
    const std::string bytes{std::istreambuf_iterator<char>(record),{}};
    check(bytes==id+"\n","Incorrect verification record for "+id);
    if (item.at("type")=="vector" && item.at("provider")=="osea")
        verifyOseaDetail(item,readJson(dir/"installed.json"));
    if (item.at("type")=="terrain") installedTerrainReport(item,readJson(dir/"installed.json"));
}

// The normal publisher still requires the exact review and all platform
// evidence. Only private regional drafts may be saved before that review.
void stageTerrain(const fs::path& dir, const Json& reviews) {
    const auto dist=dir/"dist", report=dir/"report";
    unsigned staged=0;
    for (const auto& entry:fs::directory_iterator(dist)) {
        if (!entry.path().filename().string().ends_with(".manifest.json")) continue;
        const auto item=readJson(entry.path());
        candidate(item);
        check(regionalTerrain(item),"Only regional terrain may be staged");
        sourceTerms(item,reviews.at(pin()));
        verifiedReport(report,item);
        check(digest(report/manifestName(item)).hash==digest(entry.path()).hash,"Stage report differs from packed manifest");
        upload(item,entry.path(),true);
        ++staged;
    }
    check(staged==1,"Expected one regional terrain candidate");
}

void stagedReview(const Json& item,const fs::path& manifest,const Json& reviews) {
    check(regionalTerrain(item),"Only regional terrain may be reused");
    validate(item,reviews,manifest);
    verifiedReport(manifest.parent_path(),item);
}

// The PR planner skips regeneration of staged packs. Check the committed
// evidence here without needing credentials to read private draft assets.
Json reviewedPacks(const Json& ledger,const fs::path& staged) {
    const auto& packs=ledger.at(pin()).at("packs");
    Json selected=Json::array();
    for (const auto& [id,record]:packs.items()) {
        check(definitions().contains(id),"Unknown reviewed pack "+id);
        const auto& spec=definitions().at(id);
        if (regionalTerrain(spec)) {
            const auto path=staged/id/manifestName(spec);
            const auto item=readJson(path);
            check(item.at("id")==id,"Incorrect staged report identity");
            stagedReview(item,path,ledger);
        } else {
            check(!record.contains("staged_manifest_sha256"),"Only regional terrain may be staged");
        }
        selected.push_back(id);
    }
    return selected;
}

void verifyStaged(const fs::path& report,const Json& reviews) {
    unsigned found=0;
    for (const auto& entry:fs::directory_iterator(report)) {
        if (!entry.path().filename().string().ends_with(".manifest.json")) continue;
        const auto item=readJson(entry.path());
        stagedReview(item,entry.path(),reviews);
        const auto info=findRelease(tag(item));
        check(!info.is_null(),"Missing staged terrain release");
        const auto required=expectedFiles(item,entry.path());
        const auto actual=assets(info);
        check(actual.size()==required.size(),"Unexpected staged terrain assets");
        verifyAssets(actual,required);
        if (!info.at("draft").get<bool>()) publicRelease(info,tag(item));
        ++found;
    }
    check(found==1,"Expected one reviewed staged terrain report");
}

// Report every requested pack even when some runners failed before creating a manifest.
void inventory(const fs::path& folder) {
    Index built;
    ChartRevisions revisions;
    const auto reviews=readJson(bbnpack::root()/"reviews.json");
    std::size_t approved{};
    std::cout << "## Universal pack candidates\n\n"
              << "| Pack | Verified | Download bytes | Installed bytes | Release review |\n"
              << "|---|---|---:|---:|---|\n";
    for (const auto& [id,definition] : definitions()) {
        const auto dir=folder/("report-"+id);
        try {
            const auto item=readJson(dir/manifestName(definition));
            verifiedReport(dir,item);
            check(item.at("id")==id, "Incorrect report identity");
            candidate(item);
            revisions.report(item,dir);
            built.emplace(id,item);
            bool reviewed=false;
            try { validate(item,reviews,dir/manifestName(definition)); reviewed=true; ++approved; }
            catch (const std::exception& e) { std::cerr<<id<<": "<<e.what()<<'\n'; }
            std::cout << "| " << id << " | yes | " << item.at("compressed_size") << " | "
                      << item.at("installed_size") << " | " << (reviewed?"approved":"pending") << " |\n";
        } catch (const std::exception& e) {
            std::cerr<<id<<": "<<e.what()<<'\n';
            std::cout << "| " << id << " | missing or failed | — | — | blocked |\n";
        }
    }
    std::cout << "\nVerified " << built.size() << "/" << definitions().size() << ". Release evidence accepted for " << approved
              << "/" << definitions().size() << ". Virtual manifests exclude provider downloads. This check publishes nothing.\n";
    check(built.size()==definitions().size(), "Incomplete full pack build");
    consistent(built);
}

std::string iwlsNotice(std::string text, const std::string& licensee) {
    constexpr std::string_view slot="[insert User's name or corporate name]";
    auto pos=text.find(slot);
    check(licensee=="Bareboat Necessities" && pos!=text.npos && text.rfind(slot)==pos,
          "Invalid CHS licensee or notice template");
    return text.replace(pos,slot.size(),licensee);
}

void selftest() {
    auto reject = [](auto test) {
        try { test(); } catch (const std::exception&) { return; }
        throw std::runtime_error("Publication safety check accepted an invalid candidate");
    };
    const auto chs=readJson(bbnpack::root()/"reviews.json").at(pin()).at("source_reviews").at("chs-iwls");
    const auto licensee=field(chs,"licensee");
    std::ifstream noticeFile(bbnpack::root()/"docs/release-notices.md");
    const std::string notices(std::istreambuf_iterator<char>(noticeFile),{});
    check(marker.find("This product is not to be used for navigation.")!=marker.npos &&
          marker.find("docs/release-notices.md")!=marker.npos &&
          marker.find("LICENSES/NOAA-ENC.txt")!=marker.npos &&
          marker.size()<700 && notices.find(licensee)!=notices.npos &&
          iwlsNotice("[insert User's name or corporate name]",licensee)==licensee,
          "Missing warning or Canadian licensee");
    reject([&]{iwlsNotice("missing name",licensee);});
    check(releaseBody("tides-currents-v3-test").find("Harmonic station data")!=std::string::npos &&
          releaseBody("world-shapes-v3-test")==marker,"Incorrect notice scope");
    check(packTag("world-shapes-v3-20261222000000-abcdefabcdef").id=="world-shapes" &&
          packTag("unknown-v3-20261222000000-abcdefabcdef").id.empty() && packTag(stable).id.empty() &&
          packTag("world-shapes-v2-20261222000000-abcdefabcdef").id.empty() &&
          packTag("world-shapes-v1-20261222000000-abcdefabcdef").id.empty(),"Unexpected managed tag");
    Json encItem{{"id","noaa-east"},{"sources",{{"noaa",{{"terms_url",bbnpack::encTerms},{"terms_sha256",bbnpack::reviewedEncTerms()},{"original_terms_sha256",bbnpack::encOriginalTermsSha256}}}}}};
    checkEncAgreement(encItem);
    encItem["sources"]["noaa"]["original_terms_sha256"]="changed";
    reject([&]{ checkEncAgreement(encItem); });
    encItem["sources"]["noaa"]["original_terms_sha256"]=bbnpack::encOriginalTermsSha256;
    encItem["sources"]["noaa"]["terms_sha256"]="unreviewed";
    reject([&]{ checkEncAgreement(encItem); });
    encItem["id"]="osea-japan-3d";
    reject([&]{ checkEncAgreement(encItem); });
    encItem["sources"].erase("noaa");
    checkEncAgreement(encItem);
    auto area=definitions().at("world-3d");
    area["sources"]["maximum_zoom"]=9;
    area["terrain_sources"]=Json::array({"fixture"});
    area.update(bbnpack::terrainCoverage(bbnpack::terrainRuns(area.at("coverage"),9)));
    checkTerrainCoverage(area);
    auto installed=area;
    installedTerrainReport(area,installed);
    installed.erase("terrain_index_sha256");
    reject([&]{installedTerrainReport(area,installed);});
    installed=area;
    installed["terrain_sources"]=Json::array({"different"});
    reject([&]{installedTerrainReport(area,installed);});
    auto altered=area;
    altered["terrain_index_sha256"]=std::string(64,'0');
    reject([&]{ checkTerrainCoverage(altered); });
    altered=area;
    altered["tiles_per_zoom"][9]=0;
    reject([&]{ checkTerrainCoverage(altered); });
    altered=area;
    altered["coverage"]=definitions().at("osea-japan-3d").at("coverage");
    reject([&]{ checkTerrainCoverage(altered); });
    auto item = definitions().at("brazil-raster");
    const std::string hash(64,'a');
    item.update({{"generator",pin()}, {"revision","20261221000000-abcdefabcdef"},
                 {"input_sha256",hash}, {"content_sha256",std::string(emptyContent)}, {"compatibility","bbn-cache-1"},
                 {"components",Json::object()},{"redistribution",false},
                 {"volumes",Json::array()}, {"compressed_size",0}, {"installed_size",0}, {"file_count",0}});
    Json reviews;
    item["disclosure"]="Not for navigation";
    ChartRevisions revisions;
    {
        const auto& chart = definitions().at("osea-japan");
        Json cells = {{"openseamap:b1_1350000000_300000000",hash}};
        reject([&]{ verifyOseaDetail(chart,cells); });
        for (auto origin : {"1397500000_355000000","1352500000_345000000"})
            for (auto band : {"openseamap:b4_","openseamap:b5_"})
                cells[std::string(band)+origin] = hash;
        verifyOseaDetail(chart,cells);
        auto missing = cells;
        missing.erase("openseamap:b5_1352500000_345000000");
        reject([&]{ verifyOseaDetail(chart,missing); });
        cells.erase("openseamap:b4_1397500000_355000000");
        reject([&]{ verifyOseaDetail(chart,cells); });
    }
    revisions.add("noaa",Json{{"shared",hash}});
    revisions.add("noaa",Json{{"shared",hash},{"inland",hash}});
    revisions.add("europe",Json{{"shared",std::string(64,'b')}});
    reject([&]{revisions.add("noaa",Json{{"shared",std::string(64,'b')}});});
    reject([&]{revisions.add("noaa",Json{{"unverified","bad"}});});
    const auto credit=item.at("attribution");
    candidate(item);
    {
        Workspace report;
        const auto path=report.path/"verified.txt";
        reject([&]{verifiedReport(report.path,item);});
        std::ofstream(path,std::ios::binary)<<"brazil-raster\n";
        verifiedReport(report.path,item);
        std::ofstream(path,std::ios::binary)<<"brazil-rastex\n";
        reject([&]{verifiedReport(report.path,item);});
        std::ofstream(path)<<"brazil-raster\nextra\n";
        reject([&]{verifiedReport(report.path,item);});
        auto retained=item;
        retained["generator"]=std::string(40,'b');
        validateEntry(retained);
        reject([&]{candidate(retained);});
        retained["disclosure"]="";
        reject([&]{validateEntry(retained);});
    }
    {
        auto chart=definitions().at("osea-japan");
        chart.update({{"generator",pin()},{"revision","20261221000000-abcdefabcdef"},{"input_sha256",hash},
                      {"content_sha256",hash},{"compatibility","bbn-cache-1"},{"feature_schema",11},
                      {"inventory_schema",5},{"mesh_format",bbnpack::meshFormat},
                      {"portrayal_catalogue","33cd0ac8bb883eb4484ab8c7e538f6701247e28ce02abd45326d50412bbbce6c"},
                      {"safety_profile",{{"shallow_contour",5},{"safety_contour",30},{"safety_depth",30},{"deep_contour",30}}},
                      {"attribution","Fixture"},{"disclosure","Not for navigation"},{"sources",Json::object()},
                      {"volumes",Json::array({{{"name","osea-japan.bbnpak.001"},{"sha256",hash},{"size",1u}}})},
                      {"compressed_size",1u},{"installed_size",1u},{"file_count",1u}});
        for (const auto& file:fs::directory_iterator(bbnpack::root()/"LICENSES"))
            if (file.is_regular_file())
                chart["notice_sha256"][file.path().filename().string()]=bbnpack::sha256(file.path());
        candidate(chart);
        chart["mesh_format"]="enc-pages-17";
        reject([&]{validateEntry(chart);});
        chart["mesh_format"]=bbnpack::meshFormat;
        chart["version"]=2;
        reject([&]{validateEntry(chart);});
        chart["version"]=1;
        reject([&]{validateEntry(chart);});
        chart["version"]=bbnpack::packVersion;
        for (const auto& split:formerRegions()) {
            // The parts must cover the whole former region.
            using namespace bbnpack::geo;
            const auto& former=split.at("definition");
            const auto id=field(former,"id");
            Parts parts;
            Index complete;
            for (const auto& part:split.at("into")) {
                const auto name=part.get<std::string>();
                complete[name]=definitions().at(name);
                parts.push_back(read(complete.at(name).at("coverage")));
            }
            check(complete.contains(id) &&
                  GEOSCovers_r(ctx(),combine(std::move(parts)).get(),read(former.at("coverage")).get())==1,
                  "Former region exceeds its parts");
            const Index current{{id,former}};
            completeSplits(current,current);
            completeSplits(current,complete);
            completeSplits({},{{id,definitions().at(id)}});
            if (complete.size()>1)
                reject([&]{completeSplits(current,{{id,definitions().at(id)}});});
            if (former.at("type")=="terrain") {
                auto relief=chart;
                for (auto key:{"mesh_format","terrain","charts"}) relief.erase(key);
                const auto built=[&](const Json& definition) {
                    relief.update(definition);
                    relief["terrain_schema"]=3;
                    relief["maximum_zoom"]=12;
                    relief["sources"]["maximum_zoom"]=12;
                    relief["terrain_sources"]=Json::array({"fixture"});
                    relief["volumes"][0]["name"]=id+".bbnpak.001";
                    relief.update(bbnpack::terrainCoverage(bbnpack::terrainRuns(relief.at("coverage"),12)));
                };
                built(definitions().at(id));
                candidate(relief);
                built(former);
                validateEntry(relief);
                reject([&]{candidate(relief);});
                continue;
            }
            // Retain the former public pack, but never build it again.
            auto region=chart;
            region.update(definitions().at(id));
            region["volumes"][0]["name"]=id+".bbnpak.001";
            candidate(region);
            region.update(former);
            validateEntry(region);
            reject([&]{candidate(region);});
            region["name"]="Changed";
            reject([&]{validateEntry(region);});
        }
        // Replace every former chart and terrain entry in one promotion, as the
        // public catalogue requires. A region that shrinks needs the new edition
        // of the one that takes over the area. A region that only grows does not.
        Index retained, replacements;
        for (const auto& split:formerRegions()) {
            retained[field(split.at("definition"),"id")]=split.at("definition");
            for (const auto& part:split.at("into"))
                replacements[part.get<std::string>()]=definitions().at(part.get<std::string>());
        }
        const auto promoted=[&](const Index& changes) {
            auto proposed=retained;
            for (const auto& [id,item]:changes) proposed[id]=item;
            completeSplits(retained,proposed);
        };
        promoted({});
        promoted(replacements);
        int required=0;
        for (const auto& [id,item]:replacements) {
            bool receives=false;
            for (const auto& split:formerRegions())
                if (field(split.at("definition"),"id")!=id)
                    for (const auto& part:split.at("into")) receives=receives || part==id;
            auto partial=replacements;
            partial.erase(id);
            if (receives) {
                ++required;
                reject([&]{promoted(partial);});
            } else promoted(partial);
        }
        check(formerRegions().empty() || required>0,"No region receives area");
    }
    const Index proposed{{"brazil-raster",item}};
    verifySnapshot(proposed,&proposed);
    reject([&]{verifySnapshot({},nullptr);});
    auto stale=proposed;
    stale.at("brazil-raster")["revision"]="20261220000000-abcdefabcdef";
    reject([&]{verifySnapshot(stale,&proposed);});
    const Json invalidRaster{{"content_sha256",hash},{"components",{{"chart.kap",42}}},{"redistribution",true}};
    for (const auto& [key,value]:invalidRaster.items()) {
        auto corrupt=item;
        corrupt[key]=value;
        reject([&]{validateFormat(corrupt);});
    }
    item["attribution"]="";
    reject([&]{ candidate(item); });
    item["attribution"]=credit;
    reject([&]{ validate(item, reviews); });
    auto& review = reviews[pin()];
    // Physical board measurements are independent of the universal reader gate.
    review["reference_sha256"]=hash;
    review["reference_manifest_list_sha256"]=std::string(64,'a');
    int job=0;
    for (const auto* target : platforms)
        review["platform_reports"][target] =
            "https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/1/job/"+std::to_string(++job);
    item["redistribution"]=false;
    item["sources"]={{"catalogues",Json::array({"fixture"})}};
    const auto required=Json::array({"raster-instructions"});
    review["source_requirements"]["brazil-raster"]=required;
    auto& record=review["source_reviews"]["raster-instructions"];
    record={{"decision","approved"},{"scope","metadata only"},{"conditions","No charts"},
            {"terms_url","https://example.org/terms"}};
    review["packs"]["brazil-raster"] = {{"review_url","https://example.org/rights"},{"input_sha256",hash},
                                         {"source_ids",required},{"sources",item.at("sources")}};
    record["decision"]="pending";
    reject([&]{ validate(item,reviews); });
    record["decision"]="approved";
    item["redistribution"]=true;
    reject([&]{ validate(item,reviews); });
    item["redistribution"]=false;
    item["sources"]["other"]="unreviewed";
    reject([&]{ validate(item,reviews); });
    item["sources"].erase("other");
    validate(item, reviews);
    item["input_sha256"] = std::string(64,'c');
    reject([&]{ validate(item, reviews); });
    item["input_sha256"] = hash;
    check(!awaitingReview(item,reviews),"Reviewed pack held");
    {
        Workspace staged;
        const std::string id="noaa-gulf-3d";
        const auto dir=staged.path/id;
        fs::create_directory(dir);
        auto pack=definitions().at(id);
        auto installed=bbnpack::terrainCoverage(bbnpack::terrainRuns(pack.at("coverage"),12));
        installed["terrain_sources"]=Json::array({Json::array({"fixture","1","test datum"})});
        installed["chart_depths"]={{"schema",1},{"cells",1},{"records",1},{"sha256",hash}};
        pack["chart_inventory_sha256"]=hash;
        pack.update(installed);
        const Json enc={{"terms_url",bbnpack::encTerms},{"terms_sha256",bbnpack::reviewedEncTerms()},
                        {"original_terms_sha256",bbnpack::encOriginalTermsSha256},{"sha256",hash}};
        pack.update({{"generator",pin()},{"revision","20261221000000-abcdefabcdef"},
                     {"compatibility","bbn-cache-1"},{"terrain_schema",3},
                     {"input_sha256",hash},{"content_sha256",hash},{"attribution","Fixture"},
                     {"disclosure","Not for navigation"},{"sources",{{"maximum_zoom",12},{"noaa",enc}}},
                     {"volumes",Json::array({{{"name",id+".bbnpak.001"},{"sha256",hash},{"size",1u}}})},
                     {"compressed_size",1u},{"installed_size",1u},{"file_count",1u}});
        for (const auto& file:fs::directory_iterator(bbnpack::root()/"LICENSES"))
            if (file.is_regular_file())
                pack["notice_sha256"][file.path().filename().string()]=bbnpack::sha256(file.path());
        auto ledger=reviews;
        auto& entry=ledger[pin()];
        const auto ids=Json::array({"noaa-enc","noaa-public-download","regional-relief"});
        entry["source_requirements"][id]=ids;
        for (const auto& key:ids) entry["source_reviews"][key.get<std::string>()]=record;
        const auto path=dir/manifestName(pack);
        std::ofstream(path)<<pack;
        std::ofstream(dir/"installed.json")<<installed;
        std::ofstream(dir/"verified.txt")<<id<<'\n';
        auto& approval=entry["packs"][id];
        approval={{"review_url","https://example.org/fixture"},{"input_sha256",hash},
                  {"sources",pack.at("sources")},{"source_ids",ids},{"terrain_sources",installed.at("terrain_sources")}};
        reject([&]{reviewedPacks(ledger,staged.path);});
        approval["staged_manifest_sha256"]=bbnpack::sha256(path);
        check(reviewedPacks(ledger,staged.path).size()==2,"Missing staged selection");
        check(!awaitingReview(pack,ledger,path),"Exact reviewed manifest held");
        fs::remove(dir/"verified.txt");
        reject([&]{reviewedPacks(ledger,staged.path);});
        std::ofstream(dir/"verified.txt")<<id<<'\n';
        pack["volumes"][0]["sha256"]=std::string(64,'e');
        std::ofstream(path)<<pack;
        check(awaitingReview(pack,ledger,path),"Different volume accepted for reviewed inputs");
        reject([&]{validate(pack,ledger,path);});
        reject([&]{reviewedPacks(ledger,staged.path);});
    }
    auto unreviewed=reviews;
    unreviewed[pin()]["packs"].erase("brazil-raster");
    sourceTerms(item,unreviewed.at(pin())); // private staging may precede exact review
    check(awaitingReview(item,unreviewed),"Missing build review ignored");
    item["operation"] = "script";
    reject([&]{awaitingReview(item,unreviewed);});
    reject([&]{ validate(item, reviews); });
    item["operation"] = "brazil-raster";
    item["os"] = "linux";
    reject([&]{ validate(item, reviews); });
    item.erase("os");
    for (const auto* target : {"linux-amd64","linux-arm64","windows-amd64","windows-arm64"}) {
        auto partial = reviews;
        auto& reports = partial[pin()]["platform_reports"];
        reports.erase(target);
        reports["pi4"] = reports["pi5"] = "https://example.org/hardware";
        reject([&]{ validate(item, partial); });
    }
    for (const auto& url : {"https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/1/job/1",
                            "https://github.com/bareboat-necessities/bbn-chartplotter/actions/runs/2/job/4"}) {
        auto partial=reviews;
        partial[pin()]["platform_reports"]["windows-arm64"]=url;
        reject([&]{validate(item,partial);});
    }
    for (auto key : {"reference_sha256","reference_manifest_list_sha256"}) {
        auto partial=reviews;
        partial[pin()].erase(key);
        reject([&]{validate(item,partial);});
    }
    auto hydroReview=readJson(bbnpack::root()/"reviews.json").at(pin());
    auto hydro=definitions().at("tides-currents");
    auto& source=hydroReview["source_reviews"]["xtide"];
    source["decision"]="approved";
    source["archive_sha256"]=hash;
    hydro["sources"]={{"xtide",{{"sha256",hash}}}};
    hydro["harmonic_schema"]=1;
    hydro["station_counts"]={{"tides",3349},{"currents",4715},{"subordinate",3979}};
    hydro["notice_sha256"]["XTide.txt"]="25bc11c5e5415b75e169e0d7edfbf6353911a40b27ab3ec0898ca17361e5b6a2";
    hydro["input_sha256"]=hash;
    hydroReview["packs"]["tides-currents"]={{"input_sha256",hash},{"sources",hydro.at("sources")},
        {"source_ids",hydroReview.at("source_requirements").at("tides-currents")}};
    sourceApproval(hydro,hydroReview);
    for (auto key:{"forecast_days","expires","valid_from"}) {
        hydro[key]=90;
        reject([&]{sourceApproval(hydro,hydroReview);});
        hydro.erase(key);
    }
    source["archive_sha256"]=std::string(64,'f');
    reject([&]{sourceApproval(hydro,hydroReview);});
    source["archive_sha256"]=hash;
    hydro["station_counts"]["currents"]=0;
    reject([&]{sourceApproval(hydro,hydroReview);});
    auto mixed=review;
    auto combined=item;
    combined["id"]="osea-japan-3d";
    combined["type"]="terrain";
    combined["sources"]={{"noaa",Json::object()},{"japan",{{"sha256",hash}}}};
    combined["terrain_sources"]=Json::array({"fixture"});
    Json rights=Json::array({"noaa-enc","noaa-public-download","osm-odbl","osea-v7","nied-gttm-2020","gebco-2026","gmrt-2026"});
    for (const auto& key:rights) mixed["source_reviews"][key.get<std::string>()]=record;
    mixed["source_reviews"]["osea-v7"]["catalogue_sha256"]["japan"]=hash;
    mixed["source_requirements"]["osea-japan-3d"]=rights;
    auto& verified=mixed["packs"]["osea-japan-3d"];
    verified={{"sources",combined.at("sources")},{"input_sha256",hash},{"source_ids",rights},
              {"terrain_sources",combined.at("terrain_sources")}};
    // A reviewed NOAA catalogue is sufficient for overlapping terrain.
    sourceApproval(combined,mixed);
    // Same terrain ID, different overlap. A matching OSEA digest alone is
    // insufficient when the acquisition halo includes Australian bathymetry.
    {
        auto au=mixed;
        auto coastal=combined;
        coastal["sources"]["australia"]={{"sha256",hash}};
        au["source_reviews"]["osea-v7"]["catalogue_sha256"]["australia"]=hash;
        auto& sources=au["source_requirements"]["osea-japan-3d"];
        auto& build=au["packs"]["osea-japan-3d"];
        build["sources"]=coastal.at("sources");
        for (const char* key:{"ga-australia-2026","ga-perth-2026","ausseabed-grids-2026","ga-darwin-2012",
                              "csiro-estuaries-2025","imas-eez-2026","nsw-oeh-2015","victoria-nearshore-2009"}) {
            reject([&]{sourceApproval(coastal,au);});
            au["source_reviews"][key]=record;
            sources.push_back(key);
            build["source_ids"]=sources;
        }
        sourceApproval(coastal,au);
    }
    // European chart inputs in any acquisition halo require the exact
    // catalogue bound to every European depth review.
    {
        auto eu=mixed;
        auto crossing=combined;
        crossing["sources"]["europe"]={{"sha256",hash}};
        eu["source_reviews"]["osea-v7"]["catalogue_sha256"]["europe"]=hash;
        auto& sources=eu["source_requirements"]["osea-japan-3d"];
        auto& build=eu["packs"]["osea-japan-3d"];
        build["sources"]=crossing.at("sources");
        for (const char* key:{"pangaea-972152","pangaea-972153","no-kartverket-50m","fi-syke-2016",
                              "pangaea-938628","es-socib-2026","emodnet-dtm-2024","nl-rws-grids",
                              "bsh-terrain-2026","baw-trave-2023","trilawatt-2021","emodnet-hr-2026",
                              "shom-coastal-2026","infomar-2026","jncc-bassurelle-2013"}) {
            reject([&]{sourceApproval(crossing,eu);});
            eu["source_reviews"][key]=record;
            eu["source_reviews"][key]["catalogue_sha256"]=hash;
            sources.push_back(key);
            build["source_ids"]=sources;
        }
        sourceApproval(crossing,eu);
        eu["source_reviews"]["nl-rws-grids"]["catalogue_sha256"]=std::string(64,'d');
        reject([&]{sourceApproval(crossing,eu);});
    }
    auto changedCatalogue=combined;
    changedCatalogue["sources"]["noaa"]["active_sha256"]=std::string(64,'d');
    reject([&]{sourceApproval(changedCatalogue,mixed);});
    for (std::size_t i=0; i<rights.size(); ++i) {
        auto missing=mixed;
        missing["source_requirements"]["osea-japan-3d"].erase(i);
        missing["packs"]["osea-japan-3d"]["source_ids"].erase(i);
        reject([&]{sourceApproval(combined,missing);});
    }
    mixed["source_reviews"]["osea-v7"]["catalogue_sha256"]["japan"]="changed";
    reject([&]{sourceApproval(combined,mixed);});
    Json published{{"tag_name",stable},{"body",releaseBody(stable)},{"draft",false},
                   {"prerelease",false},{"published_at","2026-12-22T00:00:00Z"}};
    publicRelease(published,stable);
    for (const auto key:{"draft","prerelease"}) {
        auto invalid=published;
        invalid[key]=true;
        reject([&]{publicRelease(invalid,stable);});
    }
    published["published_at"]=nullptr;
    reject([&]{publicRelease(published,stable);});
    Index actual{{"x", {{"size",1},{"state","uploaded"},{"digest","sha256:"+hash}}}};
    verifyAssets(actual, {{"x",{1,hash}}});
    reject([&]{ verifyAssets(actual, {{"x",{1,"bad"}}}); });
    reject([&]{ verifyAssets(actual, {{"x",{2,hash}}}); });
    auto chart = definitions().at("osea-japan"), terrain = definitions().at("osea-japan-3d");
    chart["sources"]["japan"] = {{"sha256",hash}};
    terrain["sources"]["shapes"] = {{"sha256",hash}};
    terrain["sources"]["japan"] = {{"sha256",std::string(64,'b')}};
    reject([&]{ consistent({{"osea-japan",chart},{"osea-japan-3d",terrain}}); });
    terrain["sources"]["japan"] = chart["sources"]["japan"];
    consistent({{"osea-japan",chart},{"osea-japan-3d",terrain}});
    auto other = definitions().at("noaa-east-3d");
    other["sources"]["shapes"] = terrain["sources"]["shapes"];
    other["sources"]["noaa"] = {{"sha256",hash}};
    terrain["sources"]["noaa"] = {{"sha256",std::string(64,'b')}};
    reject([&]{ consistent({{"noaa-east-3d",other},{"osea-japan-3d",terrain}}); });
    other["sources"]["noaa"] = terrain["sources"]["noaa"];
    consistent({{"noaa-east-3d",other},{"osea-japan-3d",terrain}});
    other["sources"]["shapes"]["sha256"] = std::string(64,'b');
    reject([&]{ consistent({{"noaa-east-3d",other},{"osea-japan-3d",terrain}}); });
    const std::string ancient="2000-01-01T00:00:00Z", future="2999-01-01T00:00:00Z";
    Json retired{{"body",marker},{"tag_name","brazil-raster-v3-20000101000000-abcdefabcdef"},
                 {"draft",true},{"created_at",ancient},{"updated_at",ancient}};
    check(obsolete(retired,{},{},{}), "Old managed draft retained");
    check(!obsolete(retired,{},{},{field(retired,"tag_name")}), "Rollback asset unprotected");
    retired["updated_at"]=future;
    check(!obsolete(retired,{},{},{}),"Active draft targeted");
    retired["draft"]=false;
    Index current{{"brazil-raster",{{"revision","20020101000000-abcdefabcdef"}}}};
    Index previous{{"brazil-raster",{{"revision","20010101000000-abcdefabcdef"}}}};
    for (const auto& stamp:Json::array({nullptr,"invalid","2000-02-31T00:00:00Z",future})) {
        retired["published_at"]=stamp;
        check(!obsolete(retired,current,previous,{}),"Uncertain or recent publication targeted");
    }
    retired["published_at"]=ancient;
    check(obsolete(retired,current,previous,{}),"Old superseded release retained");
    retired["draft"]=true;
    retired["updated_at"]=ancient;
    retired["body"] = "unrelated";
    check(!obsolete(retired,{},{},{}), "Foreign release targeted");
    // Only the newest two revisions of each pack survive, in any listed order.
    auto listed=[](const std::string& name,bool isDraft=false) {
        return Json{{"tag_name",name},{"body",releaseBody(name)},{"draft",isDraft}};
    };
    auto revision=[](const std::string& id,int day) {
        return id+"-v3-200001"+std::to_string(day)+"000000-abcdefabcdef";
    };
    auto selected=[](const std::vector<Json>& all,const std::set<std::string>& keep) {
        std::set<std::string> names;
        for (const auto& info:superseded(all,keep)) names.insert(field(info,"tag_name"));
        return names;
    };
    using Names=std::set<std::string>;
    const std::string pack="osea-japan", relief="osea-japan-3d";
    std::vector<Json> history{listed(revision(pack,12)),listed(revision(pack,14)),listed(stable),
                              listed(revision(pack,11)),listed(revision(pack,13)),
                              listed(revision(relief,10)),listed(revision(relief,11))};
    check(selected(history,{})==Names{revision(pack,11),revision(pack,12)},"Incorrect superseded releases");
    // Drafts take part, but cannot displace the release users download.
    history={listed(revision(relief,12),true),listed(revision(relief,13),true),
             listed(revision(relief,11)),listed(revision(relief,10))};
    check(selected(history,{revision(relief,11)})==Names{revision(relief,10)},"Catalogue release unprotected");
    // A page boundary can repeat a release. It must not count as a second one.
    history={listed(revision(pack,12)),listed(revision(pack,12)),listed(revision(pack,11))};
    check(selected(history,{}).empty(),"Repeated release counted twice");
    history={listed(revision(pack,14)),listed(revision(pack,13)),listed(revision(pack,12)),
             listed(revision("unknown",12)),listed(revision("unknown",13)),listed(revision("unknown",14)),
             listed("v1.0"),listed("v1.1"),listed("v1.2")};
    history[2]["body"]="custom notes";
    check(selected(history,{}).empty(),"Foreign or edited release targeted");
    std::cout << "Release review, digest, source cohort and retention tests passed\n";
}
} // namespace

int publish(int argc, char** argv) {
    (void)bbnpack::reviewedEncTerms();
    if (argc==4 && std::string_view(argv[2])=="iwls-notice") {
        const auto chs=readJson(bbnpack::root()/"reviews.json").at(pin()).at("source_reviews").at("chs-iwls");
        check(bbnpack::sha256(argv[3])==field(chs,"notice_template_sha256"),
              "Changed CHS clause 10 notice. Review the current agreement.");
        std::ifstream file(argv[3],std::ios::binary);
        std::cout<<iwlsNotice(std::string(std::istreambuf_iterator<char>(file),{}),field(chs,"licensee"));
        return 0;
    }
    check(argc == 3 || (argc == 5 && std::string(argv[3]) == "--folder"),
          "Usage: publish inventory|reviewed|check|upload|stage-terrain|verify-staged|promote|maintain|prune|prune-preview|verify-public|verify-bytes|selftest [--folder DIR]");
    const std::string op = argv[2];
    if (op=="verify-public" || op=="verify-bytes") {
        check(argc==3,"Public checks only use published data");
        verifyPublic(op=="verify-bytes");
        return 0;
    }
    if (op == "inventory") { inventory(argc==5 ? argv[4] : "reports"); return 0; }
    if (op == "selftest") { selftest(); return 0; }
    if (op == "maintain") { maintain(); return 0; }
    if (op == "prune" || op == "prune-preview") {
        check(argc==3,"No folder for release cleanup");
        prune(op=="prune-preview");
        return 0;
    }
    if (op=="reviewed") {
        auto ledger=readJson(bbnpack::root()/"reviews.json");
        std::cout<<reviewedPacks(ledger,bbnpack::root()/"docs/results/staged").dump()<<'\n';
        return 0;
    }
    if (op=="stage-terrain" || op=="verify-staged") {
        check(argc==5,"A directory is required");
        const auto reviews=readJson(bbnpack::root()/"reviews.json");
        if (op=="stage-terrain") stageTerrain(argv[4],reviews);
        else verifyStaged(argv[4],reviews);
        return 0;
    }
    check(op == "upload" || op == "promote" || op=="check", "Unknown publication command");
    fs::path folder = argc == 5 ? argv[4] : "dist";
    const auto reviews = readJson(bbnpack::root() / "reviews.json");
    Index changes;
    std::map<std::string, fs::path> paths;
    if (fs::exists(folder)) for (const auto& entry : fs::recursive_directory_iterator(folder)) {
        if (op != "promote" && entry.path().parent_path() != folder) continue;
        if (!entry.path().filename().string().ends_with(".manifest.json")) continue;
        const auto item = readJson(entry.path());
        if (op=="check" && awaitingReview(item,reviews,entry.path())) return 3;
        if (op=="promote") verifiedReport(entry.path().parent_path(),item);
        if (op=="promote" && fs::exists(entry.path().parent_path()/"held.txt")) {
            check(awaitingReview(item,reviews,entry.path()),"Reviewed pack marked held");
            continue;
        }
        validate(item, reviews,entry.path());
        auto id = field(item, "id");
        check(changes.emplace(id, item).second, "Duplicate candidate " + id);
        paths.emplace(id, entry.path());
    }
    if (op=="check") {
        check(changes.size()==1,"Expected one candidate for review");
        return 0;
    }
    if (changes.empty()) {
        std::cout << "No changed manifests\n";
        return 0;
    }
    consistent(changes);
    if (op == "promote") promote(changes, paths);
    else for (const auto& [id, item] : changes) upload(item, paths.at(id));
    return 0;
}
