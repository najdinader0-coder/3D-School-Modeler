type DoorProps = {
  position: [number, number, number];
  rotationY?: number;
};

export default function Door({
  position,
  rotationY = 0,
}: DoorProps) {
  const width = 1.2;
  const height = 2.1;

  return (
    <group position={position} rotation={[0, rotationY, 0]}>
      {/* Door panel */}
      <mesh position={[0, height / 2, 0]}>
        <boxGeometry args={[width, height, 0.08]} />
        <meshStandardMaterial color="#9b6a3d" />
      </mesh>

      {/* Left frame */}
      <mesh position={[-width / 2 - 0.05, height / 2, 0]}>
        <boxGeometry args={[0.1, height + 0.1, 0.15]} />
        <meshStandardMaterial color="#e5e7eb" />
      </mesh>

      {/* Right frame */}
      <mesh position={[width / 2 + 0.05, height / 2, 0]}>
        <boxGeometry args={[0.1, height + 0.1, 0.15]} />
        <meshStandardMaterial color="#e5e7eb" />
      </mesh>

      {/* Top frame */}
      <mesh position={[0, height + 0.05, 0]}>
        <boxGeometry args={[width + 0.2, 0.1, 0.15]} />
        <meshStandardMaterial color="#e5e7eb" />
      </mesh>

      {/* Door handle */}
      <mesh position={[width / 2 - 0.2, 1, 0.07]}>
        <sphereGeometry args={[0.07, 16, 16]} />
        <meshStandardMaterial color="#facc15" metalness={0.6} />
      </mesh>
    </group>
  );
}
