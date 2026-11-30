
import type {
  SchoolModel,
  WallSide,
} from "../types/school";
import {
  getLabLayout,
  getLibraryLayout,
  getOfficeLayout,
  type FurnitureItem,
} from "../components/3d/furnitureLayouts";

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


/**
 * Generate collision boundaries for classroom furniture.
 * Uses the same arrangement as the Python backend.
 */
export function buildFurnitureColliders(
  school: SchoolModel
): WallCollider[] {
  const colliders: WallCollider[] = [];

  const WALL_T = 0.2;

  const DESK_W = 1.0;
  const DESK_D = 0.6;

  const TEACHER_DESK_W = 1.6;
  const TEACHER_DESK_D = 0.7;

  const CHAIR_W = 0.45;
  const CHAIR_D = 0.45;

  const COL_PITCH = 1.6;
  const ROW_PITCH = 1.4;

  // Add a rectangular furniture collision boundary
  const addFurniture = (
    x: number,
    z: number,
    width: number,
    depth: number
  ) => {
    colliders.push({
      minX: x - width / 2,
      maxX: x + width / 2,
      minZ: z - depth / 2,
      maxZ: z + depth / 2,
    });
  };

  for (const room of school.rooms) {
    const doorSides = school.openings
      .filter((opening) => opening.roomId === room.id && opening.type === "door")
      .map((opening) => opening.side);

    const addNewFurniture = (items: FurnitureItem[]) => {
      items.filter((item) => item.blocksPlayer !== false).forEach((item) =>
        addFurniture(item.x, item.z, item.width, item.depth)
      );
    };

    if (room.type === "office") {
      addNewFurniture(getOfficeLayout(room, doorSides));
      continue;
    }
    if (room.type === "lab") {
      addNewFurniture(getLabLayout(room, doorSides));
      continue;
    }
    if (room.type === "library") {
      addNewFurniture(getLibraryLayout(room, doorSides));
      continue;
    }
    // Existing classroom furniture arrangement is unchanged.
    if (room.type !== "classroom") continue;

    const { x, z, width, depth } = room;

    const t = Math.min(
      WALL_T,
      width / 3,
      depth / 3
    );

    const x0 = x + t + 0.5;
    const x1 = x + width - t - 0.5;

    const z0 = z + t + 0.5;
    const z1 = z + depth - t - 0.5;

    if (
      x1 - x0 < TEACHER_DESK_W ||
      z1 - z0 < 2.0
    ) {
      continue;
    }

    const centerX = (x0 + x1) / 2;

    // Teacher's desk
    addFurniture(
      centerX,
      z0 + TEACHER_DESK_D / 2,
      TEACHER_DESK_W,
      TEACHER_DESK_D
    );

    // Calculate desk columns
    const columns =
      Math.floor(
        (x1 - x0 - DESK_W) / COL_PITCH
      ) + 1;

    const firstX =
      centerX -
      ((columns - 1) * COL_PITCH) / 2;

    // Calculate furniture rows
    let rowZ =
      z0 + TEACHER_DESK_D + 0.8 + DESK_D / 2;

    while (rowZ + 0.75 <= z1 - 0.5) {
      for (let col = 0; col < columns; col++) {
        const deskX = firstX + col * COL_PITCH;

        // Student desk
        addFurniture(
          deskX,
          rowZ,
          DESK_W,
          DESK_D
        );

        // Chair behind the desk
        const chairZ =
          rowZ + DESK_D / 2 + CHAIR_D / 2 - 0.05;

        addFurniture(
          deskX,
          chairZ,
          CHAIR_W,
          CHAIR_D
        );
      }

      rowZ += ROW_PITCH;
    }
  }

  return colliders;
}
