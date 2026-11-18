// lexer.hpp
// Lexical analyzer: SchoolLang source text -> tokens (+ lexical errors).
#pragma once

#include <string>
#include <vector>

#include "schoolc/error.hpp"
#include "schoolc/token.hpp"

namespace schoolc {

struct LexResult {
    std::vector<Token> tokens;         // always ends with an EOF token
    std::vector<CompileError> errors;  // lexical errors, in source order
};

LexResult tokenize(const std::string& source);

}  // namespace schoolc