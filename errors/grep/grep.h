#pragma once

#include <algorithm>
#include <exception>
#include <optional>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <functional>
#include <string_view>
#include "utf8.h"
#include "utf8/checked.h"

using std::optional;

struct GrepOptions {
    optional<size_t> look_ahead_length;
    size_t max_matches_per_line;

    GrepOptions() {
        max_matches_per_line = 10;
    }

    GrepOptions(size_t look_ahead_length) : GrepOptions() {
        this->look_ahead_length = look_ahead_length;
    }

    GrepOptions(optional<size_t> look_ahead_length, size_t max_matches_per_line) {
        this->look_ahead_length = look_ahead_length;
        this->max_matches_per_line = max_matches_per_line;
    }
};

namespace fs = std::filesystem;

template <class Visitor>
void Grep(const std::string& path, const std::string& pattern, Visitor visitor,
          const GrepOptions& options) {
    try {
        fs::path pth(path);
        if (fs::is_symlink(pth) || !(fs::is_directory(pth) || !fs::is_other(pth))) {
            return;
        }
        if (fs::is_directory(pth)) {
            try {
                for (const auto& entry : fs::recursive_directory_iterator(pth)) {
                    Grep(entry.path().c_str(), pattern, visitor, options);
                }
            } catch (const fs::filesystem_error& ex) {
                visitor.OnError(ex.what());
            }
        }
        std::ifstream input(path);
        if (!input) {
            visitor.OnError("sosal");
            return;
        }

        size_t line_count = 0;
        std::string line;
        while (std::getline(input, line)) {
            ++line_count;
            auto last = line.begin();
            for (size_t count = 0; count < options.max_matches_per_line; ++count) {
                last = std::search(last, line.end(),
                                   std::boyer_moore_searcher(pattern.begin(), pattern.end()));
                if (last == line.end()) {
                    break;
                }
                if (utf8::find_invalid(line.begin(), line.end()) != line.end()) {
                    visitor.OnError("hueta\n");
                    return;
                }

                size_t pos = utf8::distance(line.begin(), last);
                size_t pattern_sz = utf8::distance(pattern.begin(), pattern.end());
                if (!options.look_ahead_length.has_value()) {
                    visitor.OnMatch(path, line_count, pos + 1, std::nullopt);
                } else {
                    auto beg = line.begin();
                    utf8::advance(beg, pos + pattern_sz, line.end());
                    auto it = beg;
                    for (size_t i = 0; i < options.look_ahead_length.value() && (it != line.end());
                         ++i) {
                        utf8::next(it, line.end());
                    }
                    std::string after_match(beg, it);
                    visitor.OnMatch(path, line_count, pos + 1, after_match);
                }
                utf8::next(last, line.end());
            }
        }
    } catch (const std::exception& ex) {
        visitor.OnError(ex.what());
    }
}
