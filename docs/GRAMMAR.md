# SchoolLang v1.0 — Formal Grammar and DFA Responsibilities

This document is the source of truth for Student 1's lexer/parser and Student 2's sample code editor. It corresponds to `SCHOOLLANG.md`.

## EBNF grammar

```ebnf
program           = "SCHOOL", identifier, "{", size_declaration,
                    room_declaration, { room_declaration },
                    { opening_declaration }, "}", EOF ;

size_declaration  = "SIZE", integer, integer, ";" ;

room_declaration  = room_type, identifier, "AT", integer, integer,
                    "SIZE", integer, integer, "HEIGHT", integer, ";" ;

room_type         = "CLASSROOM" | "LIBRARY" | "LAB" | "OFFICE" | "HALLWAY" ;

opening_declaration = ("DOOR" | "WINDOW"), identifier, direction, ";" ;

direction         = "NORTH" | "SOUTH" | "EAST" | "WEST" ;

identifier        = LETTER, { LETTER | DIGIT | "_" } ;
integer           = "0" | NONZERO_DIGIT, { DIGIT } ;
LETTER            = "A".."Z" | "a".."z" ;
DIGIT             = "0".."9" ;
NONZERO_DIGIT     = "1".."9" ;
```

Whitespace and `//` comments are handled by the lexer and omitted from the grammar.

### Order is intentional

The program must contain **one** `SIZE` declaration first, followed by **one or more** room declarations, followed by **zero or more** door/window declarations. E.g. a room declared after a `DOOR` is a syntax error, not a valid v1.0 program.

## Token categories returned in the API

- `KEYWORD` — reserved words (including room types and cardinal directions).
- `IDENTIFIER` — school name or room ID.
- `INTEGER` — a non-negative whole-number literal.
- `LBRACE` and `RBRACE` — `{` and `}`.
- `SEMICOLON` — `;`.
- `EOF` — end of input, with `lexeme` equal to an empty string.

Every token has `type`, `lexeme`, `line`, and `column` (1-based source position). The lexer returns tokens in source order, including a trailing `EOF` token. Keywords must be recognized before generic identifiers.

## Required DFA / automaton registry in C++

The professor's assignment requires one or more automatons implemented **in C++**, stored in an **array of structures**, with functions for **insert**, **delete**, and **search** by unique ID. It also requires a visual representation of transitions.

Recommended automata:

1. `identifier_dfa`: `q0 --LETTER--> q1`, `q1 --LETTER|DIGIT|_--> q1`; accepting state `q1`.
2. `integer_dfa`: `q0 --0--> q_zero`, `q0 --NONZERO_DIGIT--> q_num`, `q_num --DIGIT--> q_num`; accepting states `q_zero`, `q_num`.

Use explicit states, accepting states, transitions, and character classes; make those structures queryable by the UI through the API. Even if Flex is used to implement fast scanning, the **explicit C++ automaton registry and ID operations are still required**.

A practical structure is an array of `Automaton` records and a count/capacity, with methods such as `insertAutomaton`, `deleteAutomatonById`, and `findAutomatonById`. Reject duplicate IDs and missing IDs gracefully. The JSON serialization for this registry is defined in `API_CONTRACT.md` and `shared/school-model.schema.json`.

## Derivation tree / parse tree

The parser must construct a derivation (parse) tree for the accepted input. Send it as recursively nested objects:

```json
{
  "label": "Program",
  "children": [
    { "label": "SCHOOL" },
    { "label": "Identifier: MySchool" },
    {
      "label": "SizeDeclaration",
      "children": [
        { "label": "SIZE" },
        { "label": "Integer: 30" },
        { "label": "Integer: 20" }
      ]
    }
  ]
}
```

This is illustrative. Student 1 may include punctuation and all grammar nonterminals, as long as the full tree retains the grammatical structure and every node follows the agreed `{label, children?}` shape. Student 2 recursively renders that tree; they **do not** rebuild it from the token list.

## Semantic vs syntax errors

- `CLASSROOM C101 AT 1 1 SIZE 8 6;` => **syntax error**: missing `HEIGHT`.
- `CLASSROOM C101 AT 1 1 SIZE 0 6 HEIGHT 3;` => **semantic error**: width must be positive.
- `DOOR MissingRoom NORTH;` => **semantic error**: unknown room.
- `CLASSROOM C101 AT -1 1 SIZE 8 6 HEIGHT 3;` => **lexical error**: `-` is not a v1.0 token.

These distinctions must be reflected in the API error `stage` values.

## Translation requirement

JSON is an **interchange model**, not the required translation to another programming language. The C++ backend must also generate actual **Python source code**, targeting the **Ursina** 3D library, capable of reproducing the same school geometry and openings. Student 2 should offer a "Download Python" action for `translation.code`.
