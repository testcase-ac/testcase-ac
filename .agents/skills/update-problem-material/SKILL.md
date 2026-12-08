---
name: update-problem-material
description: Reproduce testcase.ac verdicts for supplied submissions and repair problem material that misses bugs or flags correct solutions.
---

# Update Problem Material

Start with the repo problem path and one or more target submissions. Use the submission language when it is known.

1. Run each submission against the current material with the problem's configured limits and the original selections when known. Record the verdict and check whether it is fair against the problem statement. Look for a valid failing input when a faulty submission gets through. When an intended correct submission is flagged, check the input and expected output independently. If the evidence is inconclusive, say so.
2. If the material can explain an unfair verdict, make the smallest useful repair. Follow the [testcase selection guidance](../create-generator/references/generator-guide.md#choosing-testcases) when adding coverage.
   - Prefer a failure on an ordinary input or a boundary the problem clearly asks solvers to handle.
     - Try the sample’s precision and formatting, natural values, and a realistic total workload first.
     - If the failure depends on an unusual choice, look for support in the statement, official examples, or released judge data.
     - If a judge-accepted solution fails, look for a more ordinary input that exposes the same issue.
     - Hold the case if the disputed choice is essential and the evidence is weak.
   - For a specific edge case, add a fixed testcase so it is covered every run. Prefer a small failing input that someone can trace by hand.
   - Use a `generator_*` for a family of cases when varying the input tests different behavior. Randomly returning the same fixed example spends iterations without adding coverage.
   - Use a deterministic `singlegen_*` when the failure needs a large input. Choose the smallest clear pattern that reliably reproduces it.
   - Patch `validator.cpp` or a `correct_*` solution when the statement or an independently checked case shows a defect.
3. Verify the repair.
   - Replay the target submissions and report their before/after verdicts.
   - Run `./tests/verify/run_problems.sh <problem path>`.
     - As a rule of thumb, aim for each reference to use at most 20% of its time limit on each newly added case.
     - The judge may be slower. A case that is slow for the reference could time out a correct submission.
   - Keep private submission source out of the repo.
4. When the investigation produces a verified repair, commit the problem-material changes in the supplied worktree and return the commit SHA. If the existing material needs no change or the evidence is inconclusive, return that outcome without a commit.
