import type { SchoolModel } from "./school";

export type CompileError = {
  message: string;
  line?: number;
  column?: number;
  phase?: string;
};

export type TokenInfo = {
  type: string;
  lexeme: string;
  line?: number;
  column?: number;
};

export type ParseTreeNode = {
  label: string;
  children?: ParseTreeNode[];
};

export type TranslationResult = {
  language: string;
  engine: string;
  code: string;
};


export type AutomatonTransition = {
  from: string;
  symbol: string;
  to: string;
};

export type AutomatonInfo = {
  id: string;
  name: string;
  states: string[];
  alphabet: string[];
  startState: string;
  acceptStates: string[];
  transitions: AutomatonTransition[];
};


export type CompileResponse = {
  success: boolean;
  school: SchoolModel | null;
  tokens: TokenInfo[];
  parseTree: ParseTreeNode | null;
  automata: AutomatonInfo[];
  translation: TranslationResult | null;
  errors: CompileError[];
};