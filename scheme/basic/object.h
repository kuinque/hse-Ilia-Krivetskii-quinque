#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include "error.h"

class AST;

class Object : public std::enable_shared_from_this<Object> {
public:
    virtual ~Object() = default;
    virtual std::shared_ptr<Object> Apply(std::shared_ptr<Object>, std::shared_ptr<AST>) {
        throw RuntimeError("Can't cast Apply");
    }
    virtual std::shared_ptr<Object> Eval(std::shared_ptr<AST>) {
        throw RuntimeError("Can't cast Eval");
    }
    virtual std::string Serialize() {
        throw RuntimeError("Can't cast Serialize");
    }
};

class Operation : public Object {};

inline std::unordered_map<std::string, std::shared_ptr<Operation>> operations;

// fuck fuck fuck
class AST {
public:
    std::shared_ptr<Object> Father(const std::string& s) {
        if (parent_ != nullptr) {
            return parent_->Father(s);
        }
        return nullptr;
    }

private:
    std::shared_ptr<AST> parent_;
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
    std::shared_ptr<Object> Eval(std::shared_ptr<AST>) override {
        return shared_from_this();
    }
    std::string Serialize() override {
        return std::to_string(val_);
    }

private:
    int val_;
};

class Boolean : public Object {
public:
    Boolean(Boolean* other) : flag_(other->flag_) {
    }
    Boolean(bool flag) : flag_(flag) {
    }
    bool GetFlag() const {
        return flag_;
    }
    std::shared_ptr<Object> Eval(std::shared_ptr<AST>) override {
        return shared_from_this();
    }
    std::string Serialize() override {
        return flag_ ? "#t" : "#f";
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

    std::shared_ptr<Object> Eval(std::shared_ptr<AST> tree) override {
        if (first_ == nullptr) {
            throw RuntimeError("hueta polnaya");
        }
        auto tmp = first_->Eval(tree);
        return tmp->Apply(second_, tree);
    }
    std::string Serialize() override;

private:
    std::shared_ptr<Object> first_;
    std::shared_ptr<Object> second_;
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
    std::shared_ptr<Object> Eval(std::shared_ptr<AST> tree) override {
        if (operations.find(str_) != operations.end()) {
            return operations[str_];
        }
        if (!tree) {
            throw SyntaxError("Empty AST");
        }
        throw SyntaxError("No such operation");
    }
    std::string Serialize() override {
        return str_;
    }

private:
    std::string str_;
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

///////// OPERATIONS

class Quote : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

// one exception, easier impl
inline std::string Cell::Serialize() {
    return Quote().Apply(shared_from_this(), nullptr)->Serialize();
}

class IsBoolean : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Not : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class And : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Or : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Less : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Equal : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Greater : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class IsNumber : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class LessEqual : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class GreaterEqual : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Plus : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Minus : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Mult : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Div : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Min : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Max : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Abs : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class IsPair : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class IsNull : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class IsList : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Cons : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Car : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class Cdr : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class MakeList : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class ListRef : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

class ListTail : public Operation {
public:
    std::shared_ptr<Object> Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) override;
};

inline void MakeOperations() {
    operations["boolean?"] = std::make_shared<IsBoolean>();
    operations["not"] = std::make_shared<Not>();
    operations["and"] = std::make_shared<And>();
    operations["or"] = std::make_shared<Or>();
    operations["<"] = std::make_shared<Less>();
    operations["="] = std::make_shared<Equal>();
    operations[">"] = std::make_shared<Greater>();
    operations["quote"] = std::make_shared<Quote>();
    operations["number?"] = std::make_shared<IsNumber>();
    operations["<="] = std::make_shared<LessEqual>();
    operations[">="] = std::make_shared<GreaterEqual>();
    operations["+"] = std::make_shared<Plus>();
    operations["-"] = std::make_shared<Minus>();
    operations["*"] = std::make_shared<Mult>();
    operations["/"] = std::make_shared<Div>();
    operations["min"] = std::make_shared<Min>();
    operations["max"] = std::make_shared<Max>();
    operations["abs"] = std::make_shared<Abs>();
    operations["pair?"] = std::make_shared<IsPair>();
    operations["null?"] = std::make_shared<IsNull>();
    operations["list?"] = std::make_shared<IsList>();
    operations["cons"] = std::make_shared<Cons>();
    operations["car"] = std::make_shared<Car>();
    operations["cdr"] = std::make_shared<Cdr>();
    operations["list"] = std::make_shared<MakeList>();
    operations["list-ref"] = std::make_shared<ListRef>();
    operations["list-tail"] = std::make_shared<ListTail>();
}
