#pragma once
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace bbnpack {
const std::filesystem::path& root();
std::string sha256(const std::filesystem::path& file);
// BBN publisher assent covers this exact display text. Changes require review.
inline constexpr std::string_view encOriginalTermsSha256 = "27b503af0727216809c8cc9cd73a8895073f43535f4e1bdba8b0b14c599f848f";
inline constexpr std::string_view encTerms = "https://charts.noaa.gov/ENCs/Agreement.shtml";
inline std::string reviewedEncTerms() {
    auto digest = sha256(root() / "LICENSES/NOAA-ENC.txt");
    if (digest != "3b42f5da884a8b4bd4c93b2b22a9dd93a25c8eb1feadd3d0fcc1b9347ca677ca")
        throw std::runtime_error("NOAA ENC agreement changed. Review before using publisher assent.");
    return digest;
}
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
