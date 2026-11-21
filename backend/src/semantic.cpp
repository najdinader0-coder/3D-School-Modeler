#include "schoolc/semantic.hpp"
#include <algorithm>
#include <set>
namespace schoolc {
namespace {
bool overlaps(const RoomDecl& a, const RoomDecl& b) {
    return a.x < b.x + b.width && b.x < a.x + a.width &&
           a.z < b.z + b.depth && b.z < a.z + a.depth;
}

} 

SemanticResult analyze(const SchoolAst& ast) {
    SemanticResult result;
    std::vector<CompileError>& errors = result.errors;

    auto add = [&](const std::string& code, const std::string& message, int line, int column) {
        errors.push_back({Stage::Semantic, code, message, line, column});
    };

    const bool sizeOk = ast.width > 0 && ast.depth > 0;
    if (!sizeOk)
        add("INVALID_SCHOOL_SIZE", "School width and depth must be greater than zero.",
            ast.sizeLine, ast.sizeColumn);

    if (ast.rooms.empty()) add("NO_ROOMS", "The school must contain at least one room.", 0, 0);

    std::set<std::string> roomIds;
    std::vector<const RoomDecl*> placed;

    for (const RoomDecl& r : ast.rooms) {
        const bool dimsOk = r.width > 0 && r.depth > 0 && r.height > 0;
        if (!dimsOk)
            add("INVALID_ROOM_DIMENSION",
                "Room " + r.id + " must have width, depth and height greater than zero.",
                r.line, r.column);

        if (!roomIds.insert(r.id).second)
            add("DUPLICATE_ROOM_ID", "Room ID " + r.id + " is already used by another room.",
                r.idLine, r.idColumn);

        if (!dimsOk) continue;

        if (sizeOk && (r.x + r.width > ast.width || r.z + r.depth > ast.depth))
            add("ROOM_OUT_OF_BOUNDS", "Room " + r.id + " exceeds the school boundary.",
                r.line, r.column);

        for (const RoomDecl* other : placed)
            if (overlaps(*other, r))
                add("ROOM_OVERLAP", "Room " + r.id + " overlaps room " + other->id + ".",
                    r.line, r.column);
        placed.push_back(&r);
    }

    std::set<std::string> usedWalls;  
    for (const OpeningDecl& o : ast.openings) {
        if (roomIds.count(o.roomId) == 0) {
            add("UNKNOWN_ROOM", "Unknown room '" + o.roomId + "' in " +
                                    (o.type == "door" ? "DOOR" : "WINDOW") + " declaration.",
                o.roomLine, o.roomColumn);
            continue;
        }
        if (!usedWalls.insert(o.roomId + ":" + o.side).second)
            add("DUPLICATE_OPENING",
                "Room " + o.roomId + " already has an opening on its " + o.side + " wall.",
                o.line, o.column);
    }

    std::stable_sort(errors.begin(), errors.end(),
                     [](const CompileError& a, const CompileError& b) {
                         if (a.line != b.line) return a.line < b.line;
                         return a.column < b.column;
                     });

    if (!errors.empty()) return result;

    result.success = true;
    result.school.name = ast.name;
    result.school.width = ast.width;
    result.school.depth = ast.depth;
    for (const RoomDecl& r : ast.rooms)
        result.school.rooms.push_back({r.id, r.type, r.x, r.z, r.width, r.depth, r.height});
    for (const OpeningDecl& o : ast.openings)
        result.school.openings.push_back({o.type, o.roomId, o.side});
    return result;
}

}  