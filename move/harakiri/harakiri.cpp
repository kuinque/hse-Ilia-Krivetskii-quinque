#include "harakiri.h"

OneTimeCallback::OneTimeCallback(const std::string* s) : s_(s) {
}

OneTimeCallback::~OneTimeCallback() {
    if (!IsMoved()) {
        delete s_;
    }
}

AwesomeCallback::AwesomeCallback(const std::string& s)
    : OneTimeCallback(new std::string(s + "awesomeness")), used_(false) {
}

const std::string& AwesomeCallback::operator()() const&& {
    if (IsMoved()) {
        throw std::exception();
    }
    used_ = true;
    return std::move(*s_);
}

bool AwesomeCallback::IsMoved() const {
    return used_;
}
