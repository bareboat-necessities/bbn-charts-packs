#pragma once
#include <filesystem>
#include <string>

namespace bbnpack {
// Scan one split exchange set without extracting it or publishing chart text.
std::string encReview(const std::filesystem::path& file);
}
