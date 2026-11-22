
import { useState } from "react";
import type { AutomatonInfo } from "../../types/compiler";

type AutomataPanelProps = {
  automata: AutomatonInfo[];
};

type StatePoint = {
  id: string;
  x: number;
  y: number;
};

type TransitionGroup = {
  from: string;
  to: string;
  symbols: string[];
};

const STATE_RADIUS = 28;
const STATE_SPACING = 200;

function AutomatonDiagram({
  automaton,
}: {
  automaton: AutomatonInfo;
}) {
  const stateCount = automaton.states.length;

  const svgWidth = Math.max(
    650,
    (stateCount - 1) * STATE_SPACING + 240
  );

  const svgHeight = 360;
  const centerY = 235;

  const firstX =
    svgWidth / 2 -
    ((stateCount - 1) * STATE_SPACING) / 2;

  // Arrange states horizontally
  const points: StatePoint[] = automaton.states.map(
    (id, index) => ({
      id,
      x: firstX + index * STATE_SPACING,
      y: centerY,
    })
  );

  const findPoint = (id: string) =>
    points.find((point) => point.id === id);

  const startPoint = findPoint(automaton.startState);

  // Group transitions between the same two states
  const transitionMap = new Map<
    string,
    TransitionGroup
  >();

  for (const transition of automaton.transitions) {
    const key = JSON.stringify([
      transition.from,
      transition.to,
    ]);

    const existing = transitionMap.get(key);

    if (existing) {
      if (!existing.symbols.includes(transition.symbol)) {
        existing.symbols.push(transition.symbol);
      }
    } else {
      transitionMap.set(key, {
        from: transition.from,
        to: transition.to,
        symbols: [transition.symbol],
      });
    }
  }

  const groupedTransitions = Array.from(
    transitionMap.values()
  );

  return (
    <div className="automata-diagram-scroll">
      <svg
        viewBox={`0 0 ${svgWidth} ${svgHeight}`}
        className="automata-diagram"
        style={{ minWidth: `${svgWidth}px` }}
        role="img"
        aria-label={`State diagram for ${automaton.name}`}
      >
        <defs>
          <marker
            id="automata-arrowhead"
            viewBox="0 0 10 10"
            markerWidth="8"
            markerHeight="8"
            refX="9"
            refY="5"
            orient="auto"
          >
            <path
              d="M 0 0 L 10 5 L 0 10 Z"
              fill="#93c5fd"
            />
          </marker>
        </defs>

        {/* Draw transitions */}
        {groupedTransitions.map((transition) => {
          const from = findPoint(transition.from);
          const to = findPoint(transition.to);

          if (!from || !to) return null;

          const label = transition.symbols.join(", ");

          // Self-loop: draw above its state
          if (transition.from === transition.to) {
            return (
              <g key={`${transition.from}-loop`}>
                <path
                  d={`
                    M ${from.x - 16} ${from.y - 23}
                    C ${from.x - 72} ${from.y - 115},
                      ${from.x + 72} ${from.y - 115},
                      ${from.x + 16} ${from.y - 23}
                  `}
                  fill="none"
                  stroke="#93c5fd"
                  strokeWidth="2.5"
                  markerEnd="url(#automata-arrowhead)"
                />

                <text
                  x={from.x}
                  y={from.y - 103}
                  textAnchor="middle"
                  fill="#fbbf24"
                  fontSize="14"
                  fontWeight="600"
                >
                  {label}
                </text>
              </g>
            );
          }

          // Transition between different states
          const direction =
            to.x > from.x ? 1 : -1;

          const startX =
            from.x + direction * (STATE_RADIUS + 3);

          const endX =
            to.x - direction * (STATE_RADIUS + 8);

          const fromIndex = automaton.states.indexOf(
            transition.from
          );

          const toIndex = automaton.states.indexOf(
            transition.to
          );

          const distance = Math.abs(toIndex - fromIndex);

          // Forward transitions curve upward.
          // Backward transitions curve downward.
          const curveOffset =
            direction === 1
              ? -40 - Math.max(0, distance - 1) * 25
              : 48 + Math.max(0, distance - 1) * 25;

          const middleX = (startX + endX) / 2;

          const controlY = centerY + curveOffset * 2;

          const labelY =
            centerY +
            curveOffset +
            (direction === 1 ? -14 : 23);

          return (
            <g
              key={`${transition.from}-${transition.to}`}
            >
              <path
                d={`
                  M ${startX} ${centerY}
                  Q ${middleX} ${controlY}
                    ${endX} ${centerY}
                `}
                fill="none"
                stroke="#93c5fd"
                strokeWidth="2.5"
                markerEnd="url(#automata-arrowhead)"
              />

              <text
                x={middleX}
                y={labelY}
                textAnchor="middle"
                fill="#fbbf24"
                fontSize="14"
                fontWeight="600"
              >
                {label}
              </text>
            </g>
          );
        })}

        {/* Start-state arrow */}
        {startPoint && (
          <g>
            <line
              x1={startPoint.x}
              y1={centerY + 88}
              x2={startPoint.x}
              y2={centerY + STATE_RADIUS + 8}
              stroke="#22c55e"
              strokeWidth="2.5"
              markerEnd="url(#automata-arrowhead)"
            />

            <text
              x={startPoint.x + 13}
              y={centerY + 102}
              fill="#22c55e"
              fontSize="13"
            >
              Start
            </text>
          </g>
        )}

        {/* Draw states */}
        {points.map((point) => {
          const isAccepting =
            automaton.acceptStates.includes(point.id);

          const isStart =
            point.id === automaton.startState;

          return (
            <g key={point.id}>
              <circle
                cx={point.x}
                cy={point.y}
                r={STATE_RADIUS}
                fill={isStart ? "#14532d" : "#1e3a5f"}
                stroke={
                  isAccepting ? "#34d399" : "#93c5fd"
                }
                strokeWidth="2.5"
              />

              {/* Accepting states have double circles */}
              {isAccepting && (
                <circle
                  cx={point.x}
                  cy={point.y}
                  r={STATE_RADIUS - 6}
                  fill="none"
                  stroke="#34d399"
                  strokeWidth="2"
                />
              )}

              <text
                x={point.x}
                y={point.y + 5}
                textAnchor="middle"
                fill="#ffffff"
                fontSize="15"
                fontWeight="bold"
              >
                {point.id}
              </text>
            </g>
          );
        })}
      </svg>
    </div>
  );
}

export default function AutomataPanel({
  automata,
}: AutomataPanelProps) {
  const [selectedId, setSelectedId] = useState("");

  const selectedAutomaton =
    automata.find((item) => item.id === selectedId) ??
    automata[0];

  return (
    <section className="automata-panel">
      <div className="automata-header">
        <h3>DFA / Automata Visualization</h3>
        <span>{automata.length} automata</span>
      </div>

      {automata.length === 0 ? (
        <p className="automata-empty">
          Compile SchoolLang code to display automata.
        </p>
      ) : (
        <div className="automata-content">
          <label htmlFor="automaton-select">
            Select Automaton
          </label>

          <select
            id="automaton-select"
            value={selectedAutomaton.id}
            onChange={(event) =>
              setSelectedId(event.target.value)
            }
          >
            {automata.map((automaton) => (
              <option
                key={automaton.id}
                value={automaton.id}
              >
                {automaton.name}
              </option>
            ))}
          </select>

          {selectedAutomaton.states.length > 0 ? (
            <AutomatonDiagram
              automaton={selectedAutomaton}
            />
          ) : (
            <p>No states to display.</p>
          )}

          <p className="automata-description">
            <strong>Alphabet:</strong>{" "}
            {selectedAutomaton.alphabet.join(", ")}
          </p>

          <p className="automata-description">
            <strong>Start State:</strong>{" "}
            {selectedAutomaton.startState}
          </p>

          <p className="automata-description">
            <strong>Accepting States:</strong>{" "}
            {selectedAutomaton.acceptStates.join(", ") ||
              "None"}
          </p>
        </div>
      )}
    </section>
  );
}
