import type { Locale } from "./lib/persistentSettings";

const BRANCH = import.meta.env.VITE_GITHUB_REPO_BRANCH ?? "main";
const BOJ_ISSUE_MIN_ID = 1000;
const BOJ_ISSUE_MAX_EXCLUSIVE_ID = 40000;

function configuredRepoUrl(): string {
  return import.meta.env.VITE_GITHUB_REPO_URL?.replace(/\/$/, "") ?? "";
}

function pathSegments(value: string): string {
  return value.split("/").map(encodeURIComponent).join("/");
}

export function sourceFileUrl(
  problemType: string,
  externalId: string,
  filename: string,
): string | null {
  const repoUrl = configuredRepoUrl();
  if (!repoUrl) return null;
  return `${repoUrl}/blob/${BRANCH}/testcase/${encodeURIComponent(problemType)}/${pathSegments(externalId)}/${encodeURIComponent(filename)}`;
}

export function problemDirUrl(problemType: string, externalId: string): string | null {
  const repoUrl = configuredRepoUrl();
  if (!repoUrl) return null;
  return `${repoUrl}/tree/${BRANCH}/testcase/${encodeURIComponent(problemType)}/${pathSegments(externalId)}`;
}

export function contributeIssueUrl(
  problemType: string,
  externalId: string,
  locale: Locale,
): string | null {
  const repoUrl = configuredRepoUrl();
  if (!repoUrl) return null;
  if (problemType !== "boj" || !/^[1-9]\d*$/.test(externalId)) {
    return null;
  }
  const problemNumber = Number(externalId);
  if (problemNumber < BOJ_ISSUE_MIN_ID || problemNumber >= BOJ_ISSUE_MAX_EXCLUSIVE_ID) {
    return null;
  }
  const isKo = locale === "ko";
  const params = new URLSearchParams({
    template: isKo ? "contribute-boj-solution-ko.yml" : "contribute-boj-solution.yml",
    title: isKo ? `[BOJ ${externalId}] 정답 코드 기여` : `[BOJ ${externalId}] Contribute solution`,
    problem: externalId,
  });
  return `${repoUrl}/issues/new?${params.toString()}`;
}
