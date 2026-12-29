import { renderToStaticMarkup } from "react-dom/server";
import { MemoryRouter } from "react-router-dom";
import { describe, expect, it } from "vitest";

import { ApiError } from "../api";
import { I18nProvider } from "../lib/i18n";
import { PersistentSettingsProvider } from "../lib/persistentSettings";
import { ProblemNotFoundState, shouldRetryProblemQuery } from "./ProblemPage";

function renderNotFound(props: Parameters<typeof ProblemNotFoundState>[0]): string {
  return renderToStaticMarkup(
    <PersistentSettingsProvider>
      <I18nProvider>
        <MemoryRouter>
          <ProblemNotFoundState {...props} />
        </MemoryRouter>
      </I18nProvider>
    </PersistentSettingsProvider>,
  );
}

describe("shouldRetryProblemQuery", () => {
  it("never retries 404 errors", () => {
    expect(shouldRetryProblemQuery(0, new ApiError(404, "Problem not found"))).toBe(false);
  });

  it("retries once for transient errors and stops afterward", () => {
    expect(shouldRetryProblemQuery(0, new ApiError(500, "Internal error"))).toBe(true);
    expect(shouldRetryProblemQuery(1, new ApiError(500, "Internal error"))).toBe(false);
    expect(shouldRetryProblemQuery(0, new Error("Network failure"))).toBe(true);
    expect(shouldRetryProblemQuery(1, new Error("Network failure"))).toBe(false);
  });
});

describe("ProblemNotFoundState", () => {
  it("renders the not-added-yet card with BOJ link for valid numeric BOJ ids", () => {
    const html = renderNotFound({
      problemType: "boj",
      externalId: "3333",
      error: new ApiError(404, "Problem not found: boj/3333", "problem_not_found"),
    });

    expect(html).toContain("<h1");
    expect(html).toContain("Problem not added yet");
    expect(html).toContain("BOJ 3333 is not in the testcase.ac catalog yet.");
    expect(html).toContain('href="https://www.acmicpc.net/problem/3333"');
    expect(html).toContain('href="/"');
  });

  it("omits the BOJ link for non-canonical BOJ ids and other problem types", () => {
    for (const [problemType, externalId] of [
      ["boj", "boj"],
      ["boj", "0"],
      ["boj", "0001"],
      ["koi", "2026/1/high/4"],
    ]) {
      const html = renderNotFound({
        problemType,
        externalId,
        error: new ApiError(404, "Problem not found", "problem_not_found"),
      });
      expect(html).not.toContain("acmicpc.net/problem/");
      if (problemType === "koi") {
        expect(html).toContain("KOI 2026/1/high/4");
      }
    }
  });

  it("renders unsupported status and localized reason badges", () => {
    const html = renderNotFound({
      problemType: "boj",
      externalId: "23043",
      error: new ApiError(
        404,
        "Problem is not supported: boj/23043 (interactive, joke)",
        "problem_unsupported",
        ["interactive", "joke"],
      ),
    });

    expect(html).toContain("This problem is not currently supported");
    expect(html).toContain("BOJ 23043 is not currently supported on testcase.ac.");
    expect(html).toContain("Interactive");
    expect(html).toContain("Joke / novelty");
    expect(html).toContain('href="https://www.acmicpc.net/problem/23043"');
  });
});
