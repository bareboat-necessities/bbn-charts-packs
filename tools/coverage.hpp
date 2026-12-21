#pragma once

#include <filesystem>
#include <string>
#include <nlohmann/json.hpp>

namespace bbnpack {
nlohmann::json plan(const std::string& collection, const std::filesystem::path& source,
                    const std::filesystem::path& active = {});
void verifyCoverage(const nlohmann::json& expected, const nlohmann::json& actual);
}
