import { Billboard, Text } from "@react-three/drei";

export type RoomProps = {
  name: string;
  x: number;
  z: number;
  width: number;
  depth: number;
  color: string;
};

export default function Room({
  name,
  x,
  z,
  width,
  depth,
  color,
}: RoomProps) {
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

      {/* 3D Room Label */}
      <Billboard position={[0, height + 0.7, 0]} follow>

        {/* White label background */}
        <mesh position={[0, 0, -0.02]}>
          <planeGeometry args={[3.8, 0.8]} />
          <meshBasicMaterial
            color="white"
            depthTest={false}
            depthWrite={false}
          />
        </mesh>

        {/* Room name */}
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
