
#pragma once

#include <vector>

#include "schoolc/ast.hpp"
#include "schoolc/error.hpp"
#include "schoolc/token.hpp"

namespace schoolc {

struct ParseResult {
    bool success = false;
    SchoolAst ast;                     
    ParseNode tree;                   
    std::vector<CompileError> errors; 
};

ParseResult parse(const std::vector<Token>& tokens);

} 