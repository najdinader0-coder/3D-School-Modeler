#include <iostream>
#include <string>

#include "schoolc/translator.hpp"

using namespace schoolc;

static int failures = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #cond "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static bool has(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

int main() {
    School s;
    s.name = "Demo";
    s.width = 30;
    s.depth = 20;
    s.rooms.push_back({"C101", "classroom", 1, 1, 8, 6, 3});
    s.rooms.push_back({"MainHall", "hallway", 1, 8, 27, 3, 3});
    s.openings.push_back({"door", "C101", "SOUTH"});
    s.openings.push_back({"window", "C101", "NORTH"});

    std::string code = generatePythonCode(s);
    CHECK(has(code, "from ursina import *"));
    CHECK(has(code, "SCHOOL = {\"name\": \"Demo\", \"width\": 30, \"depth\": 20}"));
    CHECK(has(code, "{\"id\": \"C101\", \"type\": \"classroom\", \"x\": 1, \"z\": 1, "
                    "\"width\": 8, \"depth\": 6, \"height\": 3}"));
    CHECK(has(code, "{\"id\": \"MainHall\", \"type\": \"hallway\", \"x\": 1, \"z\": 8, "
                    "\"width\": 27, \"depth\": 3, \"height\": 3}"));
    CHECK(has(code, "{\"type\": \"door\", \"roomId\": \"C101\", \"side\": \"SOUTH\"}"));
    CHECK(has(code, "{\"type\": \"window\", \"roomId\": \"C101\", \"side\": \"NORTH\"}"));
    CHECK(has(code, "def build_room(room):"));
        CHECK(has(code, "def build_classroom_furniture(room, t):"));
    CHECK(has(code, "if room[\"type\"] == \"classroom\":"));
    CHECK(has(code, "app.run()"));
    CHECK(!code.empty() && code.back() == '\n');

    School noOpenings = s;
    noOpenings.openings.clear();
    CHECK(has(generatePythonCode(noOpenings), "OPENINGS = [\n]"));

    if (failures == 0) std::cout << "All translator tests passed.\n";
    return failures == 0 ? 0 : 1;
}