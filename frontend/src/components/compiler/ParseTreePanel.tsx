
import type { ParseTreeNode } from "../../types/compiler";

type ParseTreePanelProps = {
  tree: ParseTreeNode | null;
};

type TreeNodeProps = {
  node: ParseTreeNode;
  depth: number;
};

// Recursive component to display each tree node
function TreeNode({ node, depth }: TreeNodeProps) {
  const hasChildren = Boolean(node.children?.length);

  return (
    <li className="parse-tree-item">
      {hasChildren ? (
        <details
          className="parse-tree-branch"
          open={depth < 2}
        >
          <summary className="parse-tree-node">
            {node.label}
          </summary>

          <ul className="parse-tree-children">
            {node.children?.map((child, index) => (
              <TreeNode
                key={index}
                node={child}
                depth={depth + 1}
              />
            ))}
          </ul>
        </details>
      ) : (
        <span className="parse-tree-node parse-tree-leaf">
          {node.label}
        </span>
      )}
    </li>
  );
}

export default function ParseTreePanel({
  tree,
}: ParseTreePanelProps) {
  return (
    <section className="parse-tree-panel">
      <div className="parse-tree-header">
        <h3>Syntax Analysis — Parse Tree</h3>
      </div>

      {!tree ? (
        <p className="parse-tree-empty">
          Compile valid SchoolLang code to display
          the parse tree.
        </p>
      ) : (
        <div className="parse-tree-container">
          <ul className="parse-tree-root">
            <TreeNode node={tree} depth={0} />
          </ul>
        </div>
      )}
    </section>
  );
}
