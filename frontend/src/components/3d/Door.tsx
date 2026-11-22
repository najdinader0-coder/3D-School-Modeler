
import { useRef } from "react";
import { useFrame } from "@react-three/fiber";
import { Group, Vector3 } from "three";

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

  const doorRef = useRef<Group>(null);
  const hingeRef = useRef<Group>(null);
  const worldPosition = useRef(new Vector3());

  // Automatically open when the player approaches
  useFrame(({ camera }, delta) => {
    if (!doorRef.current || !hingeRef.current) return;

    doorRef.current.getWorldPosition(
      worldPosition.current
    );

    const distance = Math.hypot(
      camera.position.x - worldPosition.current.x,
      camera.position.z - worldPosition.current.z
    );

    // Player's eye level in Walk Mode is 1.65
    const isWalking =
      camera.position.y > 0.8 &&
      camera.position.y < 2.2;

    const shouldOpen = isWalking && distance < 2.2;

    const targetRotation = shouldOpen
      ? Math.PI / 2
      : 0;

    // Smoothly rotate the door
    const smoothing = 1 - Math.exp(-5 * delta);

    hingeRef.current.rotation.y +=
      (targetRotation - hingeRef.current.rotation.y) *
      smoothing;
  });

  return (
    <group
      ref={doorRef}
      position={position}
      rotation={[0, rotationY, 0]}
    >
      {/* Door pivot: rotate panel around left hinge */}
      <group
        ref={hingeRef}
        position={[-width / 2, 0, 0]}
      >
        {/* Brown door panel */}
        <mesh position={[width / 2, height / 2, 0]}>
          <boxGeometry args={[width, height, 0.08]} />
          <meshStandardMaterial color="#9b6a3d" />
        </mesh>

        {/* Door handle */}
        <mesh position={[width - 0.2, 1, 0.07]}>
          <sphereGeometry args={[0.07, 16, 16]} />
          <meshStandardMaterial
            color="#facc15"
            metalness={0.6}
          />
        </mesh>
      </group>

      {/* Left and right door frames */}
      {[-1, 1].map((side) => (
        <mesh
          key={side}
          position={[
            side * (width / 2 + 0.05),
            height / 2,
            0,
          ]}
        >
          <boxGeometry args={[0.1, height + 0.1, 0.15]} />
          <meshStandardMaterial color="#e5e7eb" />
        </mesh>
      ))}

      {/* Top door frame */}
      <mesh position={[0, height + 0.05, 0]}>
        <boxGeometry args={[width + 0.2, 0.1, 0.15]} />
        <meshStandardMaterial color="#e5e7eb" />
      </mesh>
    </group>
  );
}
