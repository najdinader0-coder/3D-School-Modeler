# 3D School Modeler

[![React](https://img.shields.io/badge/React-19-61DAFB?logo=react&logoColor=white)](https://react.dev/)
[![TypeScript](https://img.shields.io/badge/TypeScript-7-3178C6?logo=typescript&logoColor=white)](https://www.typescriptlang.org/)
[![Three.js](https://img.shields.io/badge/Three.js-r187-000000?logo=three.js&logoColor=white)](https://threejs.org/)
[![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)

An interactive single-floor school visualizer coupled to a small compiler. Write a school layout in **SchoolLang**, compile it through a C++17 service, inspect the compiler artifacts, and explore the validated layout in a browser-based 3D scene.

The project connects concepts normally taught separately: lexical analysis, parsing, semantic validation, finite automata, language translation, and interactive 3D rendering. It provides a concrete way to see how a declarative source file becomes a navigable school model.

## Screenshots

All images below are unedited captures from the locally running application and compiler API.

| Complete compiled school | Classroom furniture |
| --- | --- |
| [![Complete 3D school](docs/screenshots/complete-school.png)](docs/screenshots/complete-school.png) | [![Classrooms and room-specific furniture](docs/screenshots/classroom-furniture.png)](docs/screenshots/classroom-furniture.png) |

| Orbit view | Compiler token result |
| --- | --- |
| [![Orbit camera view](docs/screenshots/orbit-mode.png)](docs/screenshots/orbit-mode.png) | [![Successful SchoolLang tokenization](docs/screenshots/compiler-generated-result.png)](docs/screenshots/compiler-generated-result.png) |

> **Walk Mode capture:** the automated Chrome WebGL context renders blank after the application remounts its canvas for first-person mode, so no misleading image is included. To capture it manually, start both services, compile the sample, choose **Walk Mode**, click **Start Walking**, enter a room with WASD and mouse look, then save the browser viewport in the screenshot folder as `first-person-mode.png`.

## Highlights

- Compiles a case-sensitive SchoolLang description of a school, rooms, doors, and windows.
- Renders classrooms, libraries, laboratories, offices, hallways, openings, labels, and room-specific furniture from the compiled model.
- Offers orbit controls and pointer-lock first-person navigation with WASD movement.
- Prevents first-person movement through school boundaries, walls, and rendered furniture; doors animate open when the player approaches.
- Shows compiler output in the UI: tokens, a recursive-descent parse tree, DFA diagrams, errors, and generated Python/Ursina source.
- Exposes a C++ HTTP API for compiling source and managing the automaton registry.

## Technology stack

| Area | Technology actually used |
| --- | --- |
| Web application | React 19, TypeScript, Vite |
| 3D rendering | Three.js, React Three Fiber, React Three Drei |
| Compiler and API | C++17, CMake, cpp-httplib, nlohmann/json |
| Generated target | Python source for the Ursina engine |
| Validation | CTest-based C++ tests; optional Python `jsonschema` schema check |

## Architecture

`frontend/src/App.tsx` owns the editor state and 3D viewport. On compilation it sends the editor text to the local C++ service. A successful response replaces the frontend fallback sample with the validated `school` object; all compiler panels read the same response. The 3D scene maps rooms and openings to Three.js meshes and selects furniture layouts by room type.

```mermaid
flowchart LR
    U[SchoolLang editor] -->|POST /api/compile\n{ source }| API[C++ HTTP API\n127.0.0.1:8080]
    API --> L[Lexer\nidentifier & integer DFAs]
    L --> P[Recursive-descent parser\nparse tree]
    P --> S[Semantic analyzer]
    S --> T[Python/Ursina translator]
    S --> J[Compile response JSON\nmodel, tokens, tree, automata, errors]
    T --> J
    J -->|success| R[React state]
    R --> V[React Three Fiber scene\nrooms, openings, furniture]
    R --> C[Compiler panels\ntokens, tree, DFA, Python]
```

### Compiler pipeline

The C++ compiler tokenizes identifiers and integers using explicit DFA definitions, parses the grammar with a recursive-descent parser, then validates dimensions, bounds, duplicate IDs, room overlaps, opening targets, and conflicting openings. On success it returns a structured model and Python/Ursina translation. On source errors it returns `success: false` with staged lexical, syntax, or semantic diagnostics instead of a partial renderable model.

The exact language specification, grammar, and HTTP schema are maintained in [docs/SCHOOLLANG.md](docs/SCHOOLLANG.md), [docs/GRAMMAR.md](docs/GRAMMAR.md), and [docs/API_CONTRACT.md](docs/API_CONTRACT.md).

## Project structure

```text
frontend/              React + TypeScript + Three.js interface
  src/components/3d/   scene, rooms, openings, navigation, furniture
  src/components/...   editor and compiler-output panels
backend/               C++17 SchoolLang compiler and HTTP server
  src/                 lexer, parser, semantics, API, translator
  tests/               unit/API tests and SchoolLang samples
docs/                  language, grammar, and API documentation
shared/                JSON Schema for compiler responses
```

## Prerequisites

- Node.js 22+ and npm (the lockfile is present, so use `npm ci` for a reproducible frontend install).
- CMake 3.20+ and a C++17 compiler.
- Ninja is recommended by the existing backend instructions; CMake downloads `nlohmann/json` and `cpp-httplib` during configuration.
- Optional: Python 3 with `jsonschema` to run schema validation, and `ursina` to execute generated Python scene files.

## Run locally

Open two terminals from the repository root.

**1. Build and start the compiler API**

```powershell
cmake -S backend -B backend/build -G Ninja
cmake --build backend/build
.\backend\build\schoolc_server.exe
```

The server listens on `http://127.0.0.1:8080` (the frontend calls `http://localhost:8080`). It permits development CORS origins on port 5173.

**2. Install and start the frontend**

```powershell
cd frontend
npm ci
npm run dev
```

Open the Vite URL shown in the terminal, normally `http://localhost:5173`. Paste or retain the example below and choose **Compile & Generate**. Until a successful compile occurs, the viewport intentionally displays its built-in sample school.

### Production frontend build

```powershell
cd frontend
npm run build
npm run preview
```

### CLI compiler and generated Python

```powershell
.\backend\build\schoolc.exe backend\tests\samples\my_school.school
.\backend\build\schoolc.exe backend\tests\samples\my_school.school --python --out generated_school.py
pip install ursina
python generated_school.py
```

The second command writes an independent Ursina program. It is not required for the React viewer.

## Example SchoolLang program

This is a valid input used by the project test samples and default editor (the implementation accepts whole-number coordinates and dimensions only):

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

SchoolLang is case-sensitive. `SIZE` must appear first, room declarations must precede all `DOOR`/`WINDOW` declarations, and a room type is one of `CLASSROOM`, `LIBRARY`, `LAB`, `OFFICE`, or `HALLWAY`. See the [complete language specification](docs/SCHOOLLANG.md) for the grammar and semantic rules.

## Verification

```powershell
cmake --build backend/build
ctest --test-dir backend/build --output-on-failure

cd frontend
npm run build
npm run lint

cd ..
pip install jsonschema
python backend/tests/validate_schema.py
```

At the time this README was prepared, all seven C++ CTest targets passed and the frontend production build passed. Oxlint completes with two existing warnings in `FirstPersonController.tsx` concerning imperative camera mutation; they do not fail the command but should be resolved before treating lint as clean.

## Troubleshooting

- **"Cannot connect to the C++ compiler"** — build and run `schoolc_server` first, then ensure it is listening on port 8080. The frontend API URL is currently fixed in `frontend/src/services/compilerApi.ts`.
- **CORS or port error** — use the Vite dev server on port 5173, or update the allowed origins in `backend/src/server_main.cpp` and the frontend base URL together.
- **CMake cannot configure** — install a C++17-capable compiler, CMake, and Ninja; configuration needs internet access the first time to fetch the two C++ dependencies.
- **Generated Python will not run** — install Ursina in the Python environment used to invoke the generated file.
- **Walk controls do not move** — select **Walk Mode**, click **Start Walking** to acquire pointer lock, then use WASD; press Escape to release it.

## Team contributions

This was a collaborative university project. The repository history and shared contract identify the work as follows:

| Responsibility | Contribution |
| --- | --- |
| Ahmad Al Sheikh | C++ compiler infrastructure: DFA registry, lexer, recursive-descent parser and derivation tree, semantic analysis, JSON/API server, Python/Ursina translation, tests, and backend documentation. |
| Nader Najdi | React/TypeScript interface, Three.js/React Three Fiber visualization, dynamic rooms/openings, orbit and first-person controls, collision behavior, furniture rendering, compiler panels, and frontend/backend integration. |
| Shared | SchoolLang grammar, API contract, JSON schema, integration decisions, and merged application behavior. |

This division is intentionally scoped to the evidence in the repository history and documentation; it does not claim sole authorship of the application for either contributor.

## Public-release checklist

Before making the repository public:

- [ ] Add and verify the six real screenshots listed above.
- [ ] Review the tracked generated artifacts (`backend/school.py` and `backend/__pycache__/school.cpython-312.pyc`) and remove them from version control if they are not intended as source deliverables.
- [ ] Review the untracked `.vscode/` directory and `backend/school_demo.py` before staging; they were not modified by this documentation update.
- [ ] Add a project `LICENSE`. The repository currently has no top-level license, so reuse is not clearly licensed.
- [ ] Review third-party asset and dependency licensing before publishing. CMake fetches `nlohmann/json` and `cpp-httplib`; npm dependencies are recorded in `frontend/package.json` and `package-lock.json`.
- [ ] Check Git author metadata before public release. Commit history contains contributor email addresses; rewrite history only if all contributors agree and understand the implications.
- [ ] Keep generated build directories, Node modules, local environment files, and editor-local settings out of commits. The root `.gitignore` added with this README supplies that coverage.

## License

No license has been added yet. Choose and add one before inviting reuse or contributions.
