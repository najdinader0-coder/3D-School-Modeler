#include <iostream>
#include <string>

#include "schoolc/lexer.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static bool tok(const Token& t, TokenType ty, const std::string& lex, int line, int col) {
    return t.type == ty && t.lexeme == lex && t.line == line && t.column == col;
}

int main() {
    // Basic program, with exact positions
    {
        LexResult r = tokenize("SCHOOL MySchool {\n    SIZE 30 20;\n}");
        CHECK(r.errors.empty());
        CHECK(r.tokens.size() == 9);
        if (r.tokens.size() == 9) {
            CHECK(tok(r.tokens[0], TokenType::Keyword, "SCHOOL", 1, 1));
            CHECK(tok(r.tokens[1], TokenType::Identifier, "MySchool", 1, 8));
            CHECK(tok(r.tokens[2], TokenType::LBrace, "{", 1, 17));
            CHECK(tok(r.tokens[3], TokenType::Keyword, "SIZE", 2, 5));
            CHECK(tok(r.tokens[4], TokenType::Integer, "30", 2, 10));
            CHECK(tok(r.tokens[5], TokenType::Integer, "20", 2, 13));
            CHECK(tok(r.tokens[6], TokenType::Semicolon, ";", 2, 15));
            CHECK(tok(r.tokens[7], TokenType::RBrace, "}", 3, 1));
            CHECK(tok(r.tokens[8], TokenType::EndOfFile, "", 3, 2));
        }
    }

    // Keywords vs identifiers (case-sensitive, maximal munch)
    {
        LexResult r = tokenize("classroom CLASSROOM SCHOOLX NORTH C101");
        CHECK(r.errors.empty());
        CHECK(r.tokens.size() == 6);
        if (r.tokens.size() == 6) {
            CHECK(r.tokens[0].type == TokenType::Identifier);
            CHECK(r.tokens[1].type == TokenType::Keyword);
            CHECK(r.tokens[2].type == TokenType::Identifier);
            CHECK(r.tokens[3].type == TokenType::Keyword);
            CHECK(r.tokens[4].type == TokenType::Identifier);
        }
    }

    // Comments
    {
        LexResult r = tokenize("// hi\nSIZE");
        CHECK(r.errors.empty());
        CHECK(r.tokens.size() == 2);
        if (r.tokens.size() == 2) CHECK(tok(r.tokens[0], TokenType::Keyword, "SIZE", 2, 1));

        r = tokenize("SIZE // no newline at end");
        CHECK(r.errors.empty());
        CHECK(r.tokens.size() == 2);
    }

    // Negative number: '-' is not a token
    {
        LexResult r = tokenize("-1");
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) {
            CHECK(r.errors[0].stage == Stage::Lexical);
            CHECK(r.errors[0].code == "UNEXPECTED_CHARACTER");
            CHECK(r.errors[0].line == 1 && r.errors[0].column == 1);
        }
        CHECK(r.tokens.size() == 2);
        if (r.tokens.size() == 2) CHECK(tok(r.tokens[0], TokenType::Integer, "1", 1, 2));
    }

    // Leading zeros
    {
        LexResult r = tokenize("007");
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) {
            CHECK(r.errors[0].code == "LEADING_ZERO");
            CHECK(r.errors[0].line == 1 && r.errors[0].column == 1);
        }
        CHECK(r.tokens.size() == 1);  // only EOF
    }

    // "0 0" is two valid integers
    {
        LexResult r = tokenize("0 0");
        CHECK(r.errors.empty());
        CHECK(r.tokens.size() == 3);
    }

    // Too-large integer
    {
        LexResult r = tokenize("99999999999");
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(r.errors[0].code == "INTEGER_TOO_LARGE");
    }

    // A single '/' is not a comment
    {
        LexResult r = tokenize("a/b");
        CHECK(r.errors.size() == 1);
        CHECK(r.tokens.size() == 3);
    }

    // Multiple errors are all reported, with correct positions
    {
        LexResult r = tokenize("x\n  y @ #");
        CHECK(r.errors.size() == 2);
        if (r.errors.size() == 2) {
            CHECK(r.errors[0].line == 2 && r.errors[0].column == 5);
            CHECK(r.errors[1].line == 2 && r.errors[1].column == 7);
        }
    }

    // Empty input
    {
        LexResult r = tokenize("");
        CHECK(r.errors.empty());
        CHECK(r.tokens.size() == 1);
        if (r.tokens.size() == 1) CHECK(tok(r.tokens[0], TokenType::EndOfFile, "", 1, 1));
    }

    if (failures == 0) std::cout << "All lexer tests passed.\n";
    return failures == 0 ? 0 : 1;
}