// Copyright (c) 2026 Mikhail Grushinskiy
// Compare the production writer at fixed levels. Measure each run in its own
// Linux process so that inherited allocator state cannot bias the RSS samples.
#include "common.hpp"
#include "digest.hpp"
#include "package.hpp"
#include <zstd.h>
#include <sys/resource.h>
#include <sys/utsname.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace {
using Clock = std::chrono::steady_clock;
namespace fs = std::filesystem;
using nlohmann::json;
constexpr std::array levels{6, 9, 12, 15, 19};

struct Scratch {
    fs::path path;
    Scratch() {
        auto name = (fs::temp_directory_path() / "bbn-benchmark-XXXXXX").string();
        if (!mkdtemp(name.data())) throw std::runtime_error("Cannot create benchmark scratch directory");
        path = name;
    }
    ~Scratch() {
        std::error_code ignored;
        fs::remove_all(path, ignored);
    }
};

void decode(const fs::path& directory, const json& manifest) {
    std::unique_ptr<ZSTD_DCtx, decltype(&ZSTD_freeDCtx)> decoder(ZSTD_createDCtx(), ZSTD_freeDCtx);
    if (!decoder || ZSTD_isError(ZSTD_DCtx_setParameter(decoder.get(), ZSTD_d_windowLogMax, 25)))
        throw std::runtime_error("Cannot initialize bounded decoder");
    bbnpack::Digest digest;
    std::array<char, 256 * 1024> source, sink;
    std::size_t more = 1;
    for (const auto& volume : manifest.at("volumes")) {
        const auto path = directory / volume.at("name").get<std::string>();
        std::ifstream stream(path, std::ios::binary);
        while (stream) {
            stream.read(source.data(), source.size());
            ZSTD_inBuffer input{source.data(), static_cast<std::size_t>(stream.gcount()), 0};
            while (input.pos < input.size) {
                if (!more) throw std::runtime_error("Trailing bytes after the pack frame");
                ZSTD_outBuffer output{sink.data(), sink.size(), 0};
                more = ZSTD_decompressStream(decoder.get(), &output, &input);
                if (ZSTD_isError(more)) throw std::runtime_error(ZSTD_getErrorName(more));
                digest.add(sink.data(), output.pos);
            }
        }
        if (!stream.eof() || stream.bad()) throw std::runtime_error("Cannot read " + path.string());
    }
    if (more || digest.finish() != manifest.at("content_sha256").get<std::string>())
        throw std::runtime_error("Pack round trip failed");
}

double seconds(Clock::duration elapsed) {
    return std::round(std::chrono::duration<double>(elapsed).count() * 1000) / 1000;
}

json measure(const fs::path& root, int level) {
    Scratch scratch;
    utsname platform{};
    if (uname(&platform)) throw std::runtime_error("Cannot identify benchmark host");
    const auto start = Clock::now();
    const auto manifest = bbnpack::package(root, {{"id","compression-sample"}, {"type","sample"}},
                                           scratch.path, level);
    const auto written = Clock::now();
    decode(scratch.path, manifest);
    const auto finished = Clock::now();
    rusage usage{};
    if (getrusage(RUSAGE_SELF, &usage)) throw std::runtime_error("Cannot read benchmark resource usage");
    return {{"level", level}, {"platform", std::string(platform.sysname) + "-" + platform.release},
            {"cpu", std::string(platform.machine)}, {"input_bytes", manifest.at("installed_size")},
            {"compressed_bytes", manifest.at("compressed_size")}, {"compress_s", seconds(written-start)},
            {"decode_hash_s", seconds(finished-written)}, {"peak_kib", usage.ru_maxrss}};
}
} // namespace

int benchmark(int argc, char** argv) {
    if (argc == 3) {
        for (auto level : levels)
            bbnpack::run({argv[0], "benchmark", argv[2], "--level", std::to_string(level)});
        return 0;
    }
    if (argc != 5 || std::string_view(argv[3]) != "--level")
        throw std::invalid_argument("Usage: bbn-pack benchmark ROOT [--level N]");
    const std::string_view text = argv[4];
    int level{};
    const auto [ptr, error] = std::from_chars(text.data(), text.data()+text.size(), level);
    if (error != std::errc{} || ptr != text.data()+text.size() ||
        std::ranges::find(levels, level) == levels.end())
        throw std::invalid_argument("Choose a benchmark level from 6, 9, 12, 15, 19");
    std::cout << measure(argv[2], level).dump() << '\n';
    return 0;
}
