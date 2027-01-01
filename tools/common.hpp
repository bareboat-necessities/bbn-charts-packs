// Copyright (c) 2026 Mikhail Grushinskiy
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
// Version of the manifests, release tags and public catalogue. Chartplotter
// reads only the version it was built for, so change both together.
inline constexpr int packVersion = 5;
inline constexpr std::string_view catalogueTag = "catalog-v5";
// CACHE_VERSION of the compiler that generator.sha pins.
inline constexpr std::string_view meshFormat = "enc-pages-18";
inline constexpr std::string_view iwlsStations="https://api-iwls.dfo-mpo.gc.ca/api/v1/stations?time-series-code=wlp";
inline constexpr std::string_view iwlsNoticeHash="909a9631b21f7f83c4472acdedb84a415815daa47d57b3bf33357df656e684a2";
inline const std::filesystem::path& iwlsNoticePath() {
    static const auto path=root()/"docs/CHS-NOTICE.txt";
    if (sha256(path)!=iwlsNoticeHash) throw std::runtime_error("Changed CHS attribution");
    return path;
}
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
void fetch(const std::string& url,const std::filesystem::path& file,std::uint64_t limit=64ULL<<20,const std::string& encoding={});
void run(const std::vector<std::string>& args,const std::filesystem::path& log={});
int measureChild(int argc,char** argv);
void runTimed(const std::vector<std::string>& args,const std::filesystem::path& log,
              const std::filesystem::path& metrics);
std::string capture(const std::vector<std::string>& args);
}
