#pragma once

#include <variant>
#include <optional>
#include <istream>

struct SymbolToken {
    std::string name;

    SymbolToken(std::string&& nname);
    bool operator==(const SymbolToken& other) const;
};

struct QuoteToken {
    bool operator==(const QuoteToken&) const;
};

struct DotToken {
    bool operator==(const DotToken&) const;
};

enum class BracketToken { OPEN, CLOSE };

struct ConstantToken {
    int value;

    ConstantToken(int vvalue);
    bool operator==(const ConstantToken& other) const;
};

struct BooleanToken {
    bool flag;

    BooleanToken(bool fflag);
    bool operator==(const BooleanToken& other) const;
};

struct EmptyToken {
    bool operator==(const EmptyToken&) const;
};

using Token = std::variant<ConstantToken, BracketToken, SymbolToken, QuoteToken, DotToken,
                           BooleanToken, EmptyToken>;

class Tokenizer {
public:
    Tokenizer(std::istream* in);

    Tokenizer(Token current);

    bool IsEnd();

    void Next();

    Token GetToken();

private:
    bool IsEOF();
    std::istream* input_;
    Token current_;
    bool is_end_;
};
