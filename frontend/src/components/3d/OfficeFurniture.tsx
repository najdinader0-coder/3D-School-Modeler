import { getOfficeLayout, type FurnitureItem } from "./furnitureLayouts";
import type { WallSide } from "../../types/school";

type Props = { x: number; z: number; width: number; depth: number; doorSides: WallSide[] };

function Chair({ item, color = "#334155" }: { item: FurnitureItem; color?: string }) {
  return <group position={[item.x, 0, item.z]}>
    <mesh position={[0, 0.45, 0]}><boxGeometry args={[item.width, 0.1, item.depth]} /><meshStandardMaterial color={color} /></mesh>
    <mesh position={[0, 0.72, item.depth / 2 - 0.035]}><boxGeometry args={[item.width, 0.55, 0.07]} /><meshStandardMaterial color={color} /></mesh>
    {[-1, 1].flatMap(a => [-1, 1].map(b => <mesh key={`${a}-${b}`} position={[a * (item.width / 2 - .06), .22, b * (item.depth / 2 - .06)]}><boxGeometry args={[.07, .44, .07]} /><meshStandardMaterial color="#1e293b" /></mesh>))}
  </group>;
}

export default function OfficeFurniture(props: Props) {
  return <group>{getOfficeLayout(props, props.doorSides).map((item, index) => {
    if (item.kind === "chair") return <Chair item={item} key={index} />;
    if (item.kind === "cabinet") return <group key={index} position={[item.x, 0, item.z]}><mesh position={[0, .75, 0]}><boxGeometry args={[item.width, 1.5, item.depth]} /><meshStandardMaterial color="#64748b" /></mesh><mesh position={[0, 1.15, item.depth / 2 + .006]}><boxGeometry args={[item.width * .72, .035, .025]} /><meshStandardMaterial color="#cbd5e1" /></mesh></group>;
    return <group key={index} position={[item.x, 0, item.z]}>
      <mesh position={[0, .73, 0]}><boxGeometry args={[item.width, .12, item.depth]} /><meshStandardMaterial color="#6b4226" /></mesh>
      {[-1, 1].flatMap(a => [-1, 1].map(b => <mesh key={`${a}-${b}`} position={[a * (item.width / 2 - .12), .35, b * (item.depth / 2 - .12)]}><boxGeometry args={[.1, .7, .1]} /><meshStandardMaterial color="#4b2e1b" /></mesh>))}
      <mesh position={[0, 1.03, -.12]}><boxGeometry args={[.58, .38, .07]} /><meshStandardMaterial color="#1e293b" /></mesh>
      <mesh position={[0, .83, .2]}><boxGeometry args={[.52, .035, .18]} /><meshStandardMaterial color="#111827" /></mesh>
    </group>;
  })}</group>;
}
