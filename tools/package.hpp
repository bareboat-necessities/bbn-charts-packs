#pragma once
#include <string_view>
#include <cstdint>
#include <filesystem>
#include <nlohmann/json.hpp>

namespace bbnpack {
nlohmann::json package(const std::filesystem::path& root,nlohmann::json meta,
                       const std::filesystem::path& output,int level=9,
                       std::uint64_t limit=1800ULL<<20);
bool portable(std::string_view path);
}
