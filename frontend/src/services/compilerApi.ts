import type { CompileResponse } from "../types/compiler";

const API_BASE_URL = "http://localhost:8080";

export async function compileSchool(
  source: string
): Promise<CompileResponse> {
  let response: Response;

  try {
    response = await fetch(`${API_BASE_URL}/api/compile`, {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({ source }),
    });
  } catch {
    throw new Error(
      "Cannot connect to the C++ compiler. Make sure the backend server is running on port 8080."
    );
  }

  let data: unknown;

  try {
    data = await response.json();
  } catch {
    throw new Error(
      "The compiler returned an invalid JSON response."
    );
  }

  if (!response.ok) {
    let message = `Compiler request failed (HTTP ${response.status}).`;

    if (
      typeof data === "object" &&
      data !== null &&
      "error" in data &&
      typeof data.error === "string"
    ) {
      message = data.error;
    }

    throw new Error(message);
  }

  return data as CompileResponse;
}