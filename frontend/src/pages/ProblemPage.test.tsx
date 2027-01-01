import { renderToStaticMarkup } from "react-dom/server";
import { MemoryRouter } from "react-router-dom";
import { afterEach, describe, expect, it, vi } from "vitest";

import { ApiError } from "../api";
import { I18nProvider } from "../lib/i18n";
import { PersistentSettingsProvider } from "../lib/persistentSettings";
import { ProblemNotFoundState, shouldRetryProblemQuery } from "./ProblemPage";

afterEach(() => {
  vi.unstubAllEnvs();
});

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
  it("renders BOJ link, issue action, contribution guide, and custom invocation for missing BOJ problems", () => {
    vi.stubEnv("VITE_GITHUB_REPO_URL", "https://github.com/testcase-ac/testcase-ac");

    const html = renderNotFound({
      problemType: "boj",
      externalId: "3333",
      error: new ApiError(404, "Problem not found: boj/3333", "problem_not_found"),
    });

    expect(html).toContain("BOJ 3333 is not in the testcase.ac catalog yet.");
    expect(html).toContain('href="https://www.acmicpc.net/problem/3333"');
    expect(html).toContain("template=contribute-boj-solution.yml");
    expect(html).toContain('href="https://help.testcase.ac/en/docs/contribute/"');
    expect(html).toContain('href="/custom-invocation"');
    expect(html).toContain('href="/"');
  });

  it("omits the BOJ issue action for out-of-range or malformed BOJ ids and other problem types", () => {
    vi.stubEnv("VITE_GITHUB_REPO_URL", "https://github.com/testcase-ac/testcase-ac");

    for (const [problemType, externalId, expectBojLink] of [
      ["boj", "asdfasdf", false],
      ["boj", "0", false],
      ["boj", "0001", false],
      ["boj", "40000", true],
      ["koi", "2026/1/high/4", false],
    ] as const) {
      const html = renderNotFound({
        problemType,
        externalId,
        error: new ApiError(404, "Problem not found", "problem_not_found"),
      });
      if (expectBojLink) {
        expect(html).toContain(`https://www.acmicpc.net/problem/${externalId}`);
      } else {
        expect(html).not.toContain("acmicpc.net/problem/");
      }
      expect(html).not.toContain("contribute-boj-solution");
      expect(html).toContain('href="https://help.testcase.ac/en/docs/contribute/"');
      if (problemType === "koi") {
        expect(html).toContain(`KOI ${externalId}`);
      }
    }
  });

  it("renders unsupported status and localized reason badges without contribute or custom actions", () => {
    vi.stubEnv("VITE_GITHUB_REPO_URL", "https://github.com/testcase-ac/testcase-ac");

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

    expect(html).toContain("BOJ 23043 is not currently supported on testcase.ac.");
    expect(html).toContain("Reason:");
    expect(html).toContain("Interactive");
    expect(html).toContain("Joke / novelty");
    expect(html).toContain('href="https://www.acmicpc.net/problem/23043"');
    expect(html).not.toContain("contribute-boj-solution");
    expect(html).not.toContain("help.testcase.ac");
    expect(html).not.toContain("/custom-invocation");
  });
});
