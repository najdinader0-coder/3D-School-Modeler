#include "schoolc/lexer.hpp"

#include <algorithm>
#include <cctype>

#include "schoolc/automaton.hpp"

namespace schoolc {

namespace {

bool isAccepting(const Automaton& dfa, const std::string& state) {
    return std::find(dfa.acceptStates.begin(), dfa.acceptStates.end(), state) !=
           dfa.acceptStates.end();
}


size_t longestMatch(const Automaton& dfa, const std::string& src, size_t pos) {
    std::string state = dfa.startState;
    size_t best = 0;
    for (size_t i = pos; i < src.size(); ++i) {
        state = nextState(dfa, state, src[i]);
        if (state.empty()) break;
        if (isAccepting(dfa, state)) best = i - pos + 1;
    }
    return best;
}

bool isAsciiLetter(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool isAsciiDigit(char c) { return c >= '0' && c <= '9'; }

const size_t MAX_INTEGER_DIGITS = 9;

}  
LexResult tokenize(const std::string& source) {
    static const Automaton identDfa = makeIdentifierDfa();
    static const Automaton intDfa = makeIntegerDfa();

    LexResult result;
    size_t i = 0;
    int line = 1, col = 1;

    auto advance = [&](size_t n) {
        for (size_t k = 0; k < n && i < source.size(); ++k) {
            if (source[i] == '\n') {
                ++line;
                col = 1;
            } else {
                ++col;
            }
            ++i;
        }
    };
    auto addError = [&](const std::string& code, const std::string& msg, int l, int c) {
        result.errors.push_back({Stage::Lexical, code, msg, l, c});
    };

    while (i < source.size()) {
        char c = source[i];

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            advance(1);
            continue;
        }

        if (c == '/' && i + 1 < source.size() && source[i + 1] == '/') {
            while (i < source.size() && source[i] != '\n') advance(1);
            continue;
        }

        const int startLine = line, startCol = col;

        if (isAsciiLetter(c)) {
            size_t len = longestMatch(identDfa, source, i);
            std::string lexeme = source.substr(i, len);
            TokenType type = isReservedWord(lexeme) ? TokenType::Keyword : TokenType::Identifier;
            result.tokens.push_back({type, lexeme, startLine, startCol});
            advance(len);
            continue;
        }

       
        if (isAsciiDigit(c)) {
            size_t len = longestMatch(intDfa, source, i);
            std::string lexeme = source.substr(i, len);

            if (lexeme == "0" && i + 1 < source.size() && isAsciiDigit(source[i + 1])) {
                size_t run = 1;
                while (i + run < source.size() && isAsciiDigit(source[i + run])) ++run;
                addError("LEADING_ZERO",
                         "Integer literals cannot have leading zeros: '" + source.substr(i, run) + "'.",
                         startLine, startCol);
                advance(run);
                continue;
            }
            if (lexeme.size() > MAX_INTEGER_DIGITS) {
                addError("INTEGER_TOO_LARGE",
                         "Integer literal '" + lexeme + "' is too large (maximum 9 digits).",
                         startLine, startCol);
                advance(len);
                continue;
            }
            result.tokens.push_back({TokenType::Integer, lexeme, startLine, startCol});
            advance(len);
            continue;
        }

        if (c == '{' || c == '}' || c == ';') {
            TokenType type = c == '{' ? TokenType::LBrace
                             : c == '}' ? TokenType::RBrace
                                        : TokenType::Semicolon;
            result.tokens.push_back({type, std::string(1, c), startLine, startCol});
            advance(1);
            continue;
        }

        size_t n = 1;
        std::string shown;
        unsigned char uc = static_cast<unsigned char>(c);
        if (uc >= 0x80) {
            // Skip the continuation bytes of a multi-byte UTF-8 character.
            while (i + n < source.size() &&
                   (static_cast<unsigned char>(source[i + n]) & 0xC0) == 0x80)
                ++n;
            shown = "non-ASCII character";
        } else if (std::isprint(uc)) {
            shown = std::string("'") + c + "'";
        } else {
            shown = "control character";
        }
        addError("UNEXPECTED_CHARACTER", "Unexpected character " + shown + ".", startLine, startCol);
        advance(n);
    }

    result.tokens.push_back({TokenType::EndOfFile, "", line, col});
    return result;
}

}  