#include "schoolc/automaton.hpp"

#include <algorithm>

namespace schoolc {

namespace {

bool contains(const std::vector<std::string>& v, const std::string& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

bool hasDuplicates(const std::vector<std::string>& v) {
    for (size_t i = 0; i < v.size(); ++i)
        for (size_t j = i + 1; j < v.size(); ++j)
            if (v[i] == v[j]) return true;
    return false;
}

bool isLetter(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool isDigit(char c) { return c >= '0' && c <= '9'; }

}  // namespace

bool symbolMatches(const std::string& symbol, char c) {
    if (symbol == "LETTER") return isLetter(c);
    if (symbol == "DIGIT") return isDigit(c);
    if (symbol == "NONZERO_DIGIT") return c >= '1' && c <= '9';
    return symbol.size() == 1 && symbol[0] == c;
}

std::string nextState(const Automaton& a, const std::string& state, char c) {
    for (const Transition& t : a.transitions)
        if (t.from == state && symbolMatches(t.symbol, c)) return t.to;
    return "";
}

bool accepts(const Automaton& a, const std::string& input) {
    std::string state = a.startState;
    for (char c : input) {
        state = nextState(a, state, c);
        if (state.empty()) return false;
    }
    return contains(a.acceptStates, state);
}

std::string validateAutomaton(const Automaton& a) {
    if (a.id.empty()) return "Automaton id must not be empty.";
    if (a.name.empty()) return "Automaton name must not be empty.";
    if (a.states.empty()) return "Automaton must have at least one state.";
    if (hasDuplicates(a.states)) return "Automaton states must be unique.";
    for (const std::string& s : a.states)
        if (s.empty()) return "State names must not be empty.";
    if (a.alphabet.empty()) return "Automaton must have a non-empty alphabet.";
    if (hasDuplicates(a.alphabet)) return "Alphabet symbols must be unique.";
    for (const std::string& s : a.alphabet)
        if (s.empty()) return "Alphabet symbols must not be empty.";
    if (!contains(a.states, a.startState)) return "startState is not a known state.";
    if (a.acceptStates.empty()) return "Automaton must have at least one accept state.";
    if (hasDuplicates(a.acceptStates)) return "acceptStates must be unique.";
    for (const std::string& s : a.acceptStates)
        if (!contains(a.states, s)) return "Accept state '" + s + "' is not a known state.";
    for (size_t i = 0; i < a.transitions.size(); ++i) {
        const Transition& t = a.transitions[i];
        if (!contains(a.states, t.from)) return "Transition from unknown state '" + t.from + "'.";
        if (!contains(a.states, t.to)) return "Transition to unknown state '" + t.to + "'.";
        if (!contains(a.alphabet, t.symbol))
            return "Transition symbol '" + t.symbol + "' is not in the alphabet.";
        for (size_t j = i + 1; j < a.transitions.size(); ++j)
            if (a.transitions[j].from == t.from && a.transitions[j].symbol == t.symbol)
                return "Duplicate transition from '" + t.from + "' on '" + t.symbol + "'.";
    }
    return "";
}

RegistryResult AutomatonRegistry::insertAutomaton(const Automaton& a, std::string* error) {
    std::string problem = validateAutomaton(a);
    if (!problem.empty()) {
        if (error) *error = problem;
        return RegistryResult::Invalid;
    }
    if (findAutomatonById(a.id) != nullptr) {
        if (error) *error = "Automaton '" + a.id + "' already exists.";
        return RegistryResult::DuplicateId;
    }
    if (count_ >= MAX_AUTOMATA) {
        if (error) *error = "Automaton registry is full.";
        return RegistryResult::Full;
    }
    automata_[count_++] = a;
    return RegistryResult::Ok;
}

RegistryResult AutomatonRegistry::deleteAutomatonById(const std::string& id) {
    for (int i = 0; i < count_; ++i) {
        if (automata_[i].id == id) {
            for (int j = i; j < count_ - 1; ++j) automata_[j] = automata_[j + 1];
            automata_[count_ - 1] = Automaton{};
            --count_;
            return RegistryResult::Ok;
        }
    }
    return RegistryResult::NotFound;
}

const Automaton* AutomatonRegistry::findAutomatonById(const std::string& id) const {
    for (int i = 0; i < count_; ++i)
        if (automata_[i].id == id) return &automata_[i];
    return nullptr;
}

Automaton makeIdentifierDfa() {
    Automaton a;
    a.id = "identifier_dfa";
    a.name = "Identifier DFA";
    a.states = {"q0", "q1"};
    a.alphabet = {"LETTER", "DIGIT", "_"};
    a.startState = "q0";
    a.acceptStates = {"q1"};
    a.transitions = {
        {"q0", "LETTER", "q1"},
        {"q1", "LETTER", "q1"},
        {"q1", "DIGIT", "q1"},
        {"q1", "_", "q1"},
    };
    return a;
}

Automaton makeIntegerDfa() {
    Automaton a;
    a.id = "integer_dfa";
    a.name = "Integer DFA";
    a.states = {"q0", "q_zero", "q_num"};
    a.alphabet = {"0", "NONZERO_DIGIT", "DIGIT"};
    a.startState = "q0";
    a.acceptStates = {"q_zero", "q_num"};
    a.transitions = {
        {"q0", "0", "q_zero"},
        {"q0", "NONZERO_DIGIT", "q_num"},
        {"q_num", "DIGIT", "q_num"},
    };
    return a;
}

void registerDefaultAutomata(AutomatonRegistry& registry) {
    registry.insertAutomaton(makeIdentifierDfa());
    registry.insertAutomaton(makeIntegerDfa());
}

}  // namespace schoolc