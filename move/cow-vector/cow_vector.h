#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

struct State {
    State() : ref_count(1), v(0) {
    }

    State(State* state) : ref_count(1), v(state->v) {
    }

    void Delete() {
        --ref_count;
        if (!ref_count) {
            delete this;
        }
    }

    void Add() {
        ++ref_count;
    }

    bool OnlyOne() {
        return ref_count == 1;
    }

    void Copy(State* state) {
        v = state->v;
    }

    int ref_count;
    std::vector<std::string> v;
};

class COWVector {
public:
    COWVector();
    ~COWVector();

    COWVector(const COWVector& other);
    COWVector& operator=(const COWVector& other);

    // Rule of 5?

    size_t Size() const;

    void Resize(size_t size);

    const std::string& Get(size_t at);
    const std::string& Back();

    void PushBack(const std::string& value);

    void Set(size_t at, const std::string& value);

private:
    void MakeCopy();

    State* state_;
};
