// Copyright (c) 2026 Mikhail Grushinskiy
#include "visual.hpp"
#include "common.hpp"
#include <nlohmann/json.hpp>
#include <chrono>
#include <fstream>
#include <string_view>
#include <vector>

namespace bbnpack {
namespace fs = std::filesystem;
using Json = nlohmann::json;
namespace {
struct Case { std::string_view id, name, extent; };
constexpr Case locations[] = {
    {"noaa-east", "ny-harbor", "-74.16,40.55,-73.91,40.77"},
    {"noaa-east", "liberty", "-74.067,40.668,-74.023,40.706"},
    {"noaa-east", "chesapeake", "-76.55,38.91,-76.32,39.05"},
    {"noaa-gulf", "tampa-bay", "-82.78,27.55,-82.46,27.91"},
    {"noaa-lakes-rivers", "hudson", "-74.03,41.64,-73.89,41.76"},
    {"noaa-lakes-rivers", "great-lakes", "-87.73,41.79,-87.49,41.98"},
    {"noaa-west", "california", "-122.54,37.75,-122.32,37.9"},
    {"noaa-north", "alaska", "-134.59,58.21,-134.22,58.39"},
    {"noaa-pacific", "hawaii", "-158.0,21.22,-157.8,21.39"},
    {"osea-europe-britain", "portsmouth", "-1.18,50.74,-1.04,50.85"},
    {"osea-europe-straits", "copenhagen", "12.52,55.63,12.72,55.77"},
    {"osea-europe-north-sea", "amsterdam", "4.81,52.34,5.03,52.45"},
    {"osea-europe-finland", "helsinki", "24.82,60.08,25.11,60.21"},
    {"osea-europe-finland", "sweden-finland", "23.8,65.63,24.35,65.88"},
    {"osea-europe-norway", "fjords", "6.82,62.02,7.35,62.19"},
    {"osea-europe-norway", "stavanger", "5.56,58.88,5.94,59.08"},
    {"osea-europe-norway-north", "lofoten", "14.4,68.14,14.8,68.32"},
    {"osea-europe-norway-north", "reykjavik", "-22.12,64.08,-21.74,64.22"},
    {"osea-europe-southwest", "mediterranean", "2.54,39.48,2.81,39.63"},
    {"osea-europe-southeast", "venice", "12.23,45.36,12.45,45.52"},
    {"osea-europe-southeast", "adriatic", "16.26,43.41,16.6,43.58"},
    {"osea-europe-southeast", "melilla", "-3.02,35.24,-2.88,35.35"},
    {"osea-australia-west", "fremantle", "115.67,-32.10,115.83,-31.99"},
    {"osea-australia-other", "cocos", "96.79,-12.22,96.98,-12.06"},
    {"osea-japan", "tokyo", "139.75,35.51,139.89,35.65"},
    {"osea-japan", "osaka", "135.27,34.55,135.52,34.73"},
    {"osea-australia-east", "sydney", "151.10,-33.91,151.32,-33.78"},
    {"osea-australia-east", "melbourne", "144.77,-37.99,145.08,-37.78"}
};
struct View { const char *name, *palette, *rotation, *tilt; };
constexpr View views[] = {
    {"day","day","0","0"}, {"dusk","dusk","0","0"}, {"night","night","0","0"},
    {"rotated","day","30","0"}, {"tilted","day","15","45"}
};
}

bool hasSnapshots(std::string_view id) {
    for (const auto& place : locations) if (id == place.id) return true;
    return false;
}

void snapshots(const fs::path& binary, const std::string& id, const fs::path& cache,
               const fs::path& packs, const fs::path& report) {
    using Clock = std::chrono::steady_clock;
    if (!hasSnapshots(id)) throw std::runtime_error("Missing visual regression location for " + id);
    const bool installed = !packs.empty();
    std::string mismatches;
    const auto phase = installed ? "installed" : "local";
    const auto directory = report / "screenshots" / phase;
    fs::create_directories(directory);
    const auto summary = report / "visual.json";
    Json result = installed ? Json::parse(std::ifstream(summary)) : Json::object();
    for (const auto& place : locations) {
        if (id != place.id) continue;
        for (const auto& view : views) {
            const auto key = std::string(place.name) + "-" + view.name;
            const auto output = directory / (key + ".png");
            const auto log = directory / (key + ".log");
            std::vector<std::string> args{binary, "--cache-dir", cache, "--offline", "--view=" + std::string(place.extent),
                "--size", "960x640", "--palette", view.palette, "--rotation", view.rotation, "--tilt", view.tilt,
                "--no-relief", "--no-basemap", "--chart-provider", id.starts_with("noaa-") ? "noaa" : "openseamap",
                "--prepare-jobs", "1", "--snapshot", output, "--profile"};
            if (installed) args.insert(args.end(), {"--packs-dir",packs});
            else args.insert(args.end(), {"--depth-shades","4"});
            fs::remove(output);
            const auto start = Clock::now();
            run(args,log);
            const auto elapsed = std::chrono::duration<double>(Clock::now()-start).count();
            std::ifstream stream(log);
            std::string ready;
            for (std::string line; std::getline(stream,line);) {
                if (line.starts_with("Ready with ") && !line.starts_with("Ready with 0 ") &&
                    line.find("ENC cell")!=line.npos) ready=line;
                if (line.find("Preprocessing ")!=line.npos || line.find("Preparing safety portrayal ")!=line.npos)
                    throw std::runtime_error("Unexpected chart preparation in " + key);
            }
            if (!stream.eof() || ready.empty()) throw std::runtime_error("No active charts in " + key);
            const auto hash = sha256(output);
            auto& row = result[key];
            row[phase] = {{"sha256",hash},{"process_seconds",elapsed},{"selection",ready}};
            if (installed) row["match"] = row.at("local").at("sha256")==hash;
            std::ofstream out(summary);
            out.exceptions(std::ios::failbit|std::ios::badbit);
            out << result.dump(2);
            out.close();
            if (installed && row.at("match")!=true) mismatches += " " + key;
        }
    }
    if (!mismatches.empty()) throw std::runtime_error("Screenshots differ in" + mismatches);
}
}
