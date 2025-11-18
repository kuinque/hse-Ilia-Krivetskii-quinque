#include <parser.h>
#include <memory>
#include "error.h"
#include "object.h"
#include "tokenizer.h"

std::shared_ptr<Object> Read(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("sosal");
    }
    Token token = tokenizer->GetToken();
    tokenizer->Next();
    if (token == Token{DotToken()}) {
        return std::make_shared<Symbol>(".");
    }

    if (token == Token{BracketToken::OPEN}) {
        auto obj = ReadList(tokenizer);
        if (tokenizer->IsEnd()) {
            throw SyntaxError("sosal");
        }
        token = tokenizer->GetToken();
        if (token != Token{BracketToken::CLOSE}) {
            throw SyntaxError("sosal");
        }
        tokenizer->Next();
        return obj;
    }
    if (token == Token{BracketToken::CLOSE}) {
        return ReadList(tokenizer);
    }
    if (ConstantToken* tmp = std::get_if<ConstantToken>(&token)) {
        return std::make_shared<Number>(tmp->value);
    }
    if (SymbolToken* tmp = std::get_if<SymbolToken>(&token)) {
        return std::make_shared<Symbol>(tmp->name);
    }
    if (BooleanToken* tmp = std::get_if<BooleanToken>(&token)) {
        return std::make_shared<Boolean>(tmp->flag);
    }
    if (token == Token{DotToken()}) {
        return std::make_shared<Symbol>(".");
    }
    if (token == Token{QuoteToken()}) {
        return std::make_shared<Cell>(std::make_shared<Symbol>("quote"),
                                      std::make_shared<Cell>(Read(tokenizer), nullptr));
    }
    throw SyntaxError("sosal");
}

std::shared_ptr<Object> ReadList(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("sosal");
    }

    Token token = tokenizer->GetToken();
    if (token == Token{BracketToken::CLOSE}) {
        return nullptr;
    }

    std::shared_ptr<Object> first = Read(tokenizer);
    token = tokenizer->GetToken();
    if (token == Token{DotToken()}) {
        tokenizer->Next();
        return std::make_shared<Cell>(first, Read(tokenizer));
    }
    return std::make_shared<Cell>(first, ReadList(tokenizer));
}
