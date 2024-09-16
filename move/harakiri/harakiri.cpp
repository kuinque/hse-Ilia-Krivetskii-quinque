#include "harakiri.h"

OneTimeCallback::OneTimeCallback(const std::string& s) : s_(s) {
}

OneTimeCallback::OneTimeCallback(const std::string&& s) : s_(std::move(s)) {
}

AwesomeCallback::~AwesomeCallback() {
}

AwesomeCallback::AwesomeCallback(const std::string& s)
    : OneTimeCallback(s + "awesomeness") {
}

AwesomeCallback::AwesomeCallback(const std::string&& s)
    : OneTimeCallback(std::move(s) + "awesomeness") {
}

std::string AwesomeCallback::operator()() const&& {
    std::string s(std::move(s_));
    delete this;
    return s;
}
