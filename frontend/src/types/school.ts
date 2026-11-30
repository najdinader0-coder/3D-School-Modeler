export type RoomType =
  | "classroom"
  | "library"
  | "lab"
  | "office"
  | "hallway";

export type WallSide =
  | "NORTH"
  | "SOUTH"
  | "EAST"
  | "WEST";

export interface SchoolRoom {
  id: string;
  type: RoomType;
  x: number;
  z: number;
  width: number;
  depth: number;
  height: number;
}

export interface Opening {
  type: "door" | "window";
  roomId: string;
  side: WallSide;
}

export interface SchoolModel {
  name: string;
  width: number;
  depth: number;
  rooms: SchoolRoom[];
  openings: Opening[];
}
