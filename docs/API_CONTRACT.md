# School Modeler v1.0 — HTTP API Contract

**Contract status:** Shared draft for both students to approve. Do not change response property names, coordinate conventions, or endpoint paths on one branch without updating these specifications and notifying the other student.

## Development endpoints

- Backend origin: `http://localhost:8080`
- Frontend origin: `http://localhost:5173`
- The C++ backend must allow CORS requests from the frontend origin (including `OPTIONS` preflight).
- All request and response JSON is UTF-8. Use `Content-Type: application/json`.

### Compile: `POST /api/compile`

Request body:

```json
{ "source": "SCHOOL MySchool { SIZE 30 20; CLASSROOM C101 AT 1 1 SIZE 8 6 HEIGHT 3; DOOR C101 SOUTH; }" }
```

**Successful HTTP 200 response** (illustrative; all fields are required):

```json
{
  "success": true,
  "school": {
    "name": "MySchool",
    "width": 30,
    "depth": 20,
    "rooms": [
      {
        "id": "C101",
        "type": "classroom",
        "x": 1,
        "z": 1,
        "width": 8,
        "depth": 6,
        "height": 3
      }
    ],
    "openings": [
      { "type": "door", "roomId": "C101", "side": "SOUTH" }
    ]
  },
  "tokens": [
    { "type": "KEYWORD", "lexeme": "SCHOOL", "line": 1, "column": 1 },
    { "type": "IDENTIFIER", "lexeme": "MySchool", "line": 1, "column": 8 }
  ],
  "parseTree": {
    "label": "Program",
    "children": [
      { "label": "SCHOOL" },
      { "label": "Identifier: MySchool" }
    ]
  },
  "automata": [
    {
      "id": "identifier_dfa",
      "name": "Identifier DFA",
      "states": ["q0", "q1"],
      "alphabet": ["LETTER", "DIGIT", "_"],
      "startState": "q0",
      "acceptStates": ["q1"],
      "transitions": [
        { "from": "q0", "symbol": "LETTER", "to": "q1" },
        { "from": "q1", "symbol": "LETTER", "to": "q1" },
        { "from": "q1", "symbol": "DIGIT", "to": "q1" },
        { "from": "q1", "symbol": "_", "to": "q1" }
      ]
    }
  ],
  "translation": {
    "language": "python",
    "engine": "ursina",
    "code": "from ursina import *\n# Generated 3D school program ...\n"
  },
  "errors": []
}
```

The token and parse tree arrays above are **abbreviated solely for readability**. The actual implementation must return the **full list of tokens** (including `EOF`), the **complete derivation tree**, the current automaton registry, and **runnable generated Python 3D code** (not the illustrative placeholder comment).

**Compiler-rejected source returns HTTP 200** with `success: false` and an explanatory `errors` array, allowing React to display the failure without treating it as a network error:

```json
{
  "success": false,
  "school": null,
  "tokens": [
    { "type": "KEYWORD", "lexeme": "SCHOOL", "line": 1, "column": 1 }
  ],
  "parseTree": null,
  "automata": [],
  "translation": null,
  "errors": [
    {
      "stage": "semantic",
      "code": "ROOM_OUT_OF_BOUNDS",
      "message": "Room C101 exceeds the school boundary.",
      "line": 3,
      "column": 5
    }
  ]
}
```

Notes:
- For failed compilations, `tokens` may be partial, and `parseTree` may be null or partial. Always return all seven top-level keys.
- `line` and `column` start at **1** and can be `null` if no meaningful source location exists.
- `stage` must be one of `lexical`, `syntax`, `semantic`, or `translation`.
- `school` is **null** on failure; the frontend must not render a partially invalid model.
- Return **HTTP 400** for an invalid request envelope (missing `source`, non-string `source`, malformed JSON), and **HTTP 500** for internal faults. These transport failures are distinct from source-language compile errors.

## School object

- `name` — school identifier.
- `width`, `depth` — integer school bounds in meters.
- `rooms` — ordered array of objects with `id`, `type`, `x`, `z`, `width`, `depth`, `height`.
- `type` — lowercase value: `classroom`, `library`, `lab`, `office`, or `hallway`.
- `openings` — ordered array of `{type, roomId, side}` with `type = door | window` and `side = NORTH | SOUTH | EAST | WEST`.

Room `x/z` are **minimum coordinates, not center coordinates**. Width extends along +X; depth along +Z; height along +Y. All values are integer meters. See `SCHOOLLANG.md` for full semantics.

## Automaton management API

Student 1 implements an explicit **C++ array of automaton structures** and insert, delete, and search functions, as required by the assignment. Expose those operations through:

| Method | Path | Result |
| --- | --- | --- |
| `GET` | `/api/automata` | `{ "automata": [automaton, ...] }` |
| `GET` | `/api/automata/{id}` | `{ "automaton": automaton }` or HTTP 404 |
| `POST` | `/api/automata` | Accept one automaton object; return `{ "automaton": automaton }` (201); reject duplicate ID (409) |
| `DELETE` | `/api/automata/{id}` | Delete by ID (204) or HTTP 404 |

Automaton JSON fields are `id`, `name`, `states`, `alphabet`, `startState`, `acceptStates`, and `transitions` (`from`, `symbol`, `to`). The backend validates IDs, state references, and transition symbols. The frontend can display and manage this registry through these endpoints.

## How each student uses the contract

- **Student 1:** Implement these HTTP endpoints and generate complete JSON objects matching `shared/school-model.schema.json`. Test success, lexical/syntax/semantic failure, duplicate IDs, missing IDs, and translation output.
- **Student 2:** Create matching TypeScript interfaces, use mock responses during development, call `/api/compile` when the user clicks Compile, display tokens/parseTree/errors/automata, render `school`, and provide the Python source as a downloadable `.py` file.
- **Both:** When changing any field or command, edit the spec and schema in a pull request; both review the change before merging.

## Acceptance tests before merging

1. The sample source in `SCHOOLLANG.md` compiles successfully; every room appears with correct dimensions and coordinates.
2. Room overlap, duplicate room IDs, unknown door/window references, and out-of-bounds rooms yield `success: false` and actionable errors.
3. Invalid lexical characters and missing grammar keywords produce appropriately staged errors.
4. Identifier and integer DFA diagrams are available via the automata API; insert/search/delete work by unique ID.
5. The frontend displays the full token list and parse tree returned by the backend.
6. The translated Python/Ursina code runs and reproduces the school model, independently of the Three.js viewer.
7. Both students verify that the professor permits a React GUI in place of the assignment's literal C++ GUI requirement.
