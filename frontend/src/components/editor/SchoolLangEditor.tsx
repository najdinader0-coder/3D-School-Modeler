
type SchoolLangEditorProps = {
  value: string;
  onChange: (value: string) => void;
  onCompile?: () => void;
  isCompiling?: boolean;
};

export default function SchoolLangEditor({
  value,
  onChange,
  onCompile,
  isCompiling = false,
}: SchoolLangEditorProps) {
  return (
    <section className="schoollang-editor">
      <div className="editor-header">
        <h2>SchoolLang Editor</h2>
        <span>School Design Language</span>
      </div>

      {/* SchoolLang source code */}
      <textarea
        className="code-input"
        value={value}
        onChange={(event) => onChange(event.target.value)}
        placeholder="Write your SchoolLang code here..."
        spellCheck={false}
        autoCapitalize="off"
        autoComplete="off"
        aria-label="SchoolLang source code"
      />

      {/* Compiler controls */}
      <div className="editor-footer">
        <button
          type="button"
          className="compile-button"
          onClick={onCompile}
          disabled={!onCompile || isCompiling}
        >
          {isCompiling
            ? "Compiling..."
            : "Compile & Generate"}
        </button>
      </div>
    </section>
  );
}
