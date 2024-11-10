#include "error.h"
#include "parser.h"
#include "tokenizer.h"
#include "object.h"

#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <sstream>

std::vector<std::shared_ptr<Object>> AsVector(std::shared_ptr<Object> base) {
    std::vector<std::shared_ptr<Object>> ls;
    if (base == nullptr) {
        return ls;
    }
    if (!Is<Cell>(base)) {
        ls.push_back(base);
        return ls;
    }
    while (true) {
        if (As<Cell>(base)->GetFirst() == nullptr) {
            throw RuntimeError("hueta polnaya");
        }
        ls.push_back(As<Cell>(base)->GetFirst());
        if (As<Cell>(base)->GetSecond() == nullptr) {
            break;
        }
        if (!Is<Cell>(As<Cell>(base)->GetSecond())) {
            ls.push_back(As<Cell>(base)->GetSecond());
            break;
        }
        base = As<Cell>(base)->GetSecond();
    }
    return ls;
}

std::shared_ptr<Object> IsBoolean::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST>) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    if (Is<Cell>(base)) {
        if (As<Cell>(base)->GetSecond() != nullptr) {
            throw RuntimeError("IsBoolean");
        }
        return std::make_shared<Boolean>(Is<Boolean>(As<Cell>(base)->GetFirst()));
    }
    return std::make_shared<Boolean>(Is<Boolean>(base));
}

std::shared_ptr<Object> Not::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST>) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    if (Is<Cell>(base)) {
        if (As<Cell>(base)->GetSecond() != nullptr) {
            throw RuntimeError("IsBoolean");
        }
        if (Is<Boolean>(As<Cell>(base)->GetFirst())) {
            return std::make_shared<Boolean>(!As<Boolean>(As<Cell>(base)->GetFirst())->GetFlag());
        }
        return std::make_shared<Boolean>(false);
    }
    if (Is<Boolean>(base)) {
        return std::make_shared<Boolean>(!As<Boolean>(base)->GetFlag());
    }
    return std::make_shared<Boolean>(false);
}

std::shared_ptr<Object> And::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    auto ls = AsVector(base);
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (Is<Boolean>(i) && !As<Boolean>(i)->GetFlag()) {
            return i;
        }
    }
    return ls.back();
}

std::shared_ptr<Object> Or::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(false);
    }
    auto ls = AsVector(base);
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (Is<Boolean>(i) && As<Boolean>(i)->GetFlag()) {
            return i;
        }
    }
    return ls.back();
}

std::shared_ptr<Object> Quote::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Symbol>("");
    }
    if (!Is<Cell>(base)) {
        return std::make_shared<Symbol>(base->Serialize());
    }
    std::string ans;
    if (As<Cell>(base)->GetFirst() == nullptr) {
        return std::make_shared<Symbol>("()");
    }
    if (Is<Cell>(As<Cell>(base)->GetFirst())) {
        ans += "(";
    }
    if (As<Cell>(base)->GetFirst()) {
        ans += Apply(As<Cell>(base)->GetFirst(), tree)->Serialize();
    }
    if (As<Cell>(base)->GetSecond()) {
        if (Is<Cell>(As<Cell>(base)->GetSecond())) {
            ans += " ";
        }
        if (!Is<Cell>(As<Cell>(base)->GetSecond())) {
            ans += " . ";
        }
        ans += Apply(As<Cell>(base)->GetSecond(), tree)->Serialize();
    }
    if (Is<Cell>(As<Cell>(base)->GetFirst())) {
        ans += ")";
    }

    return std::make_shared<Symbol>(ans);
}

std::shared_ptr<Object> LessEqual::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    auto ls = AsVector(base);
    auto lst = ls[0]->Eval(tree);
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        if (As<Number>(lst)->GetValue() > As<Number>(i)->GetValue()) {
            return std::make_shared<Boolean>(false);
        }
        lst = i;
    }
    return std::make_shared<Boolean>(true);
}

std::shared_ptr<Object> Less::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    auto ls = AsVector(base);
    auto lst = ls[0]->Eval(tree);
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        if (As<Number>(lst)->GetValue() >= As<Number>(i)->GetValue()) {
            return std::make_shared<Boolean>(false);
        }
        lst = i;
    }
    return std::make_shared<Boolean>(true);
}

std::shared_ptr<Object> Equal::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    auto ls = AsVector(base);
    auto lst = ls[0]->Eval(tree);
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        if (As<Number>(lst)->GetValue() != As<Number>(i)->GetValue()) {
            return std::make_shared<Boolean>(false);
        }
        lst = i;
    }
    return std::make_shared<Boolean>(true);
}

std::shared_ptr<Object> Greater::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    auto ls = AsVector(base);
    auto lst = ls[0]->Eval(tree);
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        if (As<Number>(lst)->GetValue() <= As<Number>(i)->GetValue()) {
            return std::make_shared<Boolean>(false);
        }
        lst = i;
    }
    return std::make_shared<Boolean>(true);
}

std::shared_ptr<Object> GreaterEqual::Apply(std::shared_ptr<Object> base,
                                            std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    auto ls = AsVector(base);
    auto lst = ls[0]->Eval(tree);
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        if (As<Number>(lst)->GetValue() < As<Number>(i)->GetValue()) {
            return std::make_shared<Boolean>(false);
        }
        lst = i;
    }
    return std::make_shared<Boolean>(true);
}

std::shared_ptr<Object> IsNumber::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST>) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    if (Is<Cell>(base)) {
        if (As<Cell>(base)->GetSecond() != nullptr) {
            throw RuntimeError("IsNumber");
        }
        return std::make_shared<Boolean>(Is<Number>(As<Cell>(base)->GetFirst()));
    }
    return std::make_shared<Boolean>(Is<Number>(base));
}

std::shared_ptr<Object> Plus::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Number>(0);
    }
    auto ls = AsVector(base);
    int ans = 0;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        ans += As<Number>(i)->GetValue();
    }
    return std::make_shared<Number>(ans);
}

std::shared_ptr<Object> Minus::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Minus empty");
    }
    auto ls = AsVector(base);
    auto tmp = ls[0]->Eval(tree);
    if (!Is<Number>(tmp)) {
        throw RuntimeError("Not number");
    }
    int ans = As<Number>(tmp)->GetValue();
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        ans -= As<Number>(i)->GetValue();
    }
    return std::make_shared<Number>(ans);
}

std::shared_ptr<Object> Mult::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        return std::make_shared<Number>(1);
    }
    auto ls = AsVector(base);
    int ans = 1;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        ans *= As<Number>(i)->GetValue();
    }
    return std::make_shared<Number>(ans);
}

std::shared_ptr<Object> Div::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Minus empty");
    }
    auto ls = AsVector(base);
    auto tmp = ls[0]->Eval(tree);
    if (!Is<Number>(tmp)) {
        throw RuntimeError("Not number");
    }
    int ans = As<Number>(tmp)->GetValue();
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        ans /= As<Number>(i)->GetValue();
    }
    return std::make_shared<Number>(ans);
}

std::shared_ptr<Object> Min::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Minus empty");
    }
    auto ls = AsVector(base);
    auto tmp = ls[0]->Eval(tree);
    if (!Is<Number>(tmp)) {
        throw RuntimeError("Not number");
    }
    int ans = As<Number>(tmp)->GetValue();
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        ans = std::min(ans, As<Number>(i)->GetValue());
    }
    return std::make_shared<Number>(ans);
}

std::shared_ptr<Object> Max::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Minus empty");
    }
    auto ls = AsVector(base);
    auto tmp = ls[0]->Eval(tree);
    if (!Is<Number>(tmp)) {
        throw RuntimeError("Not number");
    }
    int ans = As<Number>(tmp)->GetValue();
    bool used = false;
    for (auto &i : ls) {
        i = i->Eval(tree);
        if (!Is<Number>(i)) {
            throw RuntimeError("Not number");
        }
        if (!used) {
            used = true;
            continue;
        }
        ans = std::max(ans, As<Number>(i)->GetValue());
    }
    return std::make_shared<Number>(ans);
}

std::shared_ptr<Object> Abs::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST>) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    if (Is<Cell>(base)) {
        if (As<Cell>(base)->GetSecond() != nullptr) {
            throw RuntimeError("too much for Abs");
        }
        if (!Is<Number>(As<Cell>(base)->GetFirst())) {
            throw RuntimeError("Not number");
        }
        return std::make_shared<Number>(abs(As<Number>(As<Cell>(base)->GetFirst())->GetValue()));
    }
    if (!Is<Number>(base)) {
        throw RuntimeError("Not number");
    }
    return std::make_shared<Number>(abs(As<Number>(base)->GetValue()));
}

std::shared_ptr<Object> Normalize(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (Is<Cell>(base)) {
        if (As<Cell>(base)->GetFirst() == nullptr) {
            throw RuntimeError("zaebalo");
        }
        std::stringstream input(
            Quote().Apply(As<Cell>(base)->GetFirst()->Eval(tree), tree)->Serialize());
        // throw RuntimeError(Quote().Apply(As<Cell>(base)->GetFirst()->Eval(tree),
        // tree)->Serialize());
        Tokenizer tokinizer(&input);
        base = Read(&tokinizer);
        return base;
    }
    std::stringstream input(base->Serialize());
    Tokenizer tokinizer(&input);
    base = Read(&tokinizer);
    return base;
}

std::shared_ptr<Object> IsPair::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    base = Normalize(base, tree);
    auto ls = AsVector(base);
    if (ls.size() == 2) {
        // for (auto &i : ls) {
        //     if (!Is<Number>(i)) {
        //         return std::make_shared<Boolean>(false);
        //     }
        // }
        return std::make_shared<Boolean>(true);
    }
    return std::make_shared<Boolean>(false);
}

std::shared_ptr<Object> IsNull::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    base = Normalize(base, tree);
    auto ls = AsVector(base);
    if (ls.size() == 0) {
        return std::make_shared<Boolean>(true);
    }
    return std::make_shared<Boolean>(false);
}

std::shared_ptr<Object> IsList::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    base = Normalize(base, tree);
    if (base == nullptr) {
        return std::make_shared<Boolean>(true);
    }
    while (true) {
        if (!Is<Cell>(base)) {
            return std::make_shared<Boolean>(false);
        }
        if (As<Cell>(base)->GetSecond() == nullptr) {
            return std::make_shared<Boolean>(true);
        }
        base = As<Cell>(base)->GetSecond();
    }
    return std::make_shared<Boolean>(false);
}

std::shared_ptr<Object> Cons::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST>) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    auto ls = AsVector(base);
    if (ls.size() == 2) {
        return std::make_shared<Cell>(std::make_shared<Cell>(ls[0], ls[1]), nullptr);
    }
    throw RuntimeError("Cons only for pairs");
}

std::shared_ptr<Object> Car::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    base = Normalize(base, tree);
    if (base == nullptr) {
        throw RuntimeError("Empty list for car");
    }
    if (!Is<Cell>(base)) {
        if (base == nullptr) {
            return std::make_shared<Cell>(nullptr, nullptr);
        }
        return base;
    }
    if (As<Cell>(base)->GetFirst() == nullptr) {
        return std::make_shared<Cell>(nullptr, nullptr);
    }
    return As<Cell>(base)->GetFirst();
}

std::shared_ptr<Object> Cdr::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    base = Normalize(base, tree);
    if (base == nullptr) {
        throw RuntimeError("Empty list for cdr");
    }
    if (!Is<Cell>(base)) {
        if (base == nullptr) {
            return std::make_shared<Cell>(nullptr, nullptr);
        }
        return base;
    }
    if (As<Cell>(base)->GetSecond() == nullptr) {
        return std::make_shared<Cell>(nullptr, nullptr);
    }
    if (Is<Cell>(As<Cell>(base)->GetSecond())) {
        return std::make_shared<Cell>(As<Cell>(base)->GetSecond(), nullptr);
    }
    return As<Cell>(base)->GetSecond();
}

std::shared_ptr<Object> MakeList::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST>) {
    return std::make_shared<Cell>(base, nullptr);
}

std::shared_ptr<Object> ListRef::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    auto ls = AsVector(base);
    if (ls.size() != 2) {
        throw RuntimeError("Not valid list-ref");
    }
    auto tmp = static_cast<size_t>(As<Number>(ls[1])->GetValue());
    ls = AsVector(Normalize(ls[0]->Eval(tree), tree));
    if (tmp >= ls.size()) {
        throw RuntimeError("Too big arg for list-ref");
    }
    return ls[tmp];
}

std::shared_ptr<Object> ListTail::Apply(std::shared_ptr<Object> base, std::shared_ptr<AST> tree) {
    if (base == nullptr) {
        throw RuntimeError("Empty operation");
    }
    auto ls = AsVector(base);
    if (ls.size() != 2) {
        throw RuntimeError("Not valid list-tail");
    }
    auto tmp = static_cast<size_t>(As<Number>(ls[1])->GetValue());
    base = Normalize(ls[0]->Eval(tree), tree);
    while (tmp) {
        if (!Is<Cell>(base)) {
            throw RuntimeError("Too big arg for list-tail");
        }
        base = As<Cell>(base)->GetSecond();
        tmp -= 1;
    }
    if (base == nullptr) {
        return std::make_shared<Cell>(nullptr, nullptr);
    }
    return std::make_shared<Cell>(base, nullptr);
}
