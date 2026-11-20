import { Canvas } from "@react-three/fiber";
import SchoolScene from "./components/3d/SchoolScene";
import "./App.css";

export default function App() {
  return (
    <div className="app">
      <header className="topbar">
        <h1>3D School Modeler</h1>
        <p>Theory of Computation Project</p>
      </header>

      <main className="viewport">
        <Canvas camera={{ position: [35, 28, 35], fov: 50 }}>
          <SchoolScene />
        </Canvas>
      </main>
    </div>
  );
}
