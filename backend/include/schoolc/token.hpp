
#pragma once

#include <string>

namespace schoolc {

enum class TokenType { Keyword, Identifier, Integer, LBrace, RBrace, Semicolon, EndOfFile };

struct Token {
    TokenType type;
    std::string lexeme;
    int line;     
    int column;   
};

 inline const char* tokenTypeName(TokenType t) {
    switch (t) {
        case TokenType::Keyword: return "KEYWORD";
        case TokenType::Identifier: return "IDENTIFIER";
        case TokenType::Integer: return "INTEGER";
        case TokenType::LBrace: return "LBRACE";
        case TokenType::RBrace: return "RBRACE";
        case TokenType::Semicolon: return "SEMICOLON";
        case TokenType::EndOfFile: return "EOF";
    }
    return "EOF";
}

inline bool isReservedWord(const std::string& s) {
    static const char* const words[] = {
        "SCHOOL", "SIZE",  "AT",   "HEIGHT", "CLASSROOM", "LIBRARY", "LAB",  "OFFICE",
        "HALLWAY", "DOOR", "WINDOW", "NORTH", "SOUTH",     "EAST",    "WEST"};
    for (const char* w : words)
        if (s == w) return true;
    return false;
}

}  