#include "schoolc/json_output.hpp"

namespace schoolc {

json tokenToJson(const Token& token) {
    return {{"type", tokenTypeName(token.type)},
            {"lexeme", token.lexeme},
            {"line", token.line},
            {"column", token.column}};
}

json errorToJson(const CompileError& error) {
    json j;
    j["stage"] = stageName(error.stage);
    j["code"] = error.code;
    j["message"] = error.message;
    j["line"] = error.line > 0 ? json(error.line) : json(nullptr);
    j["column"] = error.column > 0 ? json(error.column) : json(nullptr);
    return j;
}

json schoolToJson(const School& school) {
    json rooms = json::array();
    for (const Room& r : school.rooms)
        rooms.push_back({{"id", r.id},
                         {"type", r.type},
                         {"x", r.x},
                         {"z", r.z},
                         {"width", r.width},
                         {"depth", r.depth},
                         {"height", r.height}});

    json openings = json::array();
    for (const Opening& o : school.openings)
        openings.push_back({{"type", o.type}, {"roomId", o.roomId}, {"side", o.side}});

    json j;
    j["name"] = school.name;
    j["width"] = school.width;
    j["depth"] = school.depth;
    j["rooms"] = rooms;
    j["openings"] = openings;
    return j;
}

json parseNodeToJson(const ParseNode& node) {
    json j;
    j["label"] = node.label;
    if (!node.children.empty()) {
        json children = json::array();
        for (const ParseNode& child : node.children) children.push_back(parseNodeToJson(child));
        j["children"] = children;
    }
    return j;
}

json automatonToJson(const Automaton& a) {
    json transitions = json::array();
    for (const Transition& t : a.transitions)
        transitions.push_back({{"from", t.from}, {"symbol", t.symbol}, {"to", t.to}});

    json j;
    j["id"] = a.id;
    j["name"] = a.name;
    j["states"] = a.states;
    j["alphabet"] = a.alphabet;
    j["startState"] = a.startState;
    j["acceptStates"] = a.acceptStates;
    j["transitions"] = transitions;
    return j;
}

json automataToJson(const AutomatonRegistry& registry) {
    json list = json::array();
    for (int i = 0; i < registry.size(); ++i) list.push_back(automatonToJson(registry.at(i)));
    return list;
}

}  