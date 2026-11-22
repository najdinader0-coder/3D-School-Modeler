
import { useEffect, useMemo, useRef } from "react";
import { useFrame, useThree } from "@react-three/fiber";
import { PointerLockControls } from "@react-three/drei";
import { Vector3 } from "three";

import type { SchoolModel } from "../../types/school";
import {
  buildWallColliders,
  canPlayerMove,
} from "../../utils/collisions";

const WALK_SPEED = 4;
const PLAYER_HEIGHT = 1.65;

type FirstPersonControllerProps = {
  school: SchoolModel;
};

export default function FirstPersonController({
  school,
}: FirstPersonControllerProps) {
  const { camera } = useThree();

  const keys = useRef<Set<string>>(new Set());
  const isLocked = useRef(false);

  const forward = useRef(new Vector3());
  const right = useRef(new Vector3());
  const movement = useRef(new Vector3());

  // Generate wall collision boundaries
  const wallColliders = useMemo(
    () => buildWallColliders(school),
    [school]
  );

  // Set initial player position
  useEffect(() => {
    // Start inside the main hallway
    camera.position.set(
      school.width / 2,
      PLAYER_HEIGHT,
      9.5
    );

    camera.rotation.set(0, 0, 0);

    const handleKeyDown = (event: KeyboardEvent) => {
      if (isLocked.current) {
        keys.current.add(event.code);
      }
    };

    const handleKeyUp = (event: KeyboardEvent) => {
      keys.current.delete(event.code);
    };

    window.addEventListener("keydown", handleKeyDown);
    window.addEventListener("keyup", handleKeyUp);

    return () => {
      window.removeEventListener("keydown", handleKeyDown);
      window.removeEventListener("keyup", handleKeyUp);
    };
  }, [camera, school]);

  // Update player movement
  useFrame((_, delta) => {
    if (!isLocked.current) return;

    const pressed = keys.current;

    // Get camera forward direction
    camera.getWorldDirection(forward.current);

    forward.current.y = 0;
    forward.current.normalize();

    // Calculate right direction
    right.current
      .crossVectors(
        forward.current,
        new Vector3(0, 1, 0)
      )
      .normalize();

    movement.current.set(0, 0, 0);

    if (pressed.has("KeyW")) {
      movement.current.add(forward.current);
    }

    if (pressed.has("KeyS")) {
      movement.current.sub(forward.current);
    }

    if (pressed.has("KeyD")) {
      movement.current.add(right.current);
    }

    if (pressed.has("KeyA")) {
      movement.current.sub(right.current);
    }

    if (movement.current.lengthSq() === 0) {
      return;
    }

    // Normalize diagonal movement
    movement.current.normalize();

    const distance =
      WALK_SPEED * Math.min(delta, 0.05);

    const newX =
      camera.position.x +
      movement.current.x * distance;

    const newZ =
      camera.position.z +
      movement.current.z * distance;

    // Check X movement separately
    if (
      canPlayerMove(
        newX,
        camera.position.z,
        school,
        wallColliders
      )
    ) {
      camera.position.x = newX;
    }

    // Check Z movement separately
    if (
      canPlayerMove(
        camera.position.x,
        newZ,
        school,
        wallColliders
      )
    ) {
      camera.position.z = newZ;
    }

    // Maintain standing height
    camera.position.y = PLAYER_HEIGHT;
  });

  return (
    <PointerLockControls
      makeDefault
      selector="#start-walk"
      onLock={() => {
        isLocked.current = true;
      }}
      onUnlock={() => {
        isLocked.current = false;
        keys.current.clear();
      }}
    />
  );
}
