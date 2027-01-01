// Copyright (c) 2026 Mikhail Grushinskiy
#pragma once

#include <filesystem>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <nlohmann/json.hpp>

namespace bbnpack {
inline constexpr std::string_view oseaBase =
    "https://github.com/bareboat-necessities/osm-chart-tiles/releases/download/";

// NOAA publishes its polygons and its active charts as two files. They can come
// from different releases when a cache on the way holds an older copy of one.
struct CatalogueMismatch : std::runtime_error {
    using std::runtime_error::runtime_error;
};
// Returns the edition and update of each active chart.
std::map<std::string, std::string> verifyNoaaCatalogues(const std::filesystem::path& polygons,
                                                        const std::filesystem::path& active);
// Reads a client catalogue of OSEA 7, compressed as published or plain. Each
// tile and depth gets the offset, and each asset the address, that it implies.
nlohmann::json oseaCatalogue(const std::filesystem::path& source);
nlohmann::json plan(const std::string& collection, const std::filesystem::path& source,
                    const std::filesystem::path& active = {});
void verifyCoverage(const nlohmann::json& expected, const nlohmann::json& actual);
}
