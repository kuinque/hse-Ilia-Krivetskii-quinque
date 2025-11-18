#include <memory>
#include <sstream>
#include "scheme.h"
#include "error.h"
#include "object.h"
#include "tokenizer.h"
#include "parser.h"

std::string Interpreter::Run(const std::string &s) {
    std::stringstream input(s);
    Tokenizer tokinizer(&input);
    tree_ = std::make_shared<AST>();
    MakeOperations();
    std::shared_ptr<Object> base = Read(&tokinizer);
    if (base == nullptr) {
        throw RuntimeError("It Was A Good Day");
    }
    base = base->Eval(tree_);
    return base->Serialize();
}
