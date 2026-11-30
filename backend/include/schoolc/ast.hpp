
#pragma once

#include <string>
#include <vector>

namespace schoolc {

struct RoomDecl {
    std::string type; 
    std::string id;
    int x = 0, z = 0, width = 0, depth = 0, height = 0;
    int line = 0, column = 0;      
    int idLine = 0, idColumn = 0;    
};

struct OpeningDecl {
    std::string type;    
    std::string roomId;
    std::string side;   
    int line = 0, column = 0;          
    int roomLine = 0, roomColumn = 0;   
};

struct SchoolAst {
    std::string name;
    int width = 0, depth = 0;
    int sizeLine = 0, sizeColumn = 0;   
    std::vector<RoomDecl> rooms;
    std::vector<OpeningDecl> openings;
};

struct ParseNode {
    std::string label;
    std::vector<ParseNode> children;
};

}  