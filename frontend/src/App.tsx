import { useState } from "react";
import { Canvas } from "@react-three/fiber";

import SchoolScene from "./components/3d/SchoolScene";
import type { ViewMode } from "./components/3d/SchoolScene";
import SchoolLangEditor from "./components/editor/SchoolLangEditor";

import { sampleSchool } from "./data/sampleSchool";
import { compileSchool } from "./services/compilerApi";
import type { CompileResponse } from "./types/compiler";

import "./App.css";

const initialCode = `SCHOOL MySchool {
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
    DOOR Principal NORTH;

    WINDOW C101 NORTH;
    WINDOW C101 EAST;
    WINDOW MainLibrary EAST;
}`;

export default function App() {
  const [viewMode, setViewMode] = useState<ViewMode>("orbit");
  const [sourceCode, setSourceCode] = useState(initialCode);

  const [isCompiling, setIsCompiling] = useState(false);
  const [compileError, setCompileError] = useState<string | null>(null);
  const [compileResult, setCompileResult] =
    useState<CompileResponse | null>(null);

  const currentSchool =
    compileResult?.success && compileResult.school
      ? compileResult.school
      : sampleSchool;

  async function handleCompile() {
    setIsCompiling(true);
    setCompileError(null);

    try {
      const result = await compileSchool(sourceCode);
      setCompileResult(result);

      if (!result.success) {
        if (result.errors.length > 0) {
          const firstError = result.errors[0];
          setCompileError(firstError.message);
        } else {
          setCompileError("Compilation failed.");
        }
      }
    } catch (error) {
      if (error instanceof Error) {
        setCompileError(error.message);
      } else {
        setCompileError("Unknown compiler error.");
      }
    } finally {
      setIsCompiling(false);
    }
  }

  return (
    <div className="app">
      <header className="topbar">
        <h1>3D School Modeler</h1>
        <p>Theory of Computation Project</p>
      </header>

      <div className="view-toolbar">
        <button
          type="button"
          className="view-button"
          onClick={() => setViewMode("orbit")}
          disabled={viewMode === "orbit"}
        >
          Orbit View
        </button>

        <button
          type="button"
          className="view-button"
          onClick={() => setViewMode("walk")}
          disabled={viewMode === "walk"}
        >
          Walk Mode
        </button>

        {viewMode === "walk" && (
          <>
            <button
              id="start-walk"
              type="button"
              className="view-button start-walk"
            >
              Start Walking
            </button>

            <span className="walk-help">
              WASD: Move | Mouse: Look | Esc: Release
            </span>
          </>
        )}
      </div>

      <main className="workspace">
        <div className="left-panel">
          <SchoolLangEditor
            value={sourceCode}
            onChange={setSourceCode}
            onCompile={handleCompile}
            isCompiling={isCompiling}
          />

          <section className="compile-results">
            <h3>Compiler Status</h3>

            {compileError ? (
              <div className="compile-error">{compileError}</div>
            ) : compileResult?.success ? (
              <div className="compile-success">
                Compilation succeeded.
              </div>
            ) : (
              <div className="compile-idle">
                No compilation yet.
              </div>
            )}
          </section>
        </div>

        <section className="viewport">
          <Canvas
            key={viewMode}
            camera={{
              position: [35, 28, 35],
              fov: 50,
            }}
          >
            <SchoolScene
              school={currentSchool}
              viewMode={viewMode}
            />
          </Canvas>
        </section>
      </main>
    </div>
  );
}