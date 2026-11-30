# SchoolLang compiler backend (Student 1)

C++17 compiler and HTTP API for SchoolLang v1.0. Specifications: `../docs/` and `../shared/`.

## Build (Windows, MSYS2 UCRT64 toolchain)

    cd backend
    cmake -S . -B build -G Ninja
    cmake --build build

Requires g++, CMake >= 3.20 and Ninja. Libraries (nlohmann/json, cpp-httplib) are downloaded
automatically on the first configure.

## Run

    .\build\schoolc_server.exe          HTTP API on http://localhost:8080
    .\build\schoolc.exe file.school     prints the JSON response of /api/compile
    .\build\schoolc.exe file.school --python --out school.py    Python/Ursina program

## Tests

    .\build\test_automaton.exe   (also test_lexer, test_parser, test_semantic,
                                  test_compile, test_translator, test_api)
    python tests\validate_schema.py     (needs: pip install jsonschema)

## Pipeline

lexer (identifier/integer DFAs) -> recursive-descent parser (derivation tree)
-> semantic analyzer -> Python/Ursina translator -> JSON (`compiler.cpp`).

## Behaviour on errors (HTTP 200, success=false)

| Failed stage | tokens | parseTree | school / translation | errors |
|---|---|---|---|---|
| lexical | partial, ends with EOF | null | null | every lexical error |
| syntax | complete | null | null | exactly one error |
| semantic | complete | complete | null | every semantic error, sorted by position |

`automata` is always the current registry. Request errors (HTTP 400 / 404 / 409 / 413 / 500)
return `{"error": "message"}`. CORS allows `http://localhost:5173` and `http://127.0.0.1:5173`.

## Error codes

| Stage | Code | Meaning |
|---|---|---|
| lexical | UNEXPECTED_CHARACTER | character not in the language (e.g. `-`, `@`) |
| lexical | LEADING_ZERO | integer such as `007` |
| lexical | INTEGER_TOO_LARGE | more than 9 digits |
| syntax | UNEXPECTED_TOKEN | token different from the one expected |
| syntax | UNEXPECTED_EOF | input ended too early |
| semantic | INVALID_SCHOOL_SIZE | school width or depth is 0 |
| semantic | INVALID_ROOM_DIMENSION | room width, depth or height is 0 |
| semantic | ROOM_OUT_OF_BOUNDS | room exceeds the school boundary |
| semantic | DUPLICATE_ROOM_ID | room ID used twice |
| semantic | ROOM_OVERLAP | room interiors overlap |
| semantic | UNKNOWN_ROOM | DOOR/WINDOW refers to an undeclared room |
| semantic | DUPLICATE_OPENING | second opening on the same wall |
| semantic | NO_ROOMS | school has no rooms (line/column are null) |