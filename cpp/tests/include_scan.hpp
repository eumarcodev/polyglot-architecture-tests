#pragma once

#include <filesystem>
#include <fstream>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

struct Include {
    std::string file;    // relative to the source root
    std::string target;  // project headers relative to the root, library headers as written
};

// Resolves as the compiler does: "..." looks next to the including file and then in the include root,
// <...> looks in the include root only.
inline std::string resolve(const std::filesystem::path& root, const std::filesystem::path& folder,
                           const std::filesystem::path& target, bool quoted) {
    std::vector<std::filesystem::path> bases{root};
    if (quoted) {
        bases.insert(bases.begin(), folder);
    }
    for (const auto& base : bases) {
        const auto candidate = (base / target).lexically_normal();
        if (std::filesystem::is_regular_file(candidate)) {
            return candidate.lexically_relative(root).generic_string();
        }
    }
    return target.lexically_normal().generic_string();
}

// A textual scan: it sees every #include line, including ones inside #if blocks.
inline std::vector<Include> scan_includes(const std::filesystem::path& root) {
    namespace fs = std::filesystem;
    const std::regex directive(R"(^\s*#\s*include\s*([<"])([^>"]+)[>"])");
    const std::set<std::string> sources{".h",  ".hh",  ".hpp", ".hxx", ".ipp", ".inl",
                                        ".c",  ".cc",  ".cpp", ".cxx", ".cppm"};
    std::vector<Include> includes;

    for (const auto& entry : fs::recursive_directory_iterator(root)) {
        if (entry.is_directory()) {
            continue;
        }
        // A file the scan cannot read could hide any include.
        if (!sources.contains(entry.path().extension().string())) {
            throw std::runtime_error("unexpected file type: " + entry.path().string());
        }
        std::ifstream source(entry.path());
        for (std::string line; std::getline(source, line);) {
            std::smatch match;
            if (!std::regex_search(line, match, directive)) {
                continue;
            }
            includes.push_back({entry.path().lexically_relative(root).generic_string(),
                                resolve(root, entry.path().parent_path(), match[2].str(), match[1] == "\"")});
        }
    }
    return includes;
}
