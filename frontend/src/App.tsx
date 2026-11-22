
import { useState } from "react";
import { Canvas } from "@react-three/fiber";
import SchoolScene from "./components/3d/SchoolScene";
import type { ViewMode } from "./components/3d/SchoolScene";
import "./App.css";

export default function App() {
  const [viewMode, setViewMode] = useState<ViewMode>("orbit");

  return (
    <div className="app">
      <header className="topbar">
        <h1>3D School Modeler</h1>
        <p>Theory of Computation Project</p>
      </header>

      {/* Camera mode controls */}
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
              WASD: Move | Mouse: Look | Esc: Release mouse
            </span>
          </>
        )}
      </div>

      <main className="viewport">
        <Canvas
          key={viewMode}
          camera={{
            position: [35, 28, 35],
            fov: 50,
          }}
        >
          <SchoolScene viewMode={viewMode} />
        </Canvas>
      </main>
    </div>
  );
}
