#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace bbnpack {
const std::filesystem::path& root();
std::string sha256(const std::filesystem::path& file);
// NOAA can transiently return 404 while replacing its rolling catalogues.
inline constexpr std::string_view noaaBase = "https://www.charts.noaa.gov/ENCs/";
inline bool retryHttp(std::string_view url, long code) {
    if (code == 404 && url.starts_with(noaaBase)) {
        const auto name = url.substr(noaaBase.size());
        return name == "ENCProdCat.xml" || name == "ENCProdCat_19115.xml";
    }
    return code < 400 || code >= 500 || code == 408 || code == 429;
}
void fetch(const std::string& url,const std::filesystem::path& file,std::uint64_t limit=64ULL<<20);
void run(const std::vector<std::string>& args,const std::filesystem::path& log={});
std::string capture(const std::vector<std::string>& args);
}
