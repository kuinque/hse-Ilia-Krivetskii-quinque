#pragma once

#include <string>

// Should not allow reuse and yell under sanitizers.
// Fix the interface and implementation.
// AwesomeCallback should add "awesomeness".

class OneTimeCallback {
public:
    OneTimeCallback(const std::string* s);
    virtual ~OneTimeCallback();
    virtual const std::string& operator()() const&& = 0;

protected:
    virtual bool IsMoved() const = 0;
    const std::string* s_;
};

// Implement ctor, operator(), maybe something else...
class AwesomeCallback : public OneTimeCallback {
public:
    AwesomeCallback(const std::string& s);
    virtual ~AwesomeCallback() = default;
    const std::string& operator()() const&& override;

private:
    bool IsMoved() const override;
    mutable bool used_;
};
