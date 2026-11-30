#include <iostream>
#include <string>

#include "schoolc/lexer.hpp"
#include "schoolc/parser.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static ParseResult parseSource(const std::string& source) {
    LexResult lx = tokenize(source);
    return parse(lx.tokens);
}

static bool has(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

int main() {
    {
        ParseResult r = parseSource(
            "SCHOOL MySchool {\n"
            "  SIZE 30 20;\n"
            "  CLASSROOM C101 AT 1 1 SIZE 8 6 HEIGHT 3;\n"
            "  LIBRARY Lib AT 10 1 SIZE 8 6 HEIGHT 3;\n"
            "  DOOR C101 SOUTH;\n"
            "  WINDOW Lib EAST;\n"
            "}\n");
        CHECK(r.success);
        CHECK(r.errors.empty());
        CHECK(r.ast.name == "MySchool");
        CHECK(r.ast.width == 30 && r.ast.depth == 20);
        CHECK(r.ast.rooms.size() == 2);
        CHECK(r.ast.openings.size() == 2);
        if (r.ast.rooms.size() == 2) {
            const RoomDecl& a = r.ast.rooms[0];
            CHECK(a.id == "C101" && a.type == "classroom");
            CHECK(a.x == 1 && a.z == 1 && a.width == 8 && a.depth == 6 && a.height == 3);
            CHECK(a.line == 3 && a.column == 3);
            CHECK(r.ast.rooms[1].type == "library" && r.ast.rooms[1].x == 10);
        }
        if (r.ast.openings.size() == 2) {
            CHECK(r.ast.openings[0].type == "door" && r.ast.openings[0].roomId == "C101" &&
                  r.ast.openings[0].side == "SOUTH");
            CHECK(r.ast.openings[1].type == "window" && r.ast.openings[1].side == "EAST");
        }

        const ParseNode& t = r.tree;
        CHECK(t.label == "Program");
        CHECK(t.children.size() == 10);
        if (t.children.size() == 10) {
            CHECK(t.children[0].label == "SCHOOL");
            CHECK(t.children[1].label == "Identifier: MySchool");
            CHECK(t.children[2].label == "{");
            CHECK(t.children[3].label == "SizeDeclaration");
            CHECK(t.children[3].children.size() == 4);
            CHECK(t.children[4].label == "RoomDeclaration");
            CHECK(t.children[4].children.size() == 11);
            CHECK(t.children[4].children[0].label == "RoomType");
            CHECK(t.children[4].children[0].children[0].label == "CLASSROOM");
            CHECK(t.children[6].label == "OpeningDeclaration");
            CHECK(t.children[6].children.size() == 4);
            CHECK(t.children[8].label == "}");
            CHECK(t.children[9].label == "EOF");
        }
    }

     {
        ParseResult r = parseSource(
            "SCHOOL S {\n SIZE 5 5;\n CLASSROOM C1 AT 1 1 SIZE 2 2;\n}");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) {
            CHECK(r.errors[0].stage == Stage::Syntax);
            CHECK(r.errors[0].code == "UNEXPECTED_TOKEN");
            CHECK(r.errors[0].line == 3 && r.errors[0].column == 30);
            CHECK(has(r.errors[0].message, "HEIGHT"));
        }
    }

     {
        ParseResult r = parseSource(
            "SCHOOL S {\n SIZE 9 9;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n"
            " DOOR A SOUTH;\n LAB B AT 4 4 SIZE 2 2 HEIGHT 3;\n}");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) {
            CHECK(r.errors[0].code == "UNEXPECTED_TOKEN");
            CHECK(r.errors[0].line == 5 && r.errors[0].column == 2);
        }
    }

     {
        ParseResult r = parseSource("SCHOOL S { SIZE 5 5; }");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(r.errors[0].line == 1 && r.errors[0].column == 22);
    }

     {
        ParseResult r = parseSource(
            "SCHOOL S {\n SIZE 5 5;\n CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3;\n");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) {
            CHECK(r.errors[0].code == "UNEXPECTED_EOF");
            CHECK(r.errors[0].line == 4 && r.errors[0].column == 1);
        }
    }

     {
        ParseResult r = parseSource(
            "SCHOOL S { SIZE 5 5; CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3; } SCHOOL");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(r.errors[0].code == "UNEXPECTED_TOKEN");
    }

 
    {
        ParseResult r = parseSource(
            "SCHOOL S { SIZE 5 5; CLASSROOM NORTH AT 0 0 SIZE 2 2 HEIGHT 3; }");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(has(r.errors[0].message, "reserved word"));
    }

     {
        const std::string base =
            "SCHOOL S { SIZE 9 9; CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3; ";
        ParseResult r = parseSource(base + "DOOR A UP; }");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(has(r.errors[0].message, "direction"));

        r = parseSource(base + "DOOR A NORTH }");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(has(r.errors[0].message, "';'"));
    }

     {
        ParseResult r = parseSource("school S { }");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) {
            CHECK(r.errors[0].line == 1 && r.errors[0].column == 1);
            CHECK(has(r.errors[0].message, "SCHOOL"));
        }
    }

     {
        ParseResult r = parseSource("SCHOOL S { CLASSROOM A AT 0 0 SIZE 2 2 HEIGHT 3; }");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(has(r.errors[0].message, "SIZE"));
    }

     {
        ParseResult r = parseSource("");
        CHECK(!r.success);
        CHECK(r.errors.size() == 1);
        if (r.errors.size() == 1) CHECK(r.errors[0].code == "UNEXPECTED_EOF");
    }

    if (failures == 0) std::cout << "All parser tests passed.\n";
    return failures == 0 ? 0 : 1;
}