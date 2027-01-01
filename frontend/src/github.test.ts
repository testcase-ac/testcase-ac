import { afterEach, describe, expect, it, vi } from "vitest";

import { contributeIssueUrl } from "./github";

afterEach(() => {
  vi.unstubAllEnvs();
});

describe("contributeIssueUrl", () => {
  it.each([
    ["en", "1000", "contribute-boj-solution.yml", "[BOJ 1000] Contribute solution"],
    ["ko", "39999", "contribute-boj-solution-ko.yml", "[BOJ 39999] 정답 코드 기여"],
  ] as const)("builds a prefilled %s BOJ issue form URL for id %s", (locale, id, template, title) => {
    vi.stubEnv("VITE_GITHUB_REPO_URL", "https://github.com/testcase-ac/testcase-ac/");

    const url = contributeIssueUrl("boj", id, locale);

    expect(url).not.toBeNull();
    const parsed = new URL(url!);
    expect(parsed.origin + parsed.pathname).toBe(
      "https://github.com/testcase-ac/testcase-ac/issues/new",
    );
    expect(parsed.searchParams.get("template")).toBe(template);
    expect(parsed.searchParams.get("title")).toBe(title);
    expect(parsed.searchParams.get("problem")).toBe(id);
  });

  it("returns null for out-of-range BOJ ids, malformed ids, non-BOJ problems, or missing repo URL", () => {
    vi.stubEnv("VITE_GITHUB_REPO_URL", "https://github.com/testcase-ac/testcase-ac");
    for (const [problemType, externalId] of [
      ["boj", "999"],
      ["boj", "40000"],
      ["boj", "114034"],
      ["boj", "01000"],
      ["boj", "asdfasdf"],
      ["koi", "3333"],
      ["koi", "2026/1/high/4"],
    ]) {
      expect(contributeIssueUrl(problemType, externalId, "en")).toBeNull();
    }

    vi.stubEnv("VITE_GITHUB_REPO_URL", "");
    expect(contributeIssueUrl("boj", "3333", "en")).toBeNull();
  });
});
