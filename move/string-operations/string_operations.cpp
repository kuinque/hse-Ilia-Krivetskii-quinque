#include "string_operations.h"

bool StartsWith(std::string_view string, std::string_view text) {
    if (text.size() > string.size()) {
        return false;
    }
    return string.substr(0, text.size()) == text;
}

bool EndsWith(std::string_view string, std::string_view text) {
    if (text.size() > string.size()) {
        return false;
    }
    return string.substr(string.size() - text.size()) == text;
}

std::string_view StripPrefix(std::string_view string, std::string_view prefix) {
    if (!StartsWith(string, prefix)) {
        return string;
    }
    return string.substr(prefix.size());
}

std::string_view StripSuffix(std::string_view string, std::string_view suffix) {
    if (!EndsWith(string, suffix)) {
        return string;
    }
    return string.substr(0, string.size() - suffix.size());
}

std::string_view ClippedSubstr(std::string_view s, size_t pos, size_t n) {
    if (s.size() - pos < n) {
        return s;
    }
    return s.substr(pos, n);
}

std::string_view StripAsciiWhitespace(std::string_view s) {
    size_t begin = 0;
    while (begin < s.size() && isspace(s[begin])) {
        ++begin;
    }
    if (begin == s.size()) {
        return s.substr(0, 0);
    }
    size_t end = s.size() - 1;
    while (isspace(s[end])) {
        --end;
    }
    return s.substr(begin, end - begin + 1);
}

std::vector<std::string_view> StrSplit(std::string_view text, std::string_view delim) {
    std::vector<std::string_view> res;
    res.reserve(text.size() / delim.size() + 1);
    size_t start = 0;
    size_t end = text.find(delim);
    while (end != std::string::npos) {
        res.push_back(text.substr(start, end - start));
        start = end + delim.size();
        end = text.find(delim, start);
    }
    res.push_back(text.substr(start));
    return res;
}

std::string ReadN(const std::string& filename, size_t n) {
    int fd = open(filename.c_str(), O_RDONLY);
    if (fd == -1) {
        return std::string();
    }
    std::string s;
    s.resize(n);
    ssize_t bts = read(fd, &s[0], n);
    if (bts == -1) {
        close(fd);
        return std::string();
    }
    close(fd);
    s.resize(bts);
    return s;
}

std::string AddSlash(std::string_view path) {
    if (path.empty() || path.back() != '/') {
        std::string s;
        s.reserve(path.size() + 1);
        s += path;
        s += '/';
        return s;
    }
    return std::string(path);
}

std::string_view RemoveSlash(std::string_view path) {
    if (path.size() > 1 && path.back() == '/') {
        return path.substr(0, path.size() - 1);
    }
    return path;
}

std::string_view Dirname(std::string_view path) {
    size_t cnt = std::count(path.begin(), path.end(), '/');
    if (cnt == 1) {
        path = path.substr(0, 1);
        return path;
    }
    size_t end = 0;
    while (cnt) {
        if (path[end] == '/') {
            --cnt;
        }
        ++end;
    }
    return path.substr(0, end - 1);
}

std::string_view Basename(std::string_view path) {
    size_t begin = path.size() - 1;
    while (path[begin] != '/') {
        --begin;
    }
    return path.substr(begin + 1);
}

std::string CollapseSlashes(std::string_view path) {
    size_t size = 0;
    for (size_t i = 0; i < path.size(); ++i) {
        if (i && path[i] == '/' && path[i - 1] == '/') {
            continue;
        }
        ++size;
    }
    std::string s;
    s.reserve(size);
    for (size_t i = 0; i < path.size(); ++i) {
        if (i && path[i] == '/' && path[i - 1] == '/') {
            continue;
        }
        s += path[i];
    }

    return s;
}

std::string StrJoin(const std::vector<std::string_view>& strings, std::string_view delimiter) {
    if (strings.empty()) {
        return std::string();
    }
    if (strings.size() == 1) {
        return std::string(strings.back());
    }
    size_t size = delimiter.size() * (strings.size() - 1);
    for (auto string : strings) {
        size += string.size();
    }
    std::string s;
    s.reserve(size);
    bool not_first = false;
    for (auto string : strings) {
        if (not_first) {
            s += delimiter;
        }
        s += string;
        not_first = true;
    }
    return s;
}
