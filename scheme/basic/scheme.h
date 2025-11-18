#pragma once

#include <string>
#include "object.h"

class Interpreter {
public:
    std::string Run(const std::string&);

private:
    std::shared_ptr<AST> tree_;
};
