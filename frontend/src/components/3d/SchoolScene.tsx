
import { OrbitControls } from "@react-three/drei";
import Room from "./Room";
import ClassroomFurniture from "./ClassroomFurniture";
import OfficeFurniture from "./OfficeFurniture";
import LabFurniture from "./LabFurniture";
import LibraryFurniture from "./LibraryFurniture";
import FirstPersonController from "./FirstPersonController";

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

// Camera modes
export type ViewMode = "orbit" | "walk";

type SchoolSceneProps = {
  school?: SchoolModel;
  viewMode?: ViewMode;
};

export default function SchoolScene({
  school = sampleSchool,
  viewMode = "orbit",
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

      {/* Generate school dynamically */}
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
              <meshStandardMaterial
                color={roomColors.hallway}
              />
            </mesh>
          );
        }

        return (
          <group key={room.id}>
            {/* Room with walls, doors, and windows */}
            <Room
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

            {/* Automatically add furniture to classrooms */}
            {room.type === "classroom" && (
              <ClassroomFurniture
                x={room.x}
                z={room.z}
                width={room.width}
                depth={room.depth}
              />
            )}
            {room.type === "office" && (
              <OfficeFurniture {...room} doorSides={doorSides} />
            )}
            {room.type === "lab" && (
              <LabFurniture {...room} doorSides={doorSides} />
            )}
            {room.type === "library" && (
              <LibraryFurniture {...room} doorSides={doorSides} />
            )}
          </group>
        );
      })}

      {/* Camera controls */}
      {viewMode === "orbit" ? (
        <OrbitControls
          makeDefault
          target={[
            school.width / 2,
            0,
            school.depth / 2,
          ]}
          minDistance={5}
          maxDistance={80}
          maxPolarAngle={Math.PI / 2.1}
        />
      ) : (
        <FirstPersonController school={school} />
      )}
    </>
  );
}
