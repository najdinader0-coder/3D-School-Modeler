
#pragma once

#include <string>

namespace schoolc {

enum class Stage { Lexical, Syntax, Semantic, Translation };

inline const char* stageName(Stage s) {
    switch (s) {
        case Stage::Lexical: return "lexical";
        case Stage::Syntax: return "syntax";
        case Stage::Semantic: return "semantic";
        case Stage::Translation: return "translation";
    }
    return "lexical";
}

struct CompileError {
    Stage stage;
    std::string code;
    std::string message;
    int line;    
    int column; 
};

}  