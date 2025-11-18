#pragma once

#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>
#include <iterator>

template <class Iterator>
class IteratorRange {
public:
    IteratorRange(Iterator begin, Iterator end) : begin_(begin), end_(end) {
    }

    Iterator begin() const {  // NOLINT
        return begin_;
    }

    Iterator end() const {  // NOLINT
        return end_;
    }

private:
    Iterator begin_, end_;
};

template <typename T>
class RangeIterator {
public:
    RangeIterator(T current, T end) : current_(current), end_(end), step_(1) {
    }
    RangeIterator(T current, T end, T step) : current_(current), end_(end), step_(step) {
    }
    bool operator!=(const RangeIterator& other) const {
        return current_ != other.current_;
    }
    RangeIterator& operator++() {
        for (T i = 0; i < step_; ++i) {
            ++current_;
            if (current_ == end_) {
                break;
            }
        }
        return *this;
    }
    T operator*() const {
        return current_;
    }

private:
    T current_;
    T end_;
    T step_;
};

template <typename T>
IteratorRange<RangeIterator<T>> Range(T end) {
    return IteratorRange(RangeIterator<T>(0, end), RangeIterator<T>(end, end));
}

template <typename T>
IteratorRange<RangeIterator<T>> Range(T begin, T end) {
    return IteratorRange(RangeIterator<T>(begin, end), RangeIterator<T>(end, end));
}

template <typename T>
IteratorRange<RangeIterator<T>> Range(T begin, T end, T step) {
    return IteratorRange(RangeIterator<T>(begin, end, step), RangeIterator<T>(end, end, step));
}

template <typename F, typename S>
class ZipIterator {
public:
    ZipIterator(const ZipIterator& other) : current_(other.current_) {
    }

    ZipIterator(F current_first, S current_second) : current_(current_first, current_second) {
    }
    bool operator!=(const ZipIterator& other) const {
        return (current_.first != other.current_.first) &&
               (current_.second != other.current_.second);
    }
    ZipIterator& operator++() {
        ++current_.first;
        ++current_.second;
        return *this;
    }

    auto operator*() const {
        return std::make_pair(*current_.first, *current_.second);
    }

private:
    std::pair<F, S> current_;
};

template <typename F, typename S>
auto Zip(F&& f, S&& s) {
    return IteratorRange(ZipIterator(f.begin(), s.begin()), ZipIterator(f.end(), s.end()));
}

template <typename T>
class SubSeqIterator {
public:
    SubSeqIterator(const SubSeqIterator& other) : current_(other.current_), end_(other.end_) {
    }

    SubSeqIterator(T current, T end) : current_(current), end_(end) {
    }
    bool operator!=(const SubSeqIterator& other) const {
        return (current_ != other.current_);
    }
    SubSeqIterator& operator++() {
        T new_current = current_;
        ++new_current;
        while (new_current != end_ && *new_current != *current_) {
            ++new_current;
        }
        current_ = new_current;
        return *this;
    }
    auto operator*() const {
        return *current_;
    }

private:
    T current_;
    T end_;
};

template <typename T>
class GroupIterator {
public:
    GroupIterator(const GroupIterator& other)
        : begin_(other.begin_), current_(other.current_), end_(other.end_) {
    }

    GroupIterator(T begin, T end) : begin_(begin), current_(begin), end_(end) {
    }
    bool operator!=(const GroupIterator& other) const {
        return (current_ != other.current_);
    }
    GroupIterator& operator++() {
        ++current_;
        while (current_ != end_) {
            T prev = begin_;
            while (prev != current_) {
                if (*prev == *current_) {
                    break;
                }
                ++prev;
            }
            if (prev == current_) {
                break;
            }
            ++current_;
        }
        return *this;
    }
    auto operator*() const {
        return IteratorRange<SubSeqIterator<T>>(SubSeqIterator<T>(current_, end_),
                                                SubSeqIterator<T>(end_, end_));
    }

private:
    T begin_;
    T current_;
    T end_;
};

template <typename F>
auto Group(F&& f) {
    return IteratorRange(GroupIterator(f.begin(), f.end()), GroupIterator(f.end(), f.end()));
}
