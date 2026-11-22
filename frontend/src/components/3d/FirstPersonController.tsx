import { useEffect, useRef } from "react";
import { useFrame, useThree } from "@react-three/fiber";
import { PointerLockControls } from "@react-three/drei";
import { Vector3 } from "three";

const WALK_SPEED = 4;
const PLAYER_HEIGHT = 1.65;

export default function FirstPersonController() {
  const { camera } = useThree();

  const keys = useRef<Set<string>>(new Set());
  const isLocked = useRef(false);

  const forward = useRef(new Vector3());
  const right = useRef(new Vector3());
  const movement = useRef(new Vector3());

  // Start the player inside the main hallway
  useEffect(() => {
    camera.position.set(15, PLAYER_HEIGHT, 9.5);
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
  }, [camera]);

  // Update player movement every frame
  useFrame((_, delta) => {
    if (!isLocked.current) return;

    const pressed = keys.current;

    camera.getWorldDirection(forward.current);
    forward.current.y = 0;
    forward.current.normalize();

    right.current.crossVectors(
      forward.current,
      new Vector3(0, 1, 0)
    ).normalize();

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

    if (movement.current.lengthSq() > 0) {
      movement.current.normalize();

      camera.position.addScaledVector(
        movement.current,
        WALK_SPEED * Math.min(delta, 0.05)
      );
    }

    // Keep camera at standing eye height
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
