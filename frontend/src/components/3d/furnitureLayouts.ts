import type { SchoolRoom, WallSide } from "../../types/school";

export type FurnitureKind =
  | "desk"
  | "chair"
  | "cabinet"
  | "bench"
  | "stool"
  | "shelf"
  | "table"
  | "librarianDesk";

export type FurnitureItem = {
  kind: FurnitureKind;
  x: number;
  z: number;
  width: number;
  depth: number;
  rotation?: number;
  blocksPlayer?: boolean;
};

type LayoutRoom = Pick<SchoolRoom, "x" | "z" | "width" | "depth">;

const WALL_GAP = 0.48;

function interior(room: LayoutRoom) {
  return {
    minX: room.x + WALL_GAP,
    maxX: room.x + room.width - WALL_GAP,
    minZ: room.z + WALL_GAP,
    maxZ: room.z + room.depth - WALL_GAP,
  };
}

function doorSide(doorSides: WallSide[]) {
  return doorSides[0] ?? "SOUTH";
}

/**
 * These layouts deliberately keep a broad clear strip at the first doorway.
 * The result is also consumed by collisions.ts, keeping rendered and solid
 * furniture in sync as compiler-provided room sizes change.
 */
export function getOfficeLayout(room: LayoutRoom, doors: WallSide[]): FurnitureItem[] {
  const area = interior(room);
  if (area.maxX - area.minX < 3.8 || area.maxZ - area.minZ < 4.2) return [];

  const side = doorSide(doors);
  const vertical = side === "NORTH" || side === "SOUTH";
  const towardBack = side === "NORTH" || side === "WEST" ? 1 : -1;
  const axisStart = vertical ? area.minZ : area.minX;
  const axisEnd = vertical ? area.maxZ : area.maxX;
  const lateralCenter = vertical
    ? (area.minX + area.maxX) / 2
    : (area.minZ + area.maxZ) / 2;
  const deskAxis = towardBack > 0 ? axisEnd - 0.62 : axisStart + 0.62;
  const at = (axis: number, lateral: number, width: number, depth: number, kind: FurnitureKind, blocksPlayer = true): FurnitureItem =>
    vertical
      ? { kind, x: lateral, z: axis, width, depth, blocksPlayer }
      : { kind, x: axis, z: lateral, width: depth, depth: width, blocksPlayer };

  const items: FurnitureItem[] = [
    at(deskAxis, lateralCenter, 2.35, 0.82, "desk"),
    at(deskAxis + towardBack * 0.78, lateralCenter, 0.62, 0.62, "chair"),
    at(deskAxis - towardBack * 1.02, lateralCenter - 0.72, 0.52, 0.52, "chair"),
    at(deskAxis - towardBack * 1.02, lateralCenter + 0.72, 0.52, 0.52, "chair"),
  ];

  const cabinetLateral = vertical ? area.minX + 0.34 : area.minZ + 0.34;
  const cabinetAxis = towardBack > 0 ? axisStart + 0.75 : axisEnd - 0.75;
  items.push(at(cabinetAxis, cabinetLateral, 0.62, 1.35, "cabinet"));
  return items;
}

export function getLabLayout(room: LayoutRoom, doors: WallSide[]): FurnitureItem[] {
  const area = interior(room);
  const usableWidth = area.maxX - area.minX;
  const usableDepth = area.maxZ - area.minZ;
  if (usableWidth < 3.2 || usableDepth < 3.4) return [];

  // Benches sit beyond the north/south entrance strip; two fit in a normal lab.
  const benchCount = usableWidth >= 6.2 ? 2 : 1;
  const benchWidth = Math.min(2.8, (usableWidth - (benchCount - 1) * 0.7) / benchCount);
  const benchZ = doors.includes("NORTH") ? area.minZ + 2.05 : area.maxZ - 2.05;
  const items: FurnitureItem[] = [];
  for (let index = 0; index < benchCount; index++) {
    const x = area.minX + (index + 0.5) * usableWidth / benchCount;
    items.push({ kind: "bench", x, z: benchZ, width: benchWidth, depth: 1.05 });
    items.push({ kind: "stool", x: x - benchWidth / 2 - 0.38, z: benchZ, width: 0.48, depth: 0.48 });
    items.push({ kind: "stool", x: x + benchWidth / 2 + 0.38, z: benchZ, width: 0.48, depth: 0.48 });
    if (usableDepth >= 5.2) {
      items.push({ kind: "stool", x, z: benchZ + 0.82, width: 0.48, depth: 0.48 });
    }
  }
  items.push({
    kind: "cabinet",
    x: area.maxX - 0.34,
    z: doors.includes("NORTH") ? area.maxZ - 0.85 : area.minZ + 0.85,
    width: 0.62,
    depth: Math.min(1.45, usableDepth / 3),
  });
  return items;
}

export function getLibraryLayout(room: LayoutRoom, doors: WallSide[]): FurnitureItem[] {
  const area = interior(room);
  const usableWidth = area.maxX - area.minX;
  const usableDepth = area.maxZ - area.minZ;
  if (usableWidth < 3.4 || usableDepth < 3.8) return [];

  const shelfDepth = Math.min(2.4, usableDepth - 2.5);
  const shelfZ = doors.includes("SOUTH") ? area.minZ + shelfDepth / 2 + 1.1 : (area.minZ + area.maxZ) / 2;
  const items: FurnitureItem[] = [
    { kind: "shelf", x: area.minX + 0.32, z: shelfZ, width: 0.6, depth: shelfDepth },
  ];
  if (usableWidth >= 5.6) {
    items.push({ kind: "shelf", x: area.maxX - 0.32, z: shelfZ, width: 0.6, depth: shelfDepth });
  }

  const tableZ = doors.includes("SOUTH") ? area.maxZ - 1.1 : area.minZ + 1.1;
  items.push({ kind: "table", x: (area.minX + area.maxX) / 2, z: tableZ, width: Math.min(2.15, usableWidth - 2), depth: 1.05 });
  const table = items[items.length - 1];
  items.push({ kind: "chair", x: table.x - table.width / 2 - 0.36, z: tableZ, width: 0.52, depth: 0.52 });
  items.push({ kind: "chair", x: table.x + table.width / 2 + 0.36, z: tableZ, width: 0.52, depth: 0.52 });
  if (usableDepth >= 5.3) {
    items.push({ kind: "librarianDesk", x: (area.minX + area.maxX) / 2, z: doors.includes("SOUTH") ? area.maxZ - 0.45 : area.minZ + 0.45, width: 1.55, depth: 0.6 });
  }
  return items;
}
