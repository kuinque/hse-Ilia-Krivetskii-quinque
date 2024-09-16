#include "harakiri.h"

OneTimeCallback::OneTimeCallback(const std::string& s) : s_(s) {
}

OneTimeCallback::OneTimeCallback(const std::string&& s) : s_(std::move(s)) {
}

AwesomeCallback::~AwesomeCallback() {
    delete this;
}

AwesomeCallback::AwesomeCallback(const std::string& s)
    : OneTimeCallback(s + "awesomeness"), used_(false) {
}

AwesomeCallback::AwesomeCallback(const std::string&& s)
    : OneTimeCallback(std::move(s) + "awesomeness"), used_(false) {
}

std::string AwesomeCallback::operator()() const&& {
    if (used_) {
        throw std::exception();
    }
    used_ = true;
    std::string s(std::move(s_));
    // this->~AwesomeCallback();
    return s;
}
