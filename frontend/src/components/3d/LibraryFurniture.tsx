import { getLibraryLayout, type FurnitureItem } from "./furnitureLayouts";
import type { WallSide } from "../../types/school";

type Props = { x: number; z: number; width: number; depth: number; doorSides: WallSide[] };
const bookColors = ["#ef4444", "#f59e0b", "#22c55e", "#3b82f6", "#a855f7"];
function Seat({ item }: { item: FurnitureItem }) { return <group position={[item.x, 0, item.z]}><mesh position={[0,.43,0]}><boxGeometry args={[item.width,.1,item.depth]} /><meshStandardMaterial color="#a16207" /></mesh><mesh position={[0,.7,item.depth/2-.03]}><boxGeometry args={[item.width,.52,.06]} /><meshStandardMaterial color="#a16207" /></mesh></group>; }
export default function LibraryFurniture(props: Props) { return <group>{getLibraryLayout(props, props.doorSides).map((item, index) => {
  if (item.kind === "chair") return <Seat item={item} key={index} />;
  if (item.kind === "shelf") return <group key={index} position={[item.x,0,item.z]}><mesh position={[0,1.05,0]}><boxGeometry args={[item.width,2.1,item.depth]} /><meshStandardMaterial color="#6b4226" /></mesh>{[.42,1.02,1.62].map((y,row) => Array.from({length: Math.max(3, Math.floor(item.depth/.35))}, (_, book) => <mesh key={`${row}-${book}`} position={[item.width/2+.01,y,-item.depth/2+.2+book*.33]}><boxGeometry args={[.04,.3,.22]} /><meshStandardMaterial color={bookColors[(row+book)%bookColors.length]} /></mesh>))}</group>;
  const topColor = item.kind === "librarianDesk" ? "#7c4a2d" : "#8b5a2b";
  return <group key={index} position={[item.x,0,item.z]}><mesh position={[0,.73,0]}><boxGeometry args={[item.width,.12,item.depth]} /><meshStandardMaterial color={topColor} /></mesh>{[-1,1].flatMap(a=>[-1,1].map(b=><mesh key={`${a}-${b}`} position={[a*(item.width/2-.1),.35,b*(item.depth/2-.1)]}><boxGeometry args={[.09,.7,.09]} /><meshStandardMaterial color="#5b371f" /></mesh>))}{item.kind === "librarianDesk" && <mesh position={[0,1.02,0]}><boxGeometry args={[.3,.35,.06]} /><meshStandardMaterial color="#1e293b" /></mesh>}</group>;
})}</group>; }
