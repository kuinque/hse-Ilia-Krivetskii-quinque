#include "cow_vector.h"

COWVector::COWVector() : state_(new State()) {
}

COWVector::~COWVector() {
    state_->Delete();
}

COWVector::COWVector(const COWVector& other) : state_(other.state_) {
    state_->Add();
}

COWVector& COWVector::operator=(const COWVector& other) {
    state_->Delete();
    state_ = other.state_;
    state_->Add();
    return *this;
}

size_t COWVector::Size() const {
    return state_->v.size();
}

void COWVector::Resize(size_t size) {
    MakeCopy();
    state_->v.resize(size);
}

const std::string& COWVector::Get(size_t at) {
    return state_->v[at];
}

const std::string& COWVector::Back() {
    return state_->v.back();
}

void COWVector::PushBack(const std::string& value) {
    MakeCopy();
    state_->v.push_back(value);
}

void COWVector::Set(size_t at, const std::string& value) {
    MakeCopy();
    state_->v[at] = value;
}

void COWVector::MakeCopy() {
    if (!state_->OnlyOne()) {
        state_->Delete();
        state_ = new State(state_);

    }
}
