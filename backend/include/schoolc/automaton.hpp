// automaton.hpp
// Explicit finite-automaton structures and the automaton registry
// (an array of structures with insert / delete / search by unique ID),
// as required by the course assignment and API_CONTRACT.md.
#pragma once

#include <string>
#include <vector>

namespace schoolc {

struct Transition {
    std::string from;
    std::string symbol;  // single character, or a class: LETTER, DIGIT, NONZERO_DIGIT
    std::string to;
};

// Field names match the "automaton" definition in shared/school-model.schema.json.
struct Automaton {
    std::string id;
    std::string name;
    std::vector<std::string> states;
    std::vector<std::string> alphabet;
    std::string startState;
    std::vector<std::string> acceptStates;
    std::vector<Transition> transitions;
};

// True if the character c belongs to the symbol (class or literal character).
bool symbolMatches(const std::string& symbol, char c);

// Next state from `state` on character c, or "" if there is no transition.
std::string nextState(const Automaton& a, const std::string& state, char c);

// Runs the DFA over the whole input; true if it ends in an accepting state.
bool accepts(const Automaton& a, const std::string& input);

// Returns "" if the automaton is valid, otherwise a description of the problem.
std::string validateAutomaton(const Automaton& a);

enum class RegistryResult { Ok, DuplicateId, NotFound, Full, Invalid };

class AutomatonRegistry {
public:
    static constexpr int MAX_AUTOMATA = 32;

    // Adds a copy of `a`. Rejects invalid automata and duplicate IDs.
    RegistryResult insertAutomaton(const Automaton& a, std::string* error = nullptr);

    // Removes the automaton with this ID and shifts later entries left.
    RegistryResult deleteAutomatonById(const std::string& id);

    // Returns a pointer to the automaton, or nullptr if the ID is unknown.
    const Automaton* findAutomatonById(const std::string& id) const;

    int size() const { return count_; }
    const Automaton& at(int index) const { return automata_[index]; }

private:
    Automaton automata_[MAX_AUTOMATA];  // the array of structures
    int count_ = 0;
};

// Automata from GRAMMAR.md.
Automaton makeIdentifierDfa();
Automaton makeIntegerDfa();
void registerDefaultAutomata(AutomatonRegistry& registry);

}  // namespace schoolc