#include "schoolc/api.hpp"

#include "schoolc/compiler.hpp"

namespace schoolc {

namespace {

ApiResponse jsonResponse(int status, const json& body) {
    return {status, body.dump(-1, ' ', false, json::error_handler_t::replace)};
}


ApiResponse errorResponse(int status, const std::string& message) {
    return jsonResponse(status, json{{"error", message}});
}

bool readString(const json& obj, const char* key, std::string& out, std::string& error) {
    auto it = obj.find(key);
    if (it == obj.end() || !it->is_string()) {
        error = std::string("Field '") + key + "' must be a string.";
        return false;
    }
    out = it->get<std::string>();
    return true;
}

bool readStringArray(const json& obj, const char* key, std::vector<std::string>& out,
                     std::string& error) {
    auto it = obj.find(key);
    if (it == obj.end() || !it->is_array()) {
        error = std::string("Field '") + key + "' must be an array of strings.";
        return false;
    }
    for (const json& element : *it) {
        if (!element.is_string()) {
            error = std::string("Field '") + key + "' must contain only strings.";
            return false;
        }
        out.push_back(element.get<std::string>());
    }
    return true;
}


bool automatonFromJson(const json& j, Automaton& a, std::string& error) {
    if (!j.is_object()) {
        error = "Request body must be a JSON object.";
        return false;
    }
    if (!readString(j, "id", a.id, error)) return false;
    if (!readString(j, "name", a.name, error)) return false;
    if (!readStringArray(j, "states", a.states, error)) return false;
    if (!readStringArray(j, "alphabet", a.alphabet, error)) return false;
    if (!readString(j, "startState", a.startState, error)) return false;
    if (!readStringArray(j, "acceptStates", a.acceptStates, error)) return false;

    auto it = j.find("transitions");
    if (it == j.end() || !it->is_array()) {
        error = "Field 'transitions' must be an array.";
        return false;
    }
    for (const json& t : *it) {
        if (!t.is_object()) {
            error = "Each transition must be an object with from, symbol and to.";
            return false;
        }
        Transition tr;
        if (!readString(t, "from", tr.from, error)) return false;
        if (!readString(t, "symbol", tr.symbol, error)) return false;
        if (!readString(t, "to", tr.to, error)) return false;
        a.transitions.push_back(tr);
    }
    return true;
}

} 

Api::Api() { registerDefaultAutomata(registry_); }

ApiResponse Api::compile(const std::string& requestBody) {
    json request = json::parse(requestBody, nullptr, false);
    if (request.is_discarded()) return errorResponse(400, "Request body is not valid JSON.");
    if (!request.is_object() || !request.contains("source"))
        return errorResponse(400, "Request body must be an object with a 'source' string.");
    if (!request["source"].is_string()) return errorResponse(400, "'source' must be a string.");

    std::lock_guard<std::mutex> lock(mutex_);
    return jsonResponse(200, compileSource(request["source"].get<std::string>(), registry_));
}

ApiResponse Api::listAutomata() {
    std::lock_guard<std::mutex> lock(mutex_);
    return jsonResponse(200, json{{"automata", automataToJson(registry_)}});
}

ApiResponse Api::getAutomaton(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    const Automaton* a = registry_.findAutomatonById(id);
    if (a == nullptr) return errorResponse(404, "Automaton '" + id + "' not found.");
    return jsonResponse(200, json{{"automaton", automatonToJson(*a)}});
}

ApiResponse Api::addAutomaton(const std::string& requestBody) {
    json request = json::parse(requestBody, nullptr, false);
    if (request.is_discarded()) return errorResponse(400, "Request body is not valid JSON.");

    Automaton a;
    std::string error;
    if (!automatonFromJson(request, a, error)) return errorResponse(400, error);

    std::lock_guard<std::mutex> lock(mutex_);
    switch (registry_.insertAutomaton(a, &error)) {
        case RegistryResult::Ok:
            return jsonResponse(201, json{{"automaton", automatonToJson(a)}});
        case RegistryResult::DuplicateId:
        case RegistryResult::Full:
            return errorResponse(409, error);
        case RegistryResult::Invalid:
            return errorResponse(400, error);
        case RegistryResult::NotFound:
            break;
    }
    return errorResponse(500, "Unexpected registry result.");
}

ApiResponse Api::deleteAutomaton(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (registry_.deleteAutomatonById(id) == RegistryResult::NotFound)
        return errorResponse(404, "Automaton '" + id + "' not found.");
    return {204, ""};
}

}  