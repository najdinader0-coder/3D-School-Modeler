
import { useState } from "react";
import type { TranslationResult } from "../../types/compiler";

type TranslationPanelProps = {
  translation: TranslationResult | null;
};

export default function TranslationPanel({
  translation,
}: TranslationPanelProps) {
  const [copiedCode, setCopiedCode] = useState("");

  async function handleCopy() {
    if (!translation) return;

    try {
      await navigator.clipboard.writeText(translation.code);
      setCopiedCode(translation.code);
    } catch {
      setCopiedCode("");
    }
  }

  return (
    <section className="translation-panel">
      <div className="translation-header">
        <h3>Generated Python Code</h3>

        {translation && (
          <button
            type="button"
            className="copy-code-button"
            onClick={handleCopy}
          >
            {copiedCode === translation.code
              ? "Copied!"
              : "Copy Code"}
          </button>
        )}
      </div>

      {!translation ? (
        <p className="translation-empty">
          Compile valid SchoolLang code to generate
          Python code.
        </p>
      ) : (
        <div className="translation-content">
          <div className="translation-info">
            <span>
              Language: {translation.language}
            </span>

            <span>
              Engine: {translation.engine}
            </span>
          </div>

          <pre className="translation-code">
            <code>{translation.code}</code>
          </pre>
        </div>
      )}
    </section>
  );
}
