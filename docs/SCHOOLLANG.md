# SchoolLang v1.0 — Shared Language Specification

**Status:** Proposed team contract. Both students should approve this file before implementing incompatible features. Changes to this contract must be reviewed by both students.

## Purpose

SchoolLang is a small, case-sensitive, declarative language for describing a **single-floor 3D school**. The **C++ compiler (Student 1)** validates it and produces a structured school model. The **React + Three.js application (Student 2)** consumes that model; it must **not** independently parse SchoolLang.

## Complete working example

```schoollang
SCHOOL MySchool {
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
}
```

## Commands

| Form | Meaning |
| --- | --- |
| `SCHOOL Name { ... }` | Defines a named school |
| `SIZE width depth;` | Defines horizontal school bounds in meters; appears exactly once, first |
| `CLASSROOM id AT x z SIZE width depth HEIGHT height;` | Adds classroom |
| `LIBRARY id AT x z SIZE width depth HEIGHT height;` | Adds library |
| `LAB id AT x z SIZE width depth HEIGHT height;` | Adds laboratory |
| `OFFICE id AT x z SIZE width depth HEIGHT height;` | Adds office |
| `HALLWAY id AT x z SIZE width depth HEIGHT height;` | Adds hallway |
| `DOOR roomId side;` | Adds a door to an existing room wall |
| `WINDOW roomId side;` | Adds a window to an existing room wall |

`side` is one of `NORTH`, `SOUTH`, `EAST`, `WEST`. The first release uses **integer values only**. Room declarations must precede all door/window declarations. There must be at least one room.

## Lexical rules

- **Case-sensitive.** Keywords and directions must be uppercase, e.g. `CLASSROOM` and `NORTH`.
- **Identifier:** starts with an English letter, followed by zero or more English letters, digits or underscores: `[A-Za-z][A-Za-z0-9_]*`.
- **Integer literal:** `0` or a positive decimal integer without leading zeros: `0|[1-9][0-9]*`.
- **Reserved words:** `SCHOOL`, `SIZE`, `AT`, `HEIGHT`, `CLASSROOM`, `LIBRARY`, `LAB`, `OFFICE`, `HALLWAY`, `DOOR`, `WINDOW`, `NORTH`, `SOUTH`, `EAST`, `WEST`.
- **Punctuation:** `{`, `}`, and `;`.
- Spaces, tabs, and line breaks are ignored except for line/column tracking. Single-line comments begin with `//` and extend to the end of the line.
- Negative numbers, decimals, quoted strings, extra characters, and unknown keywords are **not** part of v1.0.

## Semantic validation (C++ backend)

1. School `width` and `depth`, room `width`, `depth`, and `height` must be **greater than zero**.
2. Room `x` and `z` must be **greater than or equal to zero**.
3. Rooms must fit inside the school boundary: `x + width <= school.width` and `z + depth <= school.depth`.
4. Room IDs must be unique across **all** room types.
5. Two room interiors cannot overlap in the X/Z plane. Touching at an edge is allowed. Hallways obey the same rule.
6. Every `DOOR` or `WINDOW` must refer to a previously declared room.
7. At most **one opening per room wall side** in v1.0. A door and window on the same side would conflict.
8. At least one room must be present.

On semantic failure, the backend reports an error with its source location and **does not return a renderable `school` object**.

## Coordinates and rendering rules

- Units: **meters**. All values are whole numbers in v1.0.
- Three.js coordinate conventions: **+X east**, **+Z south**, **+Y up**.
- School boundary is `0 <= x <= width` and `0 <= z <= depth` on the ground plane.
- `AT x z` identifies the **north-west/minimum-X/minimum-Z corner** of the room, *not the center*.
- Room width extends along +X; depth extends along +Z; height extends upward from Y=0.
- To position a floor mesh of width W and depth D, use center `(x + W/2, 0, z + D/2)`; wall centers use Y=`height/2`.
- `NORTH = -Z`, `SOUTH = +Z`, `EAST = +X`, `WEST = -X`.
- Doors and windows are centered along their requested wall in v1.0. They require no extra position or size arguments. Renderer-specific appearance may differ, but side and room must match the model.

## Out of scope for v1.0

Multiple floors, stairs, free-form geometry, furniture, real-world construction constraints, alternate door/window offsets, floating-point coordinates, and editing rooms by dragging. Add them only after agreement on a v2 specification.

## Ownership

- **Student 1:** tokenizer, DFA registry, grammar, parser, derivation tree, semantic validation, C++ API, Python 3D translation.
- **Student 2:** React/TypeScript interface, Three.js rendering, controls, visual token/tree/automaton displays, HTTP integration.
- **Both:** approve changes to this file, the grammar, and the JSON/API contract.

**Course compatibility warning:** The assignment explicitly requests a GUI in C++. A React GUI may require the professor's approval, even though the compiler is written in C++.
