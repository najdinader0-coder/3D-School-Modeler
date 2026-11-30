#include <iostream>
#include <string>

#include "schoolc/api.hpp"
#include "schoolc/json_output.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static json body(const ApiResponse& r) { return json::parse(r.body, nullptr, false); }

static const char* VALID_SOURCE =
    R"({"source": "SCHOOL S { SIZE 10 10; CLASSROOM A AT 0 0 SIZE 4 4 HEIGHT 3; DOOR A SOUTH; }"})";

static const char* TINY_AUTOMATON =
    R"({"id":"tiny","name":"Tiny","states":["s"],"alphabet":["x"],"startState":"s","acceptStates":["s"],"transitions":[]})";

int main() {
    Api api;

    // POST /api/compile
    {
        ApiResponse r = api.compile(VALID_SOURCE);
        CHECK(r.status == 200);
        json j = body(r);
        CHECK(j["success"] == true);
        CHECK(j["school"]["rooms"].size() == 1);
        CHECK(j["automata"].size() == 2);

        // A rejected program is still HTTP 200, with success=false
        r = api.compile(R"({"source": "SCHOOL S { SIZE 5 5; }"})");
        CHECK(r.status == 200);
        CHECK(body(r)["success"] == false);
        CHECK(body(r)["errors"].size() == 1);

        // Invalid request envelopes are HTTP 400
        CHECK(api.compile("{not json").status == 400);
        CHECK(api.compile("").status == 400);
        CHECK(api.compile("{}").status == 400);
        CHECK(api.compile(R"({"source": 42})").status == 400);
        CHECK(api.compile(R"({"source": null})").status == 400);
        CHECK(api.compile("[]").status == 400);
        CHECK(api.compile("\"text\"").status == 400);
        CHECK(body(api.compile("{}")).contains("error"));
    }

    // GET /api/automata and /api/automata/{id}
    {
        ApiResponse r = api.listAutomata();
        CHECK(r.status == 200);
        CHECK(body(r)["automata"].size() == 2);

        r = api.getAutomaton("integer_dfa");
        CHECK(r.status == 200);
        CHECK(body(r)["automaton"]["id"] == "integer_dfa");

        r = api.getAutomaton("nope");
        CHECK(r.status == 404);
    }

    // POST /api/automata
    {
        ApiResponse r = api.addAutomaton(TINY_AUTOMATON);
        CHECK(r.status == 201);
        CHECK(body(r)["automaton"]["id"] == "tiny");
        CHECK(api.getAutomaton("tiny").status == 200);

        CHECK(api.addAutomaton(TINY_AUTOMATON).status == 409);  // duplicate ID

        // Valid JSON shape but invalid automaton (unknown start state) -> 400
        CHECK(api.addAutomaton(
                     R"({"id":"bad","name":"Bad","states":["s"],"alphabet":["x"],"startState":"zzz","acceptStates":["s"],"transitions":[]})")
                  .status == 400);
        // Transition symbol not in the alphabet -> 400
        CHECK(api.addAutomaton(
                     R"({"id":"bad2","name":"Bad","states":["s"],"alphabet":["x"],"startState":"s","acceptStates":["s"],"transitions":[{"from":"s","symbol":"y","to":"s"}]})")
                  .status == 400);
        // Wrong shapes -> 400
        CHECK(api.addAutomaton("{oops").status == 400);
        CHECK(api.addAutomaton("[]").status == 400);
        CHECK(api.addAutomaton(R"({"id":"x"})").status == 400);
        CHECK(api.addAutomaton(
                     R"({"id":"x","name":"X","states":"s","alphabet":["x"],"startState":"s","acceptStates":["s"],"transitions":[]})")
                  .status == 400);

     
        CHECK(body(api.compile(VALID_SOURCE))["automata"].size() == 3);
        CHECK(body(api.listAutomata())["automata"].size() == 3);
    }

    {
        ApiResponse r = api.deleteAutomaton("tiny");
        CHECK(r.status == 204);
        CHECK(r.body.empty());
        CHECK(api.getAutomaton("tiny").status == 404);
        CHECK(api.deleteAutomaton("tiny").status == 404);
    }

  
    {
        CHECK(api.deleteAutomaton("identifier_dfa").status == 204);
        CHECK(api.deleteAutomaton("integer_dfa").status == 204);
        ApiResponse r = api.compile(VALID_SOURCE);
        CHECK(r.status == 200);
        CHECK(body(r)["success"] == true);
        CHECK(body(r)["automata"].empty());
    }

    if (failures == 0) std::cout << "All API tests passed.\n";
    return failures == 0 ? 0 : 1;
}