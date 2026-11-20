
import { Canvas } from "@react-three/fiber";
import { OrbitControls, Html } from "@react-three/drei";
import "./App.css";

type RoomProps = {
  name: string;
  x: number;
  z: number;
  width: number;
  depth: number;
  color: string;
};

function Room({ name, x, z, width, depth, color }: RoomProps) {
  const height = 3;
  const wallThickness = 0.15;

  return (
    <group position={[x + width / 2, 0, z + depth / 2]}>
      {/* Floor */}
      <mesh>
        <boxGeometry args={[width, 0.1, depth]} />
        <meshStandardMaterial color={color} />
      </mesh>

      {/* North wall */}
      <mesh position={[0, height / 2, -depth / 2]}>
        <boxGeometry args={[width, height, wallThickness]} />
        <meshStandardMaterial color="#b8c6d6" />
      </mesh>

      {/* East and west walls */}
      {[-1, 1].map((side) => (
        <mesh
          key={side}
          position={[side * width / 2, height / 2, 0]}
        >
          <boxGeometry args={[wallThickness, height, depth]} />
          <meshStandardMaterial color="#dce4ec" />
        </mesh>
      ))}

      {/* Room label */}
      <Html position={[0, 0.3, 0]} center>
        <div className="room-label">{name}</div>
      </Html>
    </group>
  );
}

function School() {
  return (
    <>
      <ambientLight intensity={1.5} />
      <directionalLight position={[15, 20, 10]} intensity={2} />

      {/* Ground */}
      <mesh
        rotation={[-Math.PI / 2, 0, 0]}
        position={[15, -0.15, 10]}
      >
        <planeGeometry args={[30, 20]} />
        <meshStandardMaterial color="#d6e6d0" />
      </mesh>

      <gridHelper args={[30, 30]} position={[15, -0.08, 10]} />

      <Room
        name="Classroom A"
        x={1}
        z={1}
        width={8}
        depth={6}
        color="#93c5fd"
      />

      <Room
        name="Classroom B"
        x={10}
        z={1}
        width={8}
        depth={6}
        color="#fcd34d"
      />

      <Room
        name="Library"
        x={20}
        z={1}
        width={8}
        depth={6}
        color="#86efac"
      />

      {/* Hallway */}
      <mesh position={[14.5, 0, 9.5]}>
        <boxGeometry args={[27, 0.1, 3]} />
        <meshStandardMaterial color="#cbd5e1" />
      </mesh>

      <OrbitControls
        makeDefault
        target={[15, 0, 10]}
        minDistance={5}
        maxDistance={70}
        maxPolarAngle={Math.PI / 2.1}
      />
    </>
  );
}

export default function App() {
  return (
    <div className="app">
      <header className="topbar">
        <h1>3D School Modeler</h1>
        <p>Theory of Computation Project</p>
      </header>

      <main className="viewport">
        <Canvas camera={{ position: [35, 28, 35], fov: 50 }}>
          <School />
        </Canvas>
      </main>
    </div>
  );
}
