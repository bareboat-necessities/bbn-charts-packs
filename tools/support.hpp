// Copyright (c) 2026 Mikhail Grushinskiy
#pragma once

#include <cstdint>
#include <filesystem>
#include <nlohmann/json.hpp>
#include <vector>

namespace bbnpack {
struct TerrainRun {
    int zoom, row, first, last;
    bool operator==(const TerrainRun&) const = default;
};

void verifyHierarchy(const std::vector<TerrainRun>& runs);
std::vector<TerrainRun> terrainRuns(const nlohmann::json& geometry, int zoom);
nlohmann::json terrainCoverage(const std::vector<TerrainRun>& expected);
nlohmann::json chartDepthMetrics(const std::filesystem::path& file);
nlohmann::json verifyTerrain(const std::filesystem::path& directory,
                             const std::vector<TerrainRun>& expected);
void verifyTerrainInputs(const std::filesystem::path& cache);
int terrainZoom();
int forecastDays();
bool forecastCurrent(const nlohmann::json& manifest, std::int64_t now);
void verifyIwlsStations(const std::filesystem::path& database, const std::filesystem::path& snapshot);
void verifyNoaaStations(const std::filesystem::path& database, const std::filesystem::path& snapshot);
nlohmann::json verifyHydro(const std::filesystem::path& directory, int days);
nlohmann::json prepareSupport(const std::filesystem::path& binary, const std::filesystem::path& cache,
                              const nlohmann::json& item);
} // namespace bbnpack
