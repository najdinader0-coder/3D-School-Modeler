import { DoubleSide } from "three";

type WindowProps = {
  position: [number, number, number];
  rotationY?: number;
};

export default function Window({
  position,
  rotationY = 0,
}: WindowProps) {
  const width = 1.8;
  const height = 1.2;
  const frameThickness = 0.1;

  return (
    <group position={position} rotation={[0, rotationY, 0]}>
      {/* Transparent glass */}
      <mesh>
        <boxGeometry args={[width, height, 0.04]} />
        <meshStandardMaterial
          color="#8bd5f7"
          transparent
          opacity={0.45}
          metalness={0.1}
          roughness={0.1}
          side={DoubleSide}
          depthWrite={false}
        />
      </mesh>

      {/* Left and right window frames */}
      {[-1, 1].map((side) => (
        <mesh
          key={side}
          position={[side * width / 2, 0, 0]}
        >
          <boxGeometry
            args={[frameThickness, height + frameThickness, 0.12]}
          />
          <meshStandardMaterial color="#f8fafc" />
        </mesh>
      ))}

      {/* Top and bottom window frames */}
      {[-1, 1].map((side) => (
        <mesh
          key={side}
          position={[0, side * height / 2, 0]}
        >
          <boxGeometry
            args={[width + frameThickness, frameThickness, 0.12]}
          />
          <meshStandardMaterial color="#f8fafc" />
        </mesh>
      ))}

      {/* Center window divider */}
      <mesh>
        <boxGeometry args={[0.06, height, 0.13]} />
        <meshStandardMaterial color="#f8fafc" />
      </mesh>
    </group>
  );
}
