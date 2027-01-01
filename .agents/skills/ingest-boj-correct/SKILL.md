---
name: ingest-boj-correct
description: Verify a human-written BOJ (acmicpc.net) accepted submission in an authenticated browser and ingest it as a reference solution under testcase/boj/<problemId>.
---

# Ingest BOJ Correct Code

Ingest one or more BOJ submissions (IDs or `https://acmicpc.net/source/{ID}` links) into `testcase/boj/<problemId>/`.

## Requirements

- **Verified full AC on BOJ**: Must be full Accepted (not partial score).
- **Human-written**: Required by BOJ policy.
- **Supported problem**: Stop if listed in `testcase/boj/unsupported.yaml` (`testcase/UNSUPPORTED.md`).

## Default Workflow (CLI)

Run the bundled CLI directly (verifies full AC in a headed persistent browser, ingests via `scripts/ingest-local.py` + `./tests/verify/run_problems.sh`, and commits on the current branch without pushing; only push or open a PR if explicitly instructed):

```bash
./.agents/skills/ingest-boj-correct/scripts/ingest-playwright.py <id-or-url> [...]
```

- **Options** (pass only when needed):
  - `--no-commit`: batch multiple ingestions into one commit, pair with other edits, or inspect before committing.
  - `--allow-duplicate`: intentionally add a similar `correct_*` or a verified fix that is a near-duplicate (`>= 0.90`) of an existing `rejected_*` file (exact/formatting-only `rejected_*` matches are always blocked).
  - `--skip-verify`: skip automatic verification inside the script when follow-up edits are needed first; pair with `--no-commit` and run `./tests/verify/run_problems.sh` (plus `--sanitize` for C/C++) manually before committing.
  - `--author <name>`: set `metadata.yaml`'s `authors` override only when attributing code to someone other than the git commit author.
- **Auth**: When the persistent profile is already signed in, the CLI runs non-interactively to completion and prints the result JSON on stdout. If login/challenge is needed, it prints `{"event": "auth_required", ...}` on stderr and resumes automatically once signed in:
  - **Headed desktop**: Ask the user to sign in inside the opened Chromium window.
  - **Headless Linux**: The event includes `novncPort` and `novncUrl` — mirror `novncPort` in the user's browser (e.g. `preview_open` on `environment-port` with `novncUrl`'s path), ask the user to sign in, and close the preview tab afterward.
- **Warnings**: If JSON output warns `metadata.yaml` is missing, create it separately (`testcase/FORMAT.md`) when problem metadata is available and amend/commit.
- **Incomplete problems (`verificationStatus: "compile_ok_incomplete_problem"`)**: Do not automatically add a validator, generator, or checker unless the user explicitly asked for it. In your final response, note that the problem still lacks a validator and/or case provider to be runnable, and mention `create-validator`, `create-generator` (and `create-checker` for special judge) as an optional follow-up if they want to make it runnable.
- **Verification failures**: C/C++ submissions must also pass `--sanitize` (except incomplete problems without a validator/case provider). If either check fails, written files are rolled back and the command exits non-zero. Check the reported `filename` first since the bug may be in an existing file; to keep the submission for debugging, re-run with `--skip-verify --no-commit` (preserving any reported `languageOverride`).

## Fallback (Agent Browser + Local Script)

If the default CLI cannot run (e.g. missing `uv`/Playwright/Chromium, or headless without a virtual display/mirror like `Xtigervnc`/`noVNC`), explicitly warn the user why it could not run, then proceed:

1. Open `https://acmicpc.net/source/{ID}` in an agent-owned tab of an authenticated browser (ask the user to sign in if needed).
2. Evaluate this snippet to verify full AC (`result-ac`) and download `boj_<problemId>_<submissionId>.json`:

   ```js
   (() => {
     const td = [...document.querySelectorAll('table tbody tr td')];
     const res = td[4]?.querySelector('span') ?? td[4];
     const isFullAC = !!res?.classList.contains('result-ac');
     const code = document.querySelector('textarea[name="source"]')?.value ?? document.querySelector('.CodeMirror')?.CodeMirror?.getValue() ?? null;
     const meta = { url: location.href, submissionId: td[0]?.textContent.trim() ?? '', user: td[1]?.textContent.trim() ?? '', problemId: td[2]?.textContent.trim() ?? '', title: td[3]?.textContent.trim() ?? '', result: res?.textContent.trim() ?? '', isFullAC, language: td[7]?.textContent.trim() ?? '', codeBytes: code === null ? null : new TextEncoder().encode(code).length, downloaded: false };
     if (isFullAC && code !== null) {
       const a = document.createElement('a');
       a.href = URL.createObjectURL(new Blob([JSON.stringify({ ...meta, code })], { type: 'application/json' }));
       a.download = `boj_${meta.problemId}_${meta.submissionId}.json`;
       document.body.appendChild(a); a.click(); a.remove();
       meta.downloaded = true;
     }
     return meta;
   })()
   ```

3. Before closing the tab, run `python3 .agents/skills/ingest-boj-correct/scripts/ingest-local.py <downloaded_json_path>` (options: `--author`, `--allow-duplicate`, `--skip-verify`), close the tab, and commit on the current branch without pushing.
