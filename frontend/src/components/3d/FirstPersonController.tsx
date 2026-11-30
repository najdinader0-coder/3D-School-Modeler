
import { useEffect, useMemo, useRef } from "react";
import { useFrame, useThree } from "@react-three/fiber";
import { PointerLockControls } from "@react-three/drei";
import { Vector3 } from "three";

import type { SchoolModel } from "../../types/school";
import {
  buildWallColliders,
  buildFurnitureColliders,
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
  const up = useRef(new Vector3(0, 1, 0));

  // Generate wall and furniture collision boundaries
  const colliders = useMemo(() => {
    const walls = buildWallColliders(school);
    const furniture = buildFurnitureColliders(school);

    return [...walls, ...furniture];
  }, [school]);

  // Initialize the player and keyboard events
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

    const handleBlur = () => {
      keys.current.clear();
    };

    window.addEventListener("keydown", handleKeyDown);
    window.addEventListener("keyup", handleKeyUp);
    window.addEventListener("blur", handleBlur);

    return () => {
      window.removeEventListener("keydown", handleKeyDown);
      window.removeEventListener("keyup", handleKeyUp);
      window.removeEventListener("blur", handleBlur);
    };
  }, [camera, school]);

  // First-person movement
  useFrame((_, delta) => {
    if (!isLocked.current) return;

    const pressed = keys.current;

    // Camera forward direction
    camera.getWorldDirection(forward.current);

    forward.current.y = 0;
    forward.current.normalize();

    // Camera right direction
    right.current
      .crossVectors(
        forward.current,
        up.current
      )
      .normalize();

    movement.current.set(0, 0, 0);

    // WASD movement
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

    // Prevent faster diagonal movement
    movement.current.normalize();

    const distance =
      WALK_SPEED * Math.min(delta, 0.05);

    const newX =
      camera.position.x +
      movement.current.x * distance;

    const newZ =
      camera.position.z +
      movement.current.z * distance;

    // Check X movement against walls and furniture
    if (
      canPlayerMove(
        newX,
        camera.position.z,
        school,
        colliders
      )
    ) {
      camera.position.x = newX;
    }

    // Check Z movement against walls and furniture
    if (
      canPlayerMove(
        camera.position.x,
        newZ,
        school,
        colliders
      )
    ) {
      camera.position.z = newZ;
    }

    // Keep player at standing height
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
