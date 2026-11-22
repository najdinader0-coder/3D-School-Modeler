type DeskProps = {
  x: number;
  z: number;
  width?: number;
  depth?: number;
  height?: number;
};

export default function Desk({
  x,
  z,
  width = 1.0,
  depth = 0.6,
  height = 0.75,
}: DeskProps) {
  const topThickness = 0.08;
  const legThickness = 0.08;

  const legX = width / 2 - 0.1;
  const legZ = depth / 2 - 0.1;

  return (
    <group position={[x, 0, z]}>
      {/* Wooden desktop */}
      <mesh position={[0, height - topThickness / 2, 0]}>
        <boxGeometry args={[width, topThickness, depth]} />
        <meshStandardMaterial color="#8b5a2b" />
      </mesh>

      {/* Four desk legs */}
      {[-1, 1].flatMap((sideX) =>
        [-1, 1].map((sideZ) => (
          <mesh
            key={`${sideX}-${sideZ}`}
            position={[
              sideX * legX,
              (height - topThickness) / 2,
              sideZ * legZ,
            ]}
          >
            <boxGeometry
              args={[
                legThickness,
                height - topThickness,
                legThickness,
              ]}
            />
            <meshStandardMaterial color="#8b5a2b" />
          </mesh>
        ))
      )}
    </group>
  );
}
