// Copyright (c) 2026 Mikhail Grushinskiy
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
nlohmann::json packageForRelease(const std::filesystem::path& root, const nlohmann::json& meta,
                                 const std::filesystem::path& output,
                                 std::uint64_t retryAt = 2'000'000'000ULL);
}
