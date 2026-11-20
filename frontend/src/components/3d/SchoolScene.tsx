import { OrbitControls } from "@react-three/drei";
import Room from "./Room";

import { sampleSchool } from "../../data/sampleSchool";
import type { SchoolModel, RoomType } from "../../types/school";

// Colors for different room types
const roomColors: Record<RoomType, string> = {
  classroom: "#93c5fd",
  library: "#86efac",
  lab: "#fcd34d",
  office: "#f9a8d4",
  hallway: "#cbd5e1",
};

type SchoolSceneProps = {
  school?: SchoolModel;
};

export default function SchoolScene({
  school = sampleSchool,
}: SchoolSceneProps) {
  return (
    <>
      {/* Lighting */}
      <ambientLight intensity={1.5} />

      <directionalLight
        position={[15, 20, 10]}
        intensity={2}
      />

      {/* School ground */}
      <mesh
        rotation={[-Math.PI / 2, 0, 0]}
        position={[
          school.width / 2,
          -0.15,
          school.depth / 2,
        ]}
      >
        <planeGeometry
          args={[school.width, school.depth]}
        />
        <meshStandardMaterial color="#d6e6d0" />
      </mesh>

      {/* Grid */}
      <gridHelper
        args={[Math.max(school.width, school.depth), 30]}
        position={[
          school.width / 2,
          -0.08,
          school.depth / 2,
        ]}
      />

      {/* Generate all rooms dynamically */}
      {school.rooms.map((room) => {
        // Find all doors belonging to this room
        const doorSides = school.openings
          .filter(
            (opening) =>
              opening.roomId === room.id &&
              opening.type === "door"
          )
          .map((opening) => opening.side);

        // Find all windows belonging to this room
        const windowSides = school.openings
          .filter(
            (opening) =>
              opening.roomId === room.id &&
              opening.type === "window"
          )
          .map((opening) => opening.side);

        // Hallways are open corridors without walls
        if (room.type === "hallway") {
          return (
            <mesh
              key={room.id}
              position={[
                room.x + room.width / 2,
                0,
                room.z + room.depth / 2,
              ]}
            >
              <boxGeometry
                args={[room.width, 0.1, room.depth]}
              />
              <meshStandardMaterial color={roomColors.hallway} />
            </mesh>
          );
        }

        // Generate classrooms, labs, libraries, and offices
        return (
          <Room
            key={room.id}
            name={room.id}
            x={room.x}
            z={room.z}
            width={room.width}
            depth={room.depth}
            height={room.height}
            color={roomColors[room.type]}
            doorSides={doorSides}
            windowSides={windowSides}
          />
        );
      })}

      {/* Camera controls */}
      <OrbitControls
        makeDefault
        target={[school.width / 2, 0, school.depth / 2]}
        minDistance={5}
        maxDistance={80}
        maxPolarAngle={Math.PI / 2.1}
      />
    </>
  );
}
