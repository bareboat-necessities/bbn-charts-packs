// Copyright (c) 2026 Mikhail Grushinskiy
#include "coverage.hpp"
#include <fstream>
#include <iostream>
#include <map>

int main(int argc, char** argv) try {
    std::map<std::string, std::string> args;
    for (int i = 1; i < argc; i += 2) {
        if (i+1 >= argc || !args.emplace(argv[i], argv[i+1]).second)
            throw std::runtime_error("Missing or duplicate option");
    }
    for (auto& [arg, value] : args)
        if (arg != "--collection" && arg != "--source" && arg != "--active" &&
            arg != "--prepared" && arg != "--output") throw std::runtime_error("Unknown option " + arg);
    auto result = bbnpack::plan(args.at("--collection"), args.at("--source"), args["--active"]);
    if (args.contains("--prepared"))
        bbnpack::verifyCoverage(result, nlohmann::json::parse(std::ifstream(args.at("--prepared"))));
    std::ofstream output(args.at("--output"));
    output << result << '\n';
    output.close();
    if (!output) throw std::runtime_error("Cannot write coverage plan");
    result.erase("inventory");
    result.erase("packs");
    std::cout << result << '\n';
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
