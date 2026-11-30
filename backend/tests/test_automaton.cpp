#include <iostream>
#include <string>

#include "schoolc/automaton.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static Automaton tiny(const std::string& id) {
    Automaton a;
    a.id = id;
    a.name = "Tiny " + id;
    a.states = {"s"};
    a.alphabet = {"x"};
    a.startState = "s";
    a.acceptStates = {"s"};
    return a;
}

int main() {
    AutomatonRegistry reg;
    registerDefaultAutomata(reg);
    CHECK(reg.size() == 2);

    const Automaton* ident = reg.findAutomatonById("identifier_dfa");
    const Automaton* integer = reg.findAutomatonById("integer_dfa");
    CHECK(ident != nullptr);
    CHECK(integer != nullptr);

    // Identifier DFA
    CHECK(accepts(*ident, "C101"));
    CHECK(accepts(*ident, "MainLibrary"));
    CHECK(accepts(*ident, "a_1"));
    CHECK(!accepts(*ident, ""));
    CHECK(!accepts(*ident, "1abc"));
    CHECK(!accepts(*ident, "_x"));
    CHECK(!accepts(*ident, "ab-c"));

    // Integer DFA
    CHECK(accepts(*integer, "0"));
    CHECK(accepts(*integer, "10"));
    CHECK(accepts(*integer, "305"));
    CHECK(!accepts(*integer, ""));
    CHECK(!accepts(*integer, "007"));
    CHECK(!accepts(*integer, "-1"));
    CHECK(!accepts(*integer, "1.5"));

    // Registry rules
    std::string err;
    CHECK(reg.insertAutomaton(tiny("t1"), &err) == RegistryResult::Ok);
    CHECK(reg.insertAutomaton(tiny("t1"), &err) == RegistryResult::DuplicateId);
    CHECK(reg.findAutomatonById("t1") != nullptr);
    CHECK(reg.deleteAutomatonById("t1") == RegistryResult::Ok);
    CHECK(reg.findAutomatonById("t1") == nullptr);
    CHECK(reg.deleteAutomatonById("t1") == RegistryResult::NotFound);
    CHECK(reg.findAutomatonById("identifier_dfa") != nullptr);  // shifting kept others

    // Validation
    Automaton bad = tiny("bad");
    bad.startState = "nope";
    CHECK(reg.insertAutomaton(bad, &err) == RegistryResult::Invalid);
    bad = tiny("bad2");
    bad.transitions = {{"s", "y", "s"}};  // symbol not in alphabet
    CHECK(reg.insertAutomaton(bad, &err) == RegistryResult::Invalid);

    // Capacity
    int i = 0;
    while (reg.insertAutomaton(tiny("fill" + std::to_string(i))) == RegistryResult::Ok) ++i;
    CHECK(reg.size() == AutomatonRegistry::MAX_AUTOMATA);
    CHECK(reg.insertAutomaton(tiny("overflow")) == RegistryResult::Full);

    if (failures == 0) std::cout << "All automaton tests passed.\n";
    return failures == 0 ? 0 : 1;
}