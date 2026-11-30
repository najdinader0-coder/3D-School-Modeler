
type ChairProps = {
  x: number;
  z: number;
};

export default function Chair({ x, z }: ChairProps) {
  const width = 0.45;
  const depth = 0.45;
  const seatHeight = 0.45;
  const backHeight = 0.9;

  const seatThickness = 0.06;
  const legThickness = 0.05;

  return (
    <group position={[x, 0, z]}>
      {/* Chair seat */}
      <mesh
        position={[
          0,
          seatHeight - seatThickness / 2,
          0,
        ]}
      >
        <boxGeometry args={[width, seatThickness, depth]} />
        <meshStandardMaterial color="#3b6ea5" />
      </mesh>

      {/* Chair backrest - facing north */}
      <mesh
        position={[
          0,
          (seatHeight + backHeight) / 2,
          depth / 2 - 0.025,
        ]}
      >
        <boxGeometry
          args={[width, backHeight - seatHeight, 0.05]}
        />
        <meshStandardMaterial color="#3b6ea5" />
      </mesh>

      {/* Four chair legs */}
      {[-1, 1].flatMap((sideX) =>
        [-1, 1].map((sideZ) => (
          <mesh
            key={`${sideX}-${sideZ}`}
            position={[
              sideX * (width / 2 - 0.06),
              (seatHeight - seatThickness) / 2,
              sideZ * (depth / 2 - 0.06),
            ]}
          >
            <boxGeometry
              args={[
                legThickness,
                seatHeight - seatThickness,
                legThickness,
              ]}
            />
            <meshStandardMaterial color="#3b6ea5" />
          </mesh>
        ))
      )}
    </group>
  );
}
