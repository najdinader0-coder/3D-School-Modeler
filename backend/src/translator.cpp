#include "schoolc/translator.hpp"

#include <sstream>

namespace schoolc {

namespace {

// Fixed first part of the generated program.
const char* const kHeader = R"PY(# Run with:  python school.py        (requires:  pip install ursina)
#
# Coordinates: SchoolLang uses +X east, +Z south, +Y up, and a room's x/z is its
# minimum (north-west) corner. Ursina is left-handed (+Z forward), so every
# SchoolLang z is mirrored (ursina_z = -z). North ends up away from the camera
# and east on the right-hand side.
from ursina import *

)PY";

// Fixed second part: builds floors, walls, doors and windows from the data above.
const char* const kRuntime = R"PY(
ROOM_COLORS = {
    "classroom": "#f2d49b",
    "library": "#c9a0dc",
    "lab": "#9bd4f2",
    "office": "#a8e0a2",
    "hallway": "#d9d9d9",
}
WALL_COLOR = "#f4f1ea"
GLASS_COLOR = "#8fd3ff"
GROUND_COLOR = "#8fae7a"

WALL_THICKNESS = 0.2
DOOR_WIDTH = 1.2
DOOR_HEIGHT = 2.1
WINDOW_WIDTH = 1.5

DESK_COLOR = "#8b5a2b"
CHAIR_COLOR = "#3b6ea5"
DESK_W, DESK_D, DESK_H = 1.0, 0.6, 0.75
TEACHER_DESK_W, TEACHER_DESK_D = 1.6, 0.7
CHAIR_W, CHAIR_D = 0.45, 0.45
CHAIR_SEAT_H, CHAIR_BACK_H = 0.45, 0.9
COL_PITCH, ROW_PITCH = 1.6, 1.4


def box(x0, x1, y0, y1, z0, z1, hex_color):
    """Axis-aligned box from SchoolLang min/max coordinates (z is mirrored for Ursina)."""
    if x1 - x0 < 1e-6 or y1 - y0 < 1e-6 or z1 - z0 < 1e-6:
        return None
    return Entity(
        model="cube",
        color=color.hex(hex_color),
        position=((x0 + x1) / 2, (y0 + y1) / 2, -(z0 + z1) / 2),
        scale=(x1 - x0, y1 - y0, z1 - z0),
    )


def wall_piece(axis, a0, a1, p0, p1, y0, y1, hex_color):
    """A piece of wall running from a0 to a1 along `axis`, occupying p0..p1 across it."""
    if axis == "x":
        return box(a0, a1, y0, y1, p0, p1, hex_color)
    return box(p0, p1, y0, y1, a0, a1, hex_color)


def build_wall(axis, a0, a1, p0, p1, height, kind):
    """One wall; `kind` is None, "door" or "window" (opening centered on the wall)."""
    if kind is None:
        wall_piece(axis, a0, a1, p0, p1, 0, height, WALL_COLOR)
        return
    length = a1 - a0
    mid = (a0 + a1) / 2
    if kind == "door":
        width = min(DOOR_WIDTH, length * 0.6)
        low, high = 0, min(DOOR_HEIGHT, height * 0.8)
    else:
        width = min(WINDOW_WIDTH, length * 0.6)
        low, high = height * 0.35, height * 0.8
    o0, o1 = mid - width / 2, mid + width / 2
    wall_piece(axis, a0, o0, p0, p1, 0, height, WALL_COLOR)     # left of the opening
    wall_piece(axis, o1, a1, p0, p1, 0, height, WALL_COLOR)     # right of the opening
    wall_piece(axis, o0, o1, p0, p1, high, height, WALL_COLOR)  # above the opening
    if low > 0:
        wall_piece(axis, o0, o1, p0, p1, 0, low, WALL_COLOR)    # below a window
    if kind == "window":
        pm = (p0 + p1) / 2
        glass = wall_piece(axis, o0, o1, pm - 0.02, pm + 0.02, low, high, GLASS_COLOR)
        if glass is not None:
            glass.alpha = 0.45

def build_desk(cx, cz, w, d, h):
    """A desk centered at (cx, cz): a top slab and four legs."""
    x0, x1, z0, z1 = cx - w / 2, cx + w / 2, cz - d / 2, cz + d / 2
    top, leg = 0.05, 0.05
    box(x0, x1, h - top, h, z0, z1, DESK_COLOR)
    for lx0, lx1 in ((x0, x0 + leg), (x1 - leg, x1)):
        for lz0, lz1 in ((z0, z0 + leg), (z1 - leg, z1)):
            box(lx0, lx1, 0, h - top, lz0, lz1, DESK_COLOR)


def build_chair(cx, cz):
    """A chair centered at (cx, cz), facing north (toward the teacher)."""
    x0, x1, z0, z1 = cx - CHAIR_W / 2, cx + CHAIR_W / 2, cz - CHAIR_D / 2, cz + CHAIR_D / 2
    seat, leg = 0.05, 0.04
    box(x0, x1, CHAIR_SEAT_H - seat, CHAIR_SEAT_H, z0, z1, CHAIR_COLOR)
    box(x0, x1, CHAIR_SEAT_H, CHAIR_BACK_H, z1 - 0.05, z1, CHAIR_COLOR)  # backrest, south side
    for lx0, lx1 in ((x0, x0 + leg), (x1 - leg, x1)):
        for lz0, lz1 in ((z0, z0 + leg), (z1 - leg, z1)):
            box(lx0, lx1, 0, CHAIR_SEAT_H - seat, lz0, lz1, CHAIR_COLOR)


def build_classroom_furniture(room, t):
    """Teacher desk at the north wall, then rows of student desks with chairs."""
    x, z = room["x"], room["z"]
    w, d = room["width"], room["depth"]
    x0, x1 = x + t + 0.5, x + w - t - 0.5
    z0, z1 = z + t + 0.5, z + d - t - 0.5
    if x1 - x0 < TEACHER_DESK_W or z1 - z0 < 2.0:
        return  # room too small for furniture
    cx = (x0 + x1) / 2
    build_desk(cx, z0 + TEACHER_DESK_D / 2, TEACHER_DESK_W, TEACHER_DESK_D, DESK_H)

    cols = int((x1 - x0 - DESK_W) // COL_PITCH) + 1
    first_x = cx - (cols - 1) * COL_PITCH / 2
    row_z = z0 + TEACHER_DESK_D + 0.8 + DESK_D / 2
    while row_z + 0.75 <= z1 - 0.5:
        for c in range(cols):
            desk_x = first_x + c * COL_PITCH
            build_desk(desk_x, row_z, DESK_W, DESK_D, DESK_H)
            build_chair(desk_x, row_z + DESK_D / 2 + CHAIR_D / 2 - 0.05)
        row_z += ROW_PITCH

def build_room(room):
    x, z = room["x"], room["z"]
    w, d, h = room["width"], room["depth"], room["height"]
    t = min(WALL_THICKNESS, w / 3, d / 3)
    kinds = {}
    for opening in OPENINGS:
        if opening["roomId"] == room["id"]:
            kinds[opening["side"]] = opening["type"]

    box(x, x + w, -0.1, 0, z, z + d, ROOM_COLORS[room["type"]])  # floor
    # Walls sit inside the room bounds, so neighbouring rooms never overlap.
    build_wall("x", x, x + w, z, z + t, h, kinds.get("NORTH"))
    build_wall("x", x, x + w, z + d - t, z + d, h, kinds.get("SOUTH"))
    build_wall("z", z + t, z + d - t, x, x + t, h, kinds.get("WEST"))
    build_wall("z", z + t, z + d - t, x + w - t, x + w, h, kinds.get("EAST"))
    if room["type"] == "classroom":
        build_classroom_furniture(room, t)


def build_scene():
    box(-1, SCHOOL["width"] + 1, -0.3, -0.1, -1, SCHOOL["depth"] + 1, GROUND_COLOR)
    for room in ROOMS:
        build_room(room)


def main():
    app = Ursina()
    window.title = "SchoolLang - " + SCHOOL["name"]
    window.color = color.hex("#cfe6f7")
    build_scene()

    width, depth = SCHOOL["width"], SCHOOL["depth"]
    distance = max(width, depth) * 1.4
    editor_camera = EditorCamera()
    editor_camera.position = Vec3(width / 2, 0, -depth / 2)
    editor_camera.rotation_x = 50
    editor_camera.target_z = -distance
    camera.z = -distance

    print("School:", SCHOOL["name"], "-", len(ROOMS), "rooms,", len(OPENINGS), "openings")
    print("Controls: right mouse = rotate, scroll = zoom, middle mouse = pan, Shift+Q = quit")
    app.run()


if __name__ == "__main__":
    main()
)PY";

}  // namespace

std::string generatePythonCode(const School& school) {
    std::ostringstream out;
    out << "# Generated by the SchoolLang compiler (v1.0) for school \"" << school.name << "\".\n";
    out << kHeader;

    out << "SCHOOL = {\"name\": \"" << school.name << "\", \"width\": " << school.width
        << ", \"depth\": " << school.depth << "}\n\n";

    out << "ROOMS = [\n";
    for (const Room& r : school.rooms)
        out << "    {\"id\": \"" << r.id << "\", \"type\": \"" << r.type << "\", \"x\": " << r.x
            << ", \"z\": " << r.z << ", \"width\": " << r.width << ", \"depth\": " << r.depth
            << ", \"height\": " << r.height << "},\n";
    out << "]\n\n";

    out << "OPENINGS = [\n";
    for (const Opening& o : school.openings)
        out << "    {\"type\": \"" << o.type << "\", \"roomId\": \"" << o.roomId
            << "\", \"side\": \"" << o.side << "\"},\n";
    out << "]\n";

    out << kRuntime;
    return out.str();
}

}  // namespace schoolc