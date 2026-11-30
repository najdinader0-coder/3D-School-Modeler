import type { SchoolModel } from "../types/school";

export const sampleSchool: SchoolModel = {
  name: "MySchool",
  width: 30,
  depth: 20,

  rooms: [
    {
      id: "C101",
      type: "classroom",
      x: 1,
      z: 1,
      width: 8,
      depth: 6,
      height: 3,
    },
    {
      id: "C102",
      type: "classroom",
      x: 10,
      z: 1,
      width: 8,
      depth: 6,
      height: 3,
    },
    {
      id: "MainLibrary",
      type: "library",
      x: 20,
      z: 1,
      width: 8,
      depth: 6,
      height: 3,
    },
    {
      id: "MainHall",
      type: "hallway",
      x: 1,
      z: 8,
      width: 27,
      depth: 3,
      height: 3,
    },
    {
      id: "ScienceLab",
      type: "lab",
      x: 1,
      z: 12,
      width: 10,
      depth: 7,
      height: 3,
    },
    {
      id: "Principal",
      type: "office",
      x: 13,
      z: 12,
      width: 7,
      depth: 7,
      height: 3,
    },
  ],

  
openings: [
  { type: "door", roomId: "C101", side: "SOUTH" },
  { type: "door", roomId: "C102", side: "SOUTH" },
  { type: "door", roomId: "MainLibrary", side: "SOUTH" },
  { type: "door", roomId: "ScienceLab", side: "NORTH" },

  // Principal's Office door
  { type: "door", roomId: "Principal", side: "NORTH" },

  { type: "window", roomId: "C101", side: "NORTH" },
  { type: "window", roomId: "MainLibrary", side: "EAST" },
  { type: "window", roomId: "C101", side: "WEST" },
],

};
