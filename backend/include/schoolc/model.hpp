
#pragma once

#include <string>
#include <vector>

namespace schoolc {

struct Room {
    std::string id;
    std::string type;  // classroom, library, lab, office, hallway
    int x = 0, z = 0;  // minimum corner, in meters
    int width = 0, depth = 0, height = 0;
};

struct Opening {
    std::string type;    // door | window
    std::string roomId;
    std::string side;    // NORTH | SOUTH | EAST | WEST
};

struct School {
    std::string name;
    int width = 0, depth = 0;
    std::vector<Room> rooms;
    std::vector<Opening> openings;
};

}  