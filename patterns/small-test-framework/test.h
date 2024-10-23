#pragma once

#include <algorithm>
#include <exception>
#include <functional>
#include <map>
#include <memory>
#include <vector>
#include <stdexcept>

class AbstractTest {
public:
    virtual void SetUp() = 0;
    virtual void TearDown() = 0;
    virtual void Run() = 0;
    virtual ~AbstractTest() {
    }
};

class FullMatch {
public:
    explicit FullMatch(const std::string& name) : name_(name) {
    }

    bool operator()(const std::string& test_name) const {
        return test_name == name_;
    }

private:
    std::string name_;
};

class Substr {
public:
    explicit Substr(const std::string& substr) : substring_(substr) {
    }

    bool operator()(const std::string& test_name) const {
        return test_name.find(substring_) != std::string::npos;
    }

private:
    std::string substring_;
};

class TestRegistry {
public:
    template <class TestClass>
    void RegisterClass(const std::string& class_name) {
        auto p_test = []() { return std::make_unique<TestClass>(); };
        tests_[class_name] = p_test;
    }

    std::unique_ptr<AbstractTest> CreateTest(const std::string& class_name) {
        if (tests_.find(class_name) != tests_.end()) {
            return tests_[class_name]();
        }
        throw std::out_of_range("hui");
    }

    void RunTest(const std::string& test_name) {
        std::unique_ptr<AbstractTest> tmp = tests_[test_name]();
        tmp->SetUp();
        try {
            tmp->Run();
            tmp->TearDown();
        } catch (...) {
            tmp->TearDown();
            throw;
        }
    }

    template <class Predicate>
    std::vector<std::string> ShowTests(Predicate callback) const {
        std::vector<std::string> ans;
        for (auto i : tests_) {
            if (callback(i.first)) {
                ans.push_back(i.first);
            }
        }
        return ans;
    }

    std::vector<std::string> ShowAllTests() const {
        std::vector<std::string> ans;
        for (auto i : tests_) {
            ans.push_back(i.first);
        }
        return ans;
    }

    template <class Predicate>
    void RunTests(Predicate callback) {
        for (auto i : tests_) {
            if (callback(i.first)) {
                RunTest(i.first);
            }
        }
    }

    void Clear() {
        tests_.clear();
    }

    static TestRegistry& Instance() {
        static TestRegistry instance;
        return instance;
    }

    TestRegistry(const TestRegistry&) = delete;
    TestRegistry(TestRegistry&&) = delete;
    TestRegistry& operator=(const TestRegistry&) = delete;
    TestRegistry& operator=(TestRegistry&&) = delete;

    std::map<std::string, std::function<std::unique_ptr<AbstractTest>()>> tests_;

private:
    TestRegistry() {
    }
    ~TestRegistry() {
    }
};
