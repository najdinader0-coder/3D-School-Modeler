#include "schoolc/compiler.hpp"

#include "schoolc/lexer.hpp"
#include "schoolc/parser.hpp"
#include "schoolc/semantic.hpp"
#include "schoolc/translator.hpp"

namespace schoolc {

namespace {

json errorsToJson(const std::vector<CompileError>& errors) {
    json list = json::array();
    for (const CompileError& e : errors) list.push_back(errorToJson(e));
    return list;
}

}  

json compileSource(const std::string& source, const AutomatonRegistry& registry) {
    json out;
    out["success"] = false;
    out["school"] = nullptr;
    out["tokens"] = json::array();
    out["parseTree"] = nullptr;
    out["automata"] = automataToJson(registry);
    out["translation"] = nullptr;
    out["errors"] = json::array();

    LexResult lexed = tokenize(source);
    for (const Token& t : lexed.tokens) out["tokens"].push_back(tokenToJson(t));
    if (!lexed.errors.empty()) {
        out["errors"] = errorsToJson(lexed.errors);
        return out;
    }

    ParseResult parsed = parse(lexed.tokens);
    if (!parsed.success) {
        out["errors"] = errorsToJson(parsed.errors);
        return out;
    }
    out["parseTree"] = parseNodeToJson(parsed.tree);

    SemanticResult checked = analyze(parsed.ast);
    if (!checked.success) {
        out["errors"] = errorsToJson(checked.errors);
        return out;
    }

    out["school"] = schoolToJson(checked.school);
    out["translation"] = {{"language", "python"},
                          {"engine", "ursina"},
                          {"code", generatePythonCode(checked.school)}};
    out["success"] = true;
    return out;
}

}  