#pragma once

#include <string>
#include <exception>

// Should not allow reuse and yell under sanitizers.
// Fix the interface and implementation.
// AwesomeCallback should add "awesomeness".

class OneTimeCallback {
public:
    OneTimeCallback(const std::string* s);
    virtual ~OneTimeCallback() {
        if (s_ != nullptr) {
            delete s_;
        }
    }
    // virtual const std::string& operator()() & = 0;
    // virtual const std::string& operator()() const& = 0;
    // virtual const std::string& operator()() && = 0;
    virtual const std::string& operator()() const&& = 0;

protected:
    const std::string* s_;
};

// Implement ctor, operator(), maybe something else...
class AwesomeCallback : public OneTimeCallback {
public:
    AwesomeCallback(const std::string& s);
    virtual ~AwesomeCallback() = default;
    // const std::string& operator()() & override;
    // const std::string& operator()() const& override;
    // const std::string& operator()() && override;
    const std::string& operator()() const&& override;

private:
    mutable bool used_;
};
