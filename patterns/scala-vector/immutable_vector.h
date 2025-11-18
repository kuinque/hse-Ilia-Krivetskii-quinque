#pragma once

#include <memory>
#include <array>

template <class T>
class ImmutableVector {
public:
    ImmutableVector() : root_(std::make_shared<Node>()), sz_(0) {
    }

    explicit ImmutableVector(size_t count, const T& value = T()) : ImmutableVector() {
        for (size_t i = 0; i < count; ++i) {
            *this = PushBack(value);
        }
    }

    template <typename Iterator>
    ImmutableVector(Iterator first, Iterator last) : ImmutableVector() {
        for (Iterator it = first; it != last; ++it) {
            *this = PushBack(*it);
        }
    }

    ImmutableVector(std::initializer_list<T> l) : ImmutableVector(l.begin(), l.end()) {
    }

    ImmutableVector Set(size_t index, const T& value) const {
        auto tmp = ChangeNode(root_, index, value);
        return ImmutableVector(tmp, sz_);
    }

    const T& Get(size_t index) const {
        // static T dummy_value;
        // return dummy_value;
        return GetVal(root_, index);
    }

    ImmutableVector PushBack(const T& value) const {
        auto rt = ChangeNode(root_, sz_, value);
        return ImmutableVector(rt, sz_ + 1);
    }

    ImmutableVector PopBack() const {
        return ImmutableVector(root_, sz_ - 1);
    }

    size_t Size() const {
        return sz_;
    }

private:
    constexpr static int kBucket = 32;
    constexpr static int kDepth = 6;
    struct Node {
        std::array<std::shared_ptr<Node>, kBucket> kids;
        std::array<T, kBucket> vals;

        Node() : kids(), vals() {
        }
    };

    ImmutableVector(std::shared_ptr<Node> root, size_t sz) : root_(root), sz_(sz) {
    }

    std::shared_ptr<Node> ChangeNode(std::shared_ptr<Node> node, size_t idx, const T& val,
                                     int depth = 0) const {
        auto tmp = std::make_shared<Node>(*node);
        if (depth == kDepth) {
            tmp->vals[(kBucket - 1) & idx] = val;
            return tmp;
        }
        size_t idx_kid = (kBucket - 1) & (idx >> ((kDepth - depth) * 5));
        if (!tmp->kids[idx_kid]) {
            tmp->kids[idx_kid] = std::make_shared<Node>();
        }
        tmp->kids[idx_kid] = ChangeNode(tmp->kids[idx_kid], idx, val, depth + 1);

        return tmp;
    }

    const T& GetVal(std::shared_ptr<Node> node, size_t idx, int depth = 0) const {
        if (depth == kDepth) {
            return node->vals[(kBucket - 1) & idx];
        }
        size_t idx_kid = (kBucket - 1) & (idx >> ((kDepth - depth) * 5));
        return GetVal(node->kids[idx_kid], idx, depth + 1);
    }

    std::shared_ptr<Node> root_;
    size_t sz_;
};
