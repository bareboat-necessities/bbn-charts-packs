// Copyright (c) 2026 Mikhail Grushinskiy
#pragma once
#include <filesystem>
#include <string>
#include <string_view>
namespace bbnpack {
bool hasSnapshots(std::string_view id);
// An empty pack directory selects the ordinary prepared source cache.
void snapshots(const std::filesystem::path& binary, const std::string& id,
               const std::filesystem::path& cache, const std::filesystem::path& packs,
               const std::filesystem::path& report);
}
