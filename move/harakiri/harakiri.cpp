#include "harakiri.h"

OneTimeCallback::OneTimeCallback(const std::string& s) : s_(s) {
}

AwesomeCallback::AwesomeCallback(const std::string& s)
    : OneTimeCallback(static_cast<std::string>(s + "awesomeness")), used_(false) {
}

const std::string& AwesomeCallback::operator()() const&& {
    if (used_) {
        throw std::exception();
    }
    used_ = true;
    return std::move(s_);
}
