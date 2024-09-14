#include "harakiri.h"

// Your code goes here

OneTimeCallback::OneTimeCallback(const std::string* s) : s_(s) {
}

AwesomeCallback::AwesomeCallback(const std::string& s) : OneTimeCallback(new std::string( s + "awesomeness")), used_(false) {
}

// const std::string& AwesomeCallback::operator()() & {
//     if (used_) {
//         return *s_;
//         throw std::exception();
//     }
//     used_ = true;
//     return *s_;
// }
//
// const std::string& AwesomeCallback::operator()() const& {
//     if (used_) {
//         return *s_;
//         throw std::exception();
//     }
//     return *s_;
// }
//
// const std::string& AwesomeCallback::operator()() && {
//     if (used_) {
//         return *s_;
//         throw std::exception();
//     }
//     used_ = true;
//     return *s_;
// }
//
const std::string& AwesomeCallback::operator()() const&& {
    if (used_) {
        throw std::exception();
    }
    used_ = true;
    return std::move(*s_);
}
