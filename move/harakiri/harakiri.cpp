#include "harakiri.h"

OneTimeCallback::OneTimeCallback(const std::string& s) : s_(s) {
}

OneTimeCallback::OneTimeCallback(const std::string&& s) : s_(std::move(s)) {
}

AwesomeCallback::AwesomeCallback(const std::string& s)
    : OneTimeCallback(s + "awesomeness"), used_(false) {
}

AwesomeCallback::AwesomeCallback(const std::string&& s)
    : OneTimeCallback(std::move(s) + "awesomeness"), used_(false) {
}

const std::string& AwesomeCallback::operator()() const&& {
    if (used_) {
        throw std::exception();
    }
    used_ = true;
    return std::move(s_);
}
