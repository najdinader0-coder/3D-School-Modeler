#include <iostream>
#include <string>

#include "schoolc/lexer.hpp"
#include "schoolc/parser.hpp"
#include "schoolc/semantic.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

// The sources used here are always lexically and syntactically valid.
static SemanticResult run(const std::string& source) {
    LexResult lx = tokenize(source);
    ParseResult pr = parse(lx.tokens);
    CHECK(lx.errors.empty());
    CHECK(pr.success);
    return analyze(pr.ast);
}

static bool single(const SemanticResult& r, const std::string& code, int line, int col) {
    return !r.success && r.errors.size() == 1 && r.errors[0].stage == Stage::Semantic &&
           r.errors[0].code == code && r.errors[0].line == line && r.errors[0].column == col;
}

int main() {
    // The full example from SCHOOLLANG.md
    {
        SemanticResult r = run(R"(SCHOOL MySchool {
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
})");
        CHECK(r.success);
        CHECK(r.errors.empty());
        CHECK(r.school.name == "MySchool");
        CHECK(r.school.width == 30 && r.school.depth == 20);
        CHECK(r.school.rooms.size() == 6);
        CHECK(r.school.openings.size() == 6);
        if (r.school.rooms.size() == 6) {
            CHECK(r.school.rooms[0].id == "C101" && r.school.rooms[0].type == "classroom");
            CHECK(r.school.rooms[3].type == "hallway" && r.school.rooms[3].width == 27);
        }
        if (r.school.openings.size() == 6) {
            CHECK(r.school.openings[3].type == "door" && r.school.openings[3].roomId == "ScienceLab" &&
                  r.school.openings[3].side == "NORTH");
        }
    }

    // Touching edges is allowed
    {
        SemanticResult r = run(
            "SCHOOL S {\n SIZE 10 10;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n"
            " CLASSROOM B AT 2 0 SIZE 2 2 HEIGHT 3;\n HALLWAY H AT 0 2 SIZE 4 2 HEIGHT 3;\n}");
        CHECK(r.success);
        CHECK(r.school.rooms.size() == 3);
    }

    // A room that exactly fills the school is allowed
    {
        SemanticResult r = run("SCHOOL S {\n SIZE 4 4;\n CLASSROOM A AT 0 0 SIZE 4 4 HEIGHT 3;\n}");
        CHECK(r.success);
    }

    // Overlap
    CHECK(single(run("SCHOOL S {\n SIZE 10 10;\n CLASSROOM A AT 0 0 SIZE 4 4 HEIGHT 3;\n"
                     " CLASSROOM B AT 2 2 SIZE 4 4 HEIGHT 3;\n}"),
                 "ROOM_OVERLAP", 4, 2));

    // Out of bounds
    CHECK(single(run("SCHOOL S {\n SIZE 5 5;\n CLASSROOM A AT 4 4 SIZE 2 2 HEIGHT 3;\n}"),
                 "ROOM_OUT_OF_BOUNDS", 3, 2));

    // Zero room dimension (example from GRAMMAR.md); no extra noise errors
    CHECK(single(run("SCHOOL S {\n SIZE 9 9;\n CLASSROOM A AT 1 1 SIZE 0 6 HEIGHT 3;\n}"),
                 "INVALID_ROOM_DIMENSION", 3, 2));

    // Zero school size; no bounds errors on top of it
    CHECK(single(run("SCHOOL S {\n SIZE 0 5;\n CLASSROOM A AT 0 0 SIZE 1 1 HEIGHT 3;\n}"),
                 "INVALID_SCHOOL_SIZE", 2, 2));

    // Duplicate room ID across different room types
    CHECK(single(run("SCHOOL S {\n SIZE 9 9;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n"
                     " LAB A AT 4 4 SIZE 2 2 HEIGHT 3;\n}"),
                 "DUPLICATE_ROOM_ID", 4, 6));

    // Unknown room in a DOOR
    CHECK(single(run("SCHOOL S {\n SIZE 9 9;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n"
                     " DOOR Missing NORTH;\n}"),
                 "UNKNOWN_ROOM", 4, 7));

    // Two openings on the same wall (door + window)
    CHECK(single(run("SCHOOL S {\n SIZE 9 9;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n"
                     " DOOR A NORTH;\n WINDOW A NORTH;\n}"),
                 "DUPLICATE_OPENING", 5, 2));

    // Different walls of the same room are fine
    {
        SemanticResult r = run(
            "SCHOOL S {\n SIZE 9 9;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n"
            " DOOR A NORTH;\n WINDOW A SOUTH;\n}");
        CHECK(r.success);
    }

    // Several errors are collected and sorted by position
    {
        SemanticResult r = run(
            "SCHOOL S {\n SIZE 5 5;\n CLASSROOM A AT 4 4 SIZE 2 2 HEIGHT 3;\n DOOR Z NORTH;\n}");
        CHECK(!r.success);
        CHECK(r.errors.size() == 2);
        if (r.errors.size() == 2) {
            CHECK(r.errors[0].code == "ROOM_OUT_OF_BOUNDS" && r.errors[0].line == 3);
            CHECK(r.errors[1].code == "UNKNOWN_ROOM" && r.errors[1].line == 4);
        }
        CHECK(r.school.rooms.empty());  // no renderable model on failure
    }

    if (failures == 0) std::cout << "All semantic tests passed.\n";
    return failures == 0 ? 0 : 1;
}