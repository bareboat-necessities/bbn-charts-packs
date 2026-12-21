#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace bbnpack {
const std::filesystem::path& root();
std::string sha256(const std::filesystem::path& file);
void fetch(const std::string& url,const std::filesystem::path& file,std::uint64_t limit=64ULL<<20);
void run(const std::vector<std::string>& args,const std::filesystem::path& log={});
std::string capture(const std::vector<std::string>& args);
}
