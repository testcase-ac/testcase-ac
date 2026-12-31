---
name: update-problem-material
description: Reproduce testcase.ac verdicts for supplied submissions and repair problem material that misses bugs or flags correct solutions.
---

# Update Problem Material

Start with the repo problem path and one or more target submissions.
Goal: improve problem material so real judge bugs are caught reliably, without flagging solutions that would get Accepted there.

## References

- [Input contract](../create-validator/references/input-contract-guide.md)
- [Generator guide](../create-generator/references/generator-guide.md)
- [Checker guide](../create-checker/references/checker-guide.md) (when relevant)

## Workflow

### 1. Reproduce and assess

- Replay the submission(s) against current material (using language and original selections when known).
- Skip coverage changes if current default material already catches the bug reliably on compact, readable inputs (not just by rare random luck, or only on oversized inputs when a much smaller counterexample exists).
- For a batch, group submissions by root cause so shared gaps are fixed together.
- If a submission looks right but was flagged:
  - verify the failing input and expected output independently;
  - fix `validator.cpp`, `correct_*`, or `checker.cpp` if it caused a false flag.

### 2. Decide whether to repair

- Prefer ordinary inputs or boundaries the statement clearly requires.
- Treat the statement and released/judge-verified evidence as authority over `validator.cpp`: repo validators are approximations and may be too loose (e.g., an invented cap on an unstated `T` or omitted constraints), so don't rely on a permissive `validator.cpp` alone to justify borderline inputs or unstated scale.
- Stop and report without editing if catching the bug only works via:
  - formatting, whitespace/empty input, precision/tie-breaking, or scale/workload not backed by the statement, samples, or released tests;
  - runtime- or implementation-specific exploits (e.g., hash collisions, pivot-tuned quicksort) rather than genuine algorithmic flaws.
- If an existing `correct_*` or judge-accepted solution fails your candidate case:
  - **Unrepresentative/borderline edge:** try a more ordinary input, or stop and report.
  - **Ordinary or explicitly required input:** keep the case, and fix or remove `correct_*` if it failed.
- If a problem has both a clean fix and a separate risky case, apply only the clean fix and report the risky part.

### 3. Implement the repair

- **`generator_*`:**
  - Prefer updating a generator when small counterexamples reveal a missing input property that is easy to generate.
  - Keep generated outputs mostly small enough to read by hand (see the generator guide), and shrink oversized ranges when much smaller inputs catch the same bugs.
  - Don't heavily dilute existing modes; extract narrow corners to fixed testcases or large cases to `singlegen_*` instead.
  - Comment each newly added mode with the bug class it targets.
- **Fixed testcase:**
  - Use for a specific corner (e.g., a minimum bound) or anything hard to hit reliably in a generator.
  - Keep it small enough to trace by hand.
- **`singlegen_*`:**
  - Use when the failure needs a large input.
  - For TLE cases, size it to time out the same slow algorithm even in a fast language (like C++), not just a slow archived submission.
  - Prefer Python over C++ unless generation itself is too slow.
- **`correct_*`:**
  - `correct_*` files represent judge-verified AC code, so keep edits to small, clearly equivalent bugfixes (like a missing guard or bounds check).
  - If a `correct_*` is fundamentally broken, delete it when another working `correct_*` exists; if it's the only reference and needs a large rewrite, stop and report so a human can verify a replacement on the real judge.
- **`validator.cpp` / `checker.cpp`:**
  - Tighten or fix `validator.cpp` only when the statement or judge evidence supports it.
  - Add or edit `checker.cpp` only when the problem genuinely requires custom judging (multiple valid answers, tolerance, etc.).

### 4. Verify

- Replay target submissions (and any likely-correct batch submissions):
  - repeat runs for TLE/MLE;
  - check seed hit rate for generator edits.
- Run `./tests/verify/run_problems.sh <problem path>` (and optionally `--sanitize` after large C/C++ changes).
  - Aim for newly added cases to finish within 20% of the time limit on each reference.
  - `testcase.ac` may be slower than the real judge (and other valid solutions may be slower than the reference), so tight cases can falsely TLE judge-Accepted code.
- If you widened `validator.cpp` or `generator_*`, verify `correct_*` handles the newly admitted corner cases.
- Don't commit supplied submission source into the repo.

### 5. Finish

- Commit verified changes (when working in a supplied worktree) using `<PROBLEM>: <bug class or reason>` (e.g., `BOJ 1700: cover frequency-vs-farthest-next-use eviction`).
- Concisely report what was done and why.
