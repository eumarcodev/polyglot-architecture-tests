#include <cstdlib>
#include <iostream>
#include <set>
#include <string>

#include "include_scan.hpp"

namespace {

const std::set<std::string> pure_headers{"algorithm", "array",  "cstdint", "map",    "optional",
                                         "string",    "utility", "variant", "vector"};

const std::set<std::string> adapter{"features/orders/infrastructure/legacy_pricing_adapter.cpp"};

// "features/orders/domain/order.hpp" -> "orders"; empty outside features/.
std::string feature_of(const std::string& path) {
    const std::regex pattern("^features/([^/]+)/");
    std::smatch match;
    return std::regex_search(path, match, pattern) ? match[1].str() : "";
}

bool report(const char* rule, const Include& include) {
    std::cout << "ARCH VIOLATION [" << rule << "] " << include.file << " includes " << include.target << '\n';
    return false;
}

}  // namespace

int main(int, char** argv) {
    const auto includes = scan_includes(argv[1]);
    bool passed = !includes.empty();

    for (const auto& include : includes) {
        const auto feature = feature_of(include.file);
        const auto target_feature = feature_of(include.target);

        if (!feature.empty() && include.file.starts_with("features/" + feature + "/domain/") &&
            !include.target.starts_with("features/" + feature + "/domain/") &&
            !pure_headers.contains(include.target)) {
            passed = report("domain-is-pure", include);
        }
        const bool isolated = !feature.empty() || include.file.starts_with("shared/");
        if (isolated && !target_feature.empty() && feature != target_feature) {
            passed = report("features-are-isolated", include);
        }
        if (include.target.starts_with("legacy/") && !include.file.starts_with("legacy/") &&
            !adapter.contains(include.file)) {
            passed = report("legacy-only-through-adapter", include);
        }
    }
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
