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

- **Options**: `--no-commit`, `--extract-only`, `--filename <name>`, `--author <name>`, `--allow-duplicate`, `--skip-verify`, `--profile-dir <dir>`, `--auth-timeout <sec>`.
- **Duplicate & rejected checks**: Blocks submissions that duplicate existing `correct_*` files or match existing `rejected_*` files (exact/formatting-only `rejected_*` matches are always blocked; near-duplicates `>= 0.90` require inspecting the fix and passing `--allow-duplicate`).
- **Auth**: The persistent browser profile is usually already authenticated. In the rare case login/challenge is needed, the CLI prints `{"event": "auth_required", ...}` on stderr and resumes automatically once signed in:
  - **Headed desktop**: Ask the user to sign in inside the opened Chromium window.
  - **Headless Linux**: The event includes `novncPort` and `novncUrl` and leaves opening it to the caller — mirror `novncPort` in the user's browser (e.g. `preview_open` on `environment-port` with `novncUrl`'s path), ask the user to sign in, and close the preview tab afterward.
- **Warnings / failures**: If JSON output warns `metadata.yaml` is missing, create it separately (`testcase/FORMAT.md`) when problem metadata is available and amend/commit. If verification fails, resolve before committing.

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

3. Before closing the tab, run `python3 .agents/skills/ingest-boj-correct/scripts/ingest-local.py <downloaded_json_path>` (options: `--filename`, `--author`, `--allow-duplicate`, `--skip-verify`), close the tab, and commit on the current branch without pushing.
