#pragma once

#include <cstring>
#include <string>

class StringView {
public:
    StringView(const std::string& s, size_t begin_pos = 0, size_t size = std::string::npos)
        : begin_(s.begin().base() + begin_pos), size_(std::min(s.size() - begin_pos, size)) {
    }

    StringView(const char* s) : begin_(s), size_(strlen(s)) {
    }

    StringView(const char* begin, size_t size) : begin_(begin), size_(size) {
    }

    const char& operator[](size_t pos) const {
        return *(begin_ + pos);
    }

    size_t Size() const {
        return size_;
    }

private:
    const char* begin_;
    size_t size_;
};
