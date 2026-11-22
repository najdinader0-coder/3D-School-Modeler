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
  name: string;
  value?: string | number | boolean | null;
  children?: ParseTreeNode[];
};

export type TranslationResult = {
  language: string;
  engine: string;
  code: string;
};

export type AutomatonState = {
  id: string;
  isStart?: boolean;
  isAccept?: boolean;
};

export type AutomatonTransition = {
  from: string;
  symbol: string;
  to: string;
};

export type AutomatonInfo = {
  id: string;
  name?: string;
  alphabet?: string[];
  states?: AutomatonState[];
  transitions?: AutomatonTransition[];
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