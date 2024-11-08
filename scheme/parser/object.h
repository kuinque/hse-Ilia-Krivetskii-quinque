#pragma once

#include <memory>
#include <string>

class Object : public std::enable_shared_from_this<Object> {
public:
    virtual ~Object() = default;
};

class Number : public Object {
public:
    Number(Number* other) : val_(other->val_) {
    }
    Number(int val) : val_(val) {
    }
    int GetValue() const {
        return val_;
    }

private:
    int val_;
};

class Symbol : public Object {
public:
    Symbol(Symbol* other) : str_(other->str_) {
    }
    Symbol(const std::string& str) : str_(str) {
    }
    const std::string& GetName() const {
        return str_;
    }

private:
    std::string str_;
};

class Boolean : public Object {
public:
    Boolean(Boolean* other) : flag_(other->flag_) {
    }
    Boolean(bool flag) : flag_(flag) {
    }
    bool GetName() const {
        return flag_;
    }

private:
    bool flag_;
};

class Cell : public Object {
public:
    Cell() : first_(nullptr), second_(nullptr) {
    }
    Cell(Cell* other) : first_(other->first_), second_(other->second_) {
    }
    Cell(std::shared_ptr<Object> first, std::shared_ptr<Object> second)
        : first_(first), second_(second) {
    }

    std::shared_ptr<Object> GetFirst() const {
        return first_;
    }
    std::shared_ptr<Object> GetSecond() const {
        return second_;
    }

private:
    std::shared_ptr<Object> first_;
    std::shared_ptr<Object> second_;
};

///////////////////////////////////////////////////////////////////////////////

// Runtime type checking and conversion.
// This can be helpful: https://en.cppreference.com/w/cpp/memory/shared_ptr/pointer_cast

template <class T>
std::shared_ptr<T> As(const std::shared_ptr<Object>& obj) {
    return std::dynamic_pointer_cast<T>(obj);
}

template <class T>
bool Is(const std::shared_ptr<Object>& obj) {
    auto tmp = std::dynamic_pointer_cast<T>(obj);
    if (tmp == nullptr) {
        return false;
    }
    return true;
}
