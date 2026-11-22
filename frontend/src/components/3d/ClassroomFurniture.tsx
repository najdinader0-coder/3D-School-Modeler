
import Desk from "./Desk";
import Chair from "./Chair";

type ClassroomFurnitureProps = {
  x: number;
  z: number;
  width: number;
  depth: number;
};

// Same dimensions used by Student 1's Python renderer
const WALL_THICKNESS = 0.2;

const DESK_W = 1.0;
const DESK_D = 0.6;
const DESK_H = 0.75;

const TEACHER_DESK_W = 1.6;
const TEACHER_DESK_D = 0.7;

const CHAIR_D = 0.45;

const COL_PITCH = 1.6;
const ROW_PITCH = 1.4;

export default function ClassroomFurniture({
  x,
  z,
  width,
  depth,
}: ClassroomFurnitureProps) {
  // Calculate usable classroom space
  const t = Math.min(
    WALL_THICKNESS,
    width / 3,
    depth / 3
  );

  const x0 = x + t + 0.5;
  const x1 = x + width - t - 0.5;

  const z0 = z + t + 0.5;
  const z1 = z + depth - t - 0.5;

  // Do not add furniture if the room is too small
  if (
    x1 - x0 < TEACHER_DESK_W ||
    z1 - z0 < 2.0
  ) {
    return null;
  }

  // Teacher's desk position
  const centerX = (x0 + x1) / 2;
  const teacherZ = z0 + TEACHER_DESK_D / 2;

  // Calculate number of desk columns
  const columns =
    Math.floor((x1 - x0 - DESK_W) / COL_PITCH) + 1;

  const firstX =
    centerX - ((columns - 1) * COL_PITCH) / 2;

  // Calculate student desk rows
  const rows: number[] = [];

  let rowZ =
    z0 + TEACHER_DESK_D + 0.8 + DESK_D / 2;

  while (rowZ + 0.75 <= z1 - 0.5) {
    rows.push(rowZ);
    rowZ += ROW_PITCH;
  }

  return (
    <group>
      {/* Teacher's desk */}
      <Desk
        x={centerX}
        z={teacherZ}
        width={TEACHER_DESK_W}
        depth={TEACHER_DESK_D}
        height={DESK_H}
      />

      {/* Student desks and chairs */}
      {rows.flatMap((deskZ, rowIndex) =>
        Array.from({ length: columns }, (_, colIndex) => {
          const deskX =
            firstX + colIndex * COL_PITCH;

          const chairZ =
            deskZ +
            DESK_D / 2 +
            CHAIR_D / 2 -
            0.05;

          return (
            <group key={`${rowIndex}-${colIndex}`}>
              {/* Student desk */}
              <Desk
                x={deskX}
                z={deskZ}
                width={DESK_W}
                depth={DESK_D}
                height={DESK_H}
              />

              {/* Student chair */}
              <Chair
                x={deskX}
                z={chairZ}
              />
            </group>
          );
        })
      )}
    </group>
  );
}
