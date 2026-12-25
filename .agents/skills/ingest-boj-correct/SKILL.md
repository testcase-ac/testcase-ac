---
name: ingest-boj-correct
description: Verify a human-written BOJ (acmicpc.net) accepted submission in an authenticated browser and ingest it as a reference solution under testcase/boj/<problemId>.
---

# Ingest BOJ Correct Code

Ingest a BOJ (`acmicpc.net`) reference solution into `testcase/boj/<problemId>/`.

## Requirements

- **Verified AC on BOJ**: The reference code must be verified as accepted (full AC, not partial score) on BOJ so it is reliable for finding counterexamples.
- **Human-written**: The code must be human-written to comply with BOJ policy.
- **Supported problem**: Stop if the problem is listed in `testcase/boj/unsupported.yaml` (`testcase/UNSUPPORTED.md`).

## Input

A BOJ submission ID or link (`https://acmicpc.net/source/{ID}`).

## Steps

1. **Verify and export from BOJ to a local JSON file**:
   - Open `https://acmicpc.net/source/{ID}` in an agent-owned tab of an authenticated browser (requires signing in as the submitter, or as another account that solved the problem when public). If redirected to login or blocked, ask the user to authenticate that browser first.
   - Evaluate this snippet in the page via the browser's JS-evaluate tool. It checks full AC (`result-ac`), downloads `{metadata, code}` as `boj_<problemId>_<submissionId>.json` when `isFullAC` is true, and returns only small metadata (keeping source code out of context):

     ```js
     (() => {
       const td = [...document.querySelectorAll('table tbody tr td')];
       const res = td[4]?.querySelector('span') ?? td[4];
       const isFullAC = !!res?.classList.contains('result-ac');
       const code = document.querySelector('textarea[name="source"]')?.value ?? document.querySelector('.CodeMirror')?.CodeMirror?.getValue() ?? null;
       const meta = { url: location.href, submissionId: td[0]?.textContent.trim() ?? '', user: td[1]?.textContent.trim() ?? '', problemId: td[2]?.textContent.trim() ?? '', title: td[3]?.textContent.trim() ?? '', result: res?.textContent.trim() ?? '', isFullAC, language: td[7]?.textContent.trim() ?? '', length: td[8]?.textContent.trim() ?? '', codeBytes: code === null ? null : new TextEncoder().encode(code).length, downloaded: false };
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

   - If `isFullAC` is false or the submission cannot be verified, stop without editing the repo.
   - Read the downloaded JSON file path from the browser tab's status/downloads (fall back to returning `code` directly if the harness does not expose download paths).
2. **Ingest locally**:
   - Run the bundled CLI **before closing the browser tab** (closing the tab may delete temporary downloads):

     ```bash
     python3 .agents/skills/ingest-boj-correct/scripts/ingest-boj.py <downloaded_json_path>
     ```

   - Interface: accepts `<downloaded_json_path>` (or `-` for stdin) plus optional `--filename`, `--author`, `--allow-duplicate`, `--skip-verify`. Checks `isFullAC`, `testcase/boj/unsupported.yaml`, and duplicates; maps BOJ language to extension / `metadata.yaml` `codes` override (retrying older C++/C standards on compile failure); writes `testcase/boj/<problemId>/correct_<submissionId>.<ext>` (normalized to LF with trailing newline, `0644` permissions); runs `./tests/verify/run_problems.sh testcase/boj/<problemId>`; prints a JSON summary (`ok`, `savedPath`, `metadataStatus`, `warnings`, `verificationStatus`, `sampledCasesCount`, `slowestCase`, `findings`).
   - If the output warns that `metadata.yaml` is missing, fill in `metadata.yaml` separately (per `testcase/FORMAT.md`) when relevant problem metadata is available.
   - Close any temporary browser tab opened for this task.
3. **Commit and publish**:
   - Commit the changes.
   - If you are a repository maintainer with direct push access, push directly to `main`; otherwise open a pull request.
