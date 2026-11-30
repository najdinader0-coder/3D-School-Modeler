#include <iostream>
#include <set>
#include <string>

#include "schoolc/automaton.hpp"
#include "schoolc/compiler.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

// True if the JSON object has exactly these keys (the schema forbids extras).
static bool keysAre(const json& j, const std::set<std::string>& expected) {
    if (!j.is_object()) return false;
    std::set<std::string> actual;
    for (auto it = j.begin(); it != j.end(); ++it) actual.insert(it.key());
    return actual == expected;
}

static const std::set<std::string> TOP_KEYS = {"success", "school",      "tokens", "parseTree",
                                               "automata", "translation", "errors"};

static const char* SAMPLE = R"(SCHOOL MySchool {
    SIZE 30 20;

    CLASSROOM C101 AT 1 1 SIZE 8 6 HEIGHT 3;
    CLASSROOM C102 AT 10 1 SIZE 8 6 HEIGHT 3;
    LIBRARY MainLibrary AT 20 1 SIZE 8 6 HEIGHT 3;
    HALLWAY MainHall AT 1 8 SIZE 27 3 HEIGHT 3;
    LAB ScienceLab AT 1 12 SIZE 10 7 HEIGHT 3;
    OFFICE Principal AT 13 12 SIZE 7 7 HEIGHT 3;

    DOOR C101 SOUTH;
    DOOR C102 SOUTH;
    DOOR MainLibrary SOUTH;
    DOOR ScienceLab NORTH;
    WINDOW C101 NORTH;
    WINDOW MainLibrary EAST;
})";

static void checkFailureShape(const json& out, const std::string& stage) {
    CHECK(keysAre(out, TOP_KEYS));
    CHECK(out["success"] == false);
    CHECK(out["school"].is_null());
    CHECK(out["translation"].is_null());
    CHECK(out["tokens"].is_array() && !out["tokens"].empty());
    CHECK(out["tokens"].back()["type"] == "EOF");
    CHECK(out["automata"].is_array() && out["automata"].size() == 2);
    CHECK(out["errors"].is_array() && out["errors"].size() >= 1);
    if (!out["errors"].empty()) {
        CHECK(keysAre(out["errors"][0], {"stage", "code", "message", "line", "column"}));
        CHECK(out["errors"][0]["stage"] == stage);
    }
}

int main() {
    AutomatonRegistry registry;
    registerDefaultAutomata(registry);

    // The sample of SCHOOLLANG.md compiles successfully
    {
        json out = compileSource(SAMPLE, registry);
        CHECK(keysAre(out, TOP_KEYS));
        CHECK(out["success"] == true);
        CHECK(out["errors"].is_array() && out["errors"].empty());

        const json& school = out["school"];
        CHECK(keysAre(school, {"name", "width", "depth", "rooms", "openings"}));
        CHECK(school["name"] == "MySchool");
        CHECK(school["width"] == 30 && school["depth"] == 20);
        CHECK(school["rooms"].size() == 6);
        CHECK(school["openings"].size() == 6);
        CHECK(keysAre(school["rooms"][0], {"id", "type", "x", "z", "width", "depth", "height"}));
        CHECK(school["rooms"][0]["id"] == "C101" && school["rooms"][0]["type"] == "classroom");
        CHECK(school["rooms"][0]["x"] == 1 && school["rooms"][0]["z"] == 1);
        CHECK(school["rooms"][0]["width"] == 8 && school["rooms"][0]["depth"] == 6 &&
              school["rooms"][0]["height"] == 3);
        CHECK(keysAre(school["openings"][0], {"type", "roomId", "side"}));
        CHECK(school["openings"][0]["type"] == "door" && school["openings"][0]["side"] == "SOUTH");

        const json& tokens = out["tokens"];
        CHECK(tokens.is_array() && tokens.size() > 10);
        CHECK(keysAre(tokens[0], {"type", "lexeme", "line", "column"}));
        CHECK(tokens[0]["type"] == "KEYWORD" && tokens[0]["lexeme"] == "SCHOOL");
        CHECK(tokens[0]["line"] == 1 && tokens[0]["column"] == 1);
        CHECK(tokens.back()["type"] == "EOF" && tokens.back()["lexeme"] == "");

        CHECK(out["parseTree"]["label"] == "Program");
        CHECK(out["parseTree"]["children"].is_array());

        CHECK(out["automata"].size() == 2);
        CHECK(keysAre(out["automata"][0], {"id", "name", "states", "alphabet", "startState",
                                           "acceptStates", "transitions"}));
        CHECK(keysAre(out["automata"][0]["transitions"][0], {"from", "symbol", "to"}));

        CHECK(keysAre(out["translation"], {"language", "engine", "code"}));
        CHECK(out["translation"]["language"] == "python");
        CHECK(out["translation"]["engine"] == "ursina");
        CHECK(out["translation"]["code"].is_string() &&
              !out["translation"]["code"].get<std::string>().empty());

        CHECK(json::parse(out.dump()) == out);
    }

    {
        json out = compileSource("SCHOOL S { SIZE -1 5; }", registry);
        checkFailureShape(out, "lexical");
        CHECK(out["parseTree"].is_null());
    }

    {
        json out = compileSource("SCHOOL S { SIZE 5 5; }", registry);
        checkFailureShape(out, "syntax");
        CHECK(out["parseTree"].is_null());
    }

    {
        json out = compileSource(
            "SCHOOL S {\n SIZE 10 10;\n CLASSROOM A AT 0 0 SIZE 4 4 HEIGHT 3;\n"
            " CLASSROOM B AT 2 2 SIZE 4 4 HEIGHT 3;\n}",
            registry);
        checkFailureShape(out, "semantic");
        CHECK(out["parseTree"]["label"] == "Program");
        CHECK(out["errors"][0]["code"] == "ROOM_OVERLAP");
        CHECK(out["errors"][0]["line"] == 4 && out["errors"][0]["column"] == 2);
    }

    {
        AutomatonRegistry empty;
        json out = compileSource(SAMPLE, empty);
        CHECK(out["success"] == true);
        CHECK(out["automata"].is_array() && out["automata"].empty());
    }

    {
        json e = errorToJson({Stage::Semantic, "X", "no location", 0, 0});
        CHECK(e["line"].is_null() && e["column"].is_null());
    }

    if (failures == 0) std::cout << "All compile tests passed.\n";
    return failures == 0 ? 0 : 1;
}