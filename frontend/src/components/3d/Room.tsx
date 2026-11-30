import { Billboard, Text } from "@react-three/drei";
import Door from "./Door";
import Window from "./Window";

type WallSide = "NORTH" | "SOUTH" | "EAST" | "WEST";

export type RoomProps = {
  name: string;
  x: number;
  z: number;
  width: number;
  depth: number;
  height?: number;
  color: string;
  doorSides?: WallSide[];
  windowSides?: WallSide[];
};

type WallProps = {
  length: number;
  height: number;
  hasDoor: boolean;
  hasWindow: boolean;
};

function Wall({
  length,
  height,
  hasDoor,
  hasWindow,
}: WallProps) {
  const thickness = 0.15;
  const wallColor = "#dce4ec";

  // Door opening
  if (hasDoor) {
    const doorWidth = Math.min(1.2, length * 0.6);
    const doorHeight = Math.min(2.1, height * 0.8);

    const sideWidth = (length - doorWidth) / 2;
    const topHeight = height - doorHeight;

    return (
      <group>
        {[-1, 1].map((side) => (
          <mesh
            key={side}
            position={[
              side * (doorWidth / 2 + sideWidth / 2),
              height / 2,
              0,
            ]}
          >
            <boxGeometry args={[sideWidth, height, thickness]} />
            <meshStandardMaterial color={wallColor} />
          </mesh>
        ))}

        {/* Wall above the door */}
        <mesh position={[0, doorHeight + topHeight / 2, 0]}>
          <boxGeometry args={[doorWidth, topHeight, thickness]} />
          <meshStandardMaterial color={wallColor} />
        </mesh>

        <group scale={[doorWidth / 1.2, doorHeight / 2.1, 1]}>
          <Door position={[0, 0, 0]} />
        </group>
      </group>
    );
  }

  // Window opening
  if (hasWindow) {
    const windowWidth = Math.min(1.8, length * 0.6);
    const windowHeight = Math.min(1.2, height * 0.4);
    const bottomHeight = Math.min(1, (height - windowHeight) / 2);

    const sideWidth = (length - windowWidth) / 2;
    const topHeight = height - bottomHeight - windowHeight;
    const windowY = bottomHeight + windowHeight / 2;

    return (
      <group>
        {/* Left and right sections */}
        {[-1, 1].map((side) => (
          <mesh
            key={side}
            position={[
              side * (windowWidth / 2 + sideWidth / 2),
              height / 2,
              0,
            ]}
          >
            <boxGeometry args={[sideWidth, height, thickness]} />
            <meshStandardMaterial color={wallColor} />
          </mesh>
        ))}

        {/* Wall below window */}
        <mesh position={[0, bottomHeight / 2, 0]}>
          <boxGeometry args={[windowWidth, bottomHeight, thickness]} />
          <meshStandardMaterial color={wallColor} />
        </mesh>

        {/* Wall above window */}
        <mesh
          position={[0, bottomHeight + windowHeight + topHeight / 2, 0]}
        >
          <boxGeometry args={[windowWidth, topHeight, thickness]} />
          <meshStandardMaterial color={wallColor} />
        </mesh>

        {/* Glass window and frame */}
        <group
          position={[0, windowY, 0]}
          scale={[windowWidth / 1.8, windowHeight / 1.2, 1]}
        >
          <Window position={[0, 0, 0]} />
        </group>
      </group>
    );
  }

  // Normal solid wall
  return (
    <mesh position={[0, height / 2, 0]}>
      <boxGeometry args={[length, height, thickness]} />
      <meshStandardMaterial color={wallColor} />
    </mesh>
  );
}

export default function Room({
  name,
  x,
  z,
  width,
  depth,
  height = 3,
  color,
  doorSides = [],
  windowSides = [],
}: RoomProps) {
  const sides: WallSide[] = ["NORTH", "SOUTH", "WEST", "EAST"];

  return (
    <group position={[x + width / 2, 0, z + depth / 2]}>
      {/* Room floor */}
      <mesh>
        <boxGeometry args={[width, 0.1, depth]} />
        <meshStandardMaterial color={color} />
      </mesh>

      {/* All four walls */}
      {sides.map((side) => {
        const isHorizontal = side === "NORTH" || side === "SOUTH";

        const position: [number, number, number] =
          side === "NORTH"
            ? [0, 0, -depth / 2]
            : side === "SOUTH"
              ? [0, 0, depth / 2]
              : side === "WEST"
                ? [-width / 2, 0, 0]
                : [width / 2, 0, 0];

        return (
          <group
            key={side}
            position={position}
            rotation={[0, isHorizontal ? 0 : Math.PI / 2, 0]}
          >
           <Wall
             length={isHorizontal ? width : depth}
             height={height}
             hasDoor={doorSides.includes(side)}
             hasWindow={
                windowSides.includes(side) && !doorSides.includes(side)
             }
           />
          </group>
        );
      })}

      {/* 3D room label */}
      <Billboard position={[0, height + 0.7, 0]} follow>
        <mesh position={[0, 0, -0.02]}>
          <planeGeometry args={[3.8, 0.8]} />
          <meshBasicMaterial
            color="white"
            depthTest={false}
            depthWrite={false}
          />
        </mesh>

        <Text
          position={[0, 0, 0.03]}
          fontSize={0.4}
          color="#172033"
          anchorX="center"
          anchorY="middle"
          maxWidth={3.5}
        >
          {name}
        </Text>
      </Billboard>
    </group>
  );
}
