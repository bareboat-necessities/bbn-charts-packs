#pragma once

#include <filesystem>
#include <map>
#include <stdexcept>
#include <string>
#include <nlohmann/json.hpp>

namespace bbnpack {
// NOAA publishes its polygons and its active charts as two files. They can come
// from different releases when a cache on the way holds an older copy of one.
struct CatalogueMismatch : std::runtime_error {
    using std::runtime_error::runtime_error;
};
// Returns the edition and update of each active chart.
std::map<std::string, std::string> verifyNoaaCatalogues(const std::filesystem::path& polygons,
                                                        const std::filesystem::path& active);
nlohmann::json plan(const std::string& collection, const std::filesystem::path& source,
                    const std::filesystem::path& active = {});
void verifyCoverage(const nlohmann::json& expected, const nlohmann::json& actual);
}
