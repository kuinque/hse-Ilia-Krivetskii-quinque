#include <tokenizer.h>
#include <algorithm>
#include <cctype>
#include <string>
#include "error.h"

SymbolToken::SymbolToken(std::string&& nname) : name(std::move(nname)) {
}

bool SymbolToken::operator==(const SymbolToken& other) const {
    return name == other.name;
}

bool QuoteToken::operator==(const QuoteToken&) const {
    return true;
}

bool DotToken::operator==(const DotToken&) const {
    return true;
}

ConstantToken::ConstantToken(int vvalue) : value(vvalue) {
}

BooleanToken::BooleanToken(bool fflag) : flag(fflag) {
}

bool ConstantToken::operator==(const ConstantToken& other) const {
    return value == other.value;
}

bool BooleanToken::operator==(const BooleanToken& other) const {
    return flag == other.flag;
}

bool EmptyToken::operator==(const EmptyToken&) const {
    return true;
}

Tokenizer::Tokenizer(std::istream* in) : input_(in), current_(EmptyToken()), is_end_(false) {
    Next();
}

Tokenizer::Tokenizer(Token current) : input_(), current_(current), is_end_(true) {
}

bool Tokenizer::IsEnd() {
    return is_end_;
}

bool Tokenizer::IsEOF() {
    return input_->peek() == EOF;
}

static bool CheckSymbolBegin(char c) {
    if ('a' <= c && c <= 'z') {
        return true;
    }
    if ('A' <= c && c <= 'Z') {
        return true;
    }
    std::string correct = "<=>*/#";
    if (correct.find(c) != std::string::npos) {
        return true;
    }
    return false;
}

static bool CheckSymbolEnd(char c) {
    if ('a' <= c && c <= 'z') {
        return true;
    }
    if ('A' <= c && c <= 'Z') {
        return true;
    }
    if ('0' <= c && c <= '9') {
        return true;
    }
    std::string correct = "<=>*/#?!-";
    if (correct.find(c) != std::string::npos) {
        return true;
    }
    return false;
}

static bool CheckIfSkip(char c) {
    std::string correct = " \n";
    if (correct.find(c) != std::string::npos) {
        return true;
    }
    return false;
}

void Tokenizer::Next() {
    char c = ' ';
    while (!IsEOF() && CheckIfSkip(c)) {
        input_->get(c);
    }
    if (IsEOF() && CheckIfSkip(c)) {
        is_end_ = true;
        return;
    }
    if (c == '\'') {
        current_ = QuoteToken();
        return;
    }
    if (c == '.') {
        current_ = DotToken();
        return;
    }
    if (c == '(') {
        current_ = BracketToken::OPEN;
        return;
    }
    if (c == ')') {
        current_ = BracketToken::CLOSE;
        return;
    }
    // Для була возможно верну
    // if (char k = '\0'; c == '#' && input_->get(k)) {
    //     if (k == 't') {
    //         current_ = BooleanToken(true);
    //         return;
    //     }
    //     if (k == 'f') {
    //         current_ = BooleanToken(false);
    //         return;
    //     }
    //     input_->unget();
    // }
    if (c == '-' || c == '+') {
        if (IsEOF()) {
            std::string s;
            s += c;
            current_ = SymbolToken(std::move(s));
            return;
        }
        char k;
        input_->get(k);
        if (!std::isdigit(k)) {
            input_->unget();
            std::string s;
            s += c;
            current_ = SymbolToken(std::move(s));
            return;
        }
        if (std::isdigit(k)) {
            int num = 0;
            while (true) {
                num *= 10;
                num += k - '0';
                if (IsEOF()) {
                    break;
                }
                input_->get(k);
                if (!std::isdigit(k)) {
                    input_->unget();
                    break;
                }
            }
            if (c == '-') {
                num *= -1;
            }
            current_ = ConstantToken(num);
            return;
        }
    }
    if (std::isdigit(c)) {
        int num = 0;
        while (true) {
            num *= 10;
            num += c - '0';
            if (IsEOF()) {
                break;
            }
            input_->get(c);
            if (!std::isdigit(c)) {
                input_->unget();
                break;
            }
        }
        if (c == '-') {
            num *= -1;
        }
        current_ = ConstantToken(num);
        return;
    }
    if (CheckSymbolBegin(c)) {
        std::string cur_string;
        cur_string += c;
        while (true) {
            if (IsEOF()) {
                break;
            }
            input_->get(c);
            if (CheckSymbolEnd(c)) {
                cur_string += c;
                if (cur_string == "#t") {
                    current_ = BooleanToken(true);
                    return;
                }
                if (cur_string == "#f") {
                    current_ = BooleanToken(false);
                    return;
                }
                continue;
            }
            input_->unget();
            break;
        }

        current_ = SymbolToken(std::move(cur_string));
        return;
    }
    throw SyntaxError("sosi");
}

Token Tokenizer::GetToken() {
    return current_;
}
