import { getLabLayout, type FurnitureItem } from "./furnitureLayouts";
import type { WallSide } from "../../types/school";

type Props = { x: number; z: number; width: number; depth: number; doorSides: WallSide[] };
function Stool({ item }: { item: FurnitureItem }) { return <group position={[item.x, 0, item.z]}><mesh position={[0, .48, 0]}><cylinderGeometry args={[.25, .25, .08, 12]} /><meshStandardMaterial color="#0f766e" /></mesh><mesh position={[0, .24, 0]}><cylinderGeometry args={[.06, .06, .48, 8]} /><meshStandardMaterial color="#475569" /></mesh><mesh position={[0, .035, 0]}><cylinderGeometry args={[.22, .22, .07, 12]} /><meshStandardMaterial color="#475569" /></mesh></group>; }
function Flask({ x, z }: { x: number; z: number }) { return <group position={[x, .88, z]}><mesh><sphereGeometry args={[.12, 12, 8]} /><meshStandardMaterial color="#38bdf8" transparent opacity={.75} /></mesh><mesh position={[0, .15, 0]}><cylinderGeometry args={[.045, .045, .22, 8]} /><meshStandardMaterial color="#e0f2fe" /></mesh></group>; }
export default function LabFurniture(props: Props) { return <group>{getLabLayout(props, props.doorSides).map((item, index) => {
  if (item.kind === "stool") return <Stool item={item} key={index} />;
  if (item.kind === "cabinet") return <group key={index} position={[item.x, 0, item.z]}><mesh position={[0, .75, 0]}><boxGeometry args={[item.width, 1.5, item.depth]} /><meshStandardMaterial color="#64748b" /></mesh><mesh position={[0, 1.12, item.depth / 2 + .01]}><boxGeometry args={[item.width * .7, .04, .03]} /><meshStandardMaterial color="#dbeafe" /></mesh></group>;
  return <group key={index} position={[item.x, 0, item.z]}><mesh position={[0, .76, 0]}><boxGeometry args={[item.width, .12, item.depth]} /><meshStandardMaterial color="#94a3b8" /></mesh>{[-1,1].flatMap(a => [-1,1].map(b => <mesh key={`${a}-${b}`} position={[a*(item.width/2-.1), .37, b*(item.depth/2-.1)]}><boxGeometry args={[.09,.74,.09]} /><meshStandardMaterial color="#475569" /></mesh>))}<Flask x={-.45} z={0} /><Flask x={.35} z={.15} /></group>;
})}</group>; }
