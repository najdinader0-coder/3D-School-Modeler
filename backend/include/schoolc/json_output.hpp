// json_output.hpp

#pragma once

#include <nlohmann/json.hpp>

#include "schoolc/ast.hpp"
#include "schoolc/automaton.hpp"
#include "schoolc/error.hpp"
#include "schoolc/model.hpp"
#include "schoolc/token.hpp"

namespace schoolc {

using json = nlohmann::json;

json tokenToJson(const Token& token);
json errorToJson(const CompileError& error);  
json schoolToJson(const School& school);
json parseNodeToJson(const ParseNode& node);  
json automatonToJson(const Automaton& automaton);
json automataToJson(const AutomatonRegistry& registry);

}  