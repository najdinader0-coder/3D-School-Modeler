
import type { TokenInfo } from "../../types/compiler";

type TokensPanelProps = {
  tokens: TokenInfo[];
};

export default function TokensPanel({
  tokens,
}: TokensPanelProps) {
  return (
    <section className="tokens-panel">
      <div className="tokens-header">
        <h3>Lexical Analysis — Tokens</h3>
        <span>{tokens.length} tokens</span>
      </div>

      {tokens.length === 0 ? (
        <p className="tokens-empty">
          Compile SchoolLang code to display tokens.
        </p>
      ) : (
        <div className="tokens-table-container">
          <table className="tokens-table">
            <thead>
              <tr>
                <th>Type</th>
                <th>Lexeme</th>
                <th>Line</th>
                <th>Column</th>
              </tr>
            </thead>

            <tbody>
              {tokens.map((token, index) => (
                <tr key={index}>
                  <td>
                    <span className="token-type">
                      {token.type}
                    </span>
                  </td>

                  <td>
                    <code>{token.lexeme}</code>
                  </td>

                  <td>{token.line ?? "—"}</td>

                  <td>{token.column ?? "—"}</td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      )}
    </section>
  );
}
