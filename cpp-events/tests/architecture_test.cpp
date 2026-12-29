#include <cstdlib>
#include <iostream>
#include <regex>
#include <string>

#include "include_scan.hpp"

namespace {

std::string feature_of(const std::string& path) {
    const std::regex pattern("^features/([^/]+)/");
    std::smatch match;
    return std::regex_search(path, match, pattern) ? match[1].str() : "";
}

bool passed = true;

void report(const std::string& rule, const std::string& detail) {
    std::cout << "ARCH VIOLATION [" << rule << "] " << detail << '\n';
    passed = false;
}

}  // namespace

int main(int, char** argv) {
    const std::filesystem::path root = argv[1];
    const auto includes = scan_includes(root);
    if (includes.empty()) {
        std::cout << "no includes found under " << root << '\n';
        return EXIT_FAILURE;
    }

    for (const auto& include : includes) {
        const auto feature = feature_of(include.file);
        const auto target_feature = feature_of(include.target);

        const bool isolated = !feature.empty() || include.file.starts_with("events/");
        if (isolated && !target_feature.empty() && feature != target_feature) {
            report("features-are-isolated", include.file + " includes " + include.target);
        }
        if (include.target.starts_with("legacy/") && !include.file.starts_with("legacy/") &&
            include.file != "adapter/legacy_sensor_adapter.hpp") {
            report("legacy-only-through-adapter", include.file + " includes " + include.target);
        }
        if (include.file == "events/events.hpp" && include.target != "cstdint") {
            report("events-are-plain-data", include.file + " includes " + include.target);
        }
    }

    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
