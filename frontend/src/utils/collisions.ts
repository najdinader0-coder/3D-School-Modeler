
import type {
  SchoolModel,
  WallSide,
} from "../types/school";

export type WallCollider = {
  minX: number;
  maxX: number;
  minZ: number;
  maxZ: number;
};

const WALL_THICKNESS = 0.15;
export const PLAYER_RADIUS = 0.22;

const SIDES: WallSide[] = [
  "NORTH",
  "SOUTH",
  "EAST",
  "WEST",
];

export function buildWallColliders(
  school: SchoolModel
): WallCollider[] {
  const colliders: WallCollider[] = [];

  for (const room of school.rooms) {
    if (room.type === "hallway") continue;

    const x0 = room.x;
    const x1 = room.x + room.width;
    const z0 = room.z;
    const z1 = room.z + room.depth;

    for (const side of SIDES) {
      const horizontal =
        side === "NORTH" || side === "SOUTH";

      const start = horizontal ? x0 : z0;
      const end = horizontal ? x1 : z1;

      const hasDoor = school.openings.some(
        (opening) =>
          opening.roomId === room.id &&
          opening.type === "door" &&
          opening.side === side
      );

      const addSegment = (a: number, b: number) => {
        if (b <= a) return;

        const half = WALL_THICKNESS / 2;

        if (horizontal) {
          const z = side === "NORTH" ? z0 : z1;

          colliders.push({
            minX: a,
            maxX: b,
            minZ: z - half,
            maxZ: z + half,
          });
        } else {
          const x = side === "WEST" ? x0 : x1;

          colliders.push({
            minX: x - half,
            maxX: x + half,
            minZ: a,
            maxZ: b,
          });
        }
      };

      if (hasDoor) {
        const length = end - start;
        const doorWidth = Math.min(
          1.2,
          length * 0.6
        );

        const center = (start + end) / 2;

        // Leave an opening for the doorway
        addSegment(
          start,
          center - doorWidth / 2
        );

        addSegment(
          center + doorWidth / 2,
          end
        );
      } else {
        // Windows still block player movement
        addSegment(start, end);
      }
    }
  }

  return colliders;
}

export function canPlayerMove(
  x: number,
  z: number,
  school: SchoolModel,
  colliders: WallCollider[]
): boolean {
  const radius = PLAYER_RADIUS;

  // Prevent leaving school boundaries
  if (
    x < radius ||
    z < radius ||
    x > school.width - radius ||
    z > school.depth - radius
  ) {
    return false;
  }

  // Check collisions against wall segments
  for (const wall of colliders) {
    const closestX = Math.max(
      wall.minX,
      Math.min(x, wall.maxX)
    );

    const closestZ = Math.max(
      wall.minZ,
      Math.min(z, wall.maxZ)
    );

    const dx = x - closestX;
    const dz = z - closestZ;

    if (dx * dx + dz * dz < radius * radius) {
      return false;
    }
  }

  return true;
}
