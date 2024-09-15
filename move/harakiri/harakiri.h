#pragma once

#include <string>

// Should not allow reuse and yell under sanitizers.
// Fix the interface and implementation.
// AwesomeCallback should add "awesomeness".

class OneTimeCallback {
public:
    OneTimeCallback(const std::string& s);
    OneTimeCallback(const std::string&& s);
    virtual ~OneTimeCallback() = default;
    virtual const std::string& operator()() const&& = 0;

protected:
    std::string s_;
};

// Implement ctor, operator(), maybe something else...
class AwesomeCallback : public OneTimeCallback {
public:
    AwesomeCallback(const std::string& s);
    AwesomeCallback(const std::string&& s);
    virtual ~AwesomeCallback() = default;
    const std::string& operator()() const&& override;

private:
    mutable bool used_;
};
