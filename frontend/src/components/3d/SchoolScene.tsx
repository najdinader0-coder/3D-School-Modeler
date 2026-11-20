import { OrbitControls } from "@react-three/drei";
import Room from "./Room";

export default function SchoolScene() {
  return (
    <>
      {/* Lighting */}
      <ambientLight intensity={1.5} />
      <directionalLight
        position={[15, 20, 10]}
        intensity={2}
      />

      {/* Ground */}
      <mesh
        rotation={[-Math.PI / 2, 0, 0]}
        position={[15, -0.15, 10]}
      >
        <planeGeometry args={[30, 20]} />
        <meshStandardMaterial color="#d6e6d0" />
      </mesh>

      {/* Grid */}
      <gridHelper
        args={[30, 30]}
        position={[15, -0.08, 10]}
      />

      {/* Classrooms */}
     
        <Room
        name="Classroom A"
        x={1}
        z={1}
        width={8}
        depth={6}
        height={3}
        color="#93c5fd"
        doorSide="SOUTH"
        />


      <Room
        name="Classroom B"
        x={10}
        z={1}
        width={8}
        depth={6}
        color="#fcd34d"
        doorSide="SOUTH"
      />

      {/* Library */}
      
        <Room
        name="Library"
        x={20}
        z={1}
        width={8}
        depth={6}
        height={3}
        color="#86efac"
        doorSide="SOUTH"
        windowSide="NORTH"
        />


      {/* Hallway */}
      <mesh position={[14.5, 0, 9.5]}>
        <boxGeometry args={[27, 0.1, 3]} />
        <meshStandardMaterial color="#cbd5e1" />
      </mesh>

      {/* Camera controls */}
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
