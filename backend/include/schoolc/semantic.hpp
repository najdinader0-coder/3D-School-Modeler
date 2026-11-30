// semantic.hpp
#pragma once

#include <vector>

#include "schoolc/ast.hpp"
#include "schoolc/error.hpp"
#include "schoolc/model.hpp"

namespace schoolc {

struct SemanticResult {
    bool success = false;
    School school;                    
    std::vector<CompileError> errors;  
};

SemanticResult analyze(const SchoolAst& ast);

}  