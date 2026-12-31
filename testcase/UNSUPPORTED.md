# Unsupported Problems

Out-of-scope problems are listed per type in `testcase/<problemType>/unsupported.yaml` (e.g., [boj/unsupported.yaml](boj/unsupported.yaml)).

Check this file before adding or modifying problem material. Repository verification and CI reject any added or edited problem directory whose ID is listed here.

## Format

```yaml
schemaVersion: 1
interactive:
  - 23043
functionImplementation:
  - 15596
twoStep:
  - 19938
joke:
  - 12096
scoring:
  - 3090
textOnly:
  - 27719
platformSpecific:
  - 7287
esotericLanguage:
  - 1809
```

Each entry is the problem's `externalId` (path under `testcase/<problemType>/`), such as a BOJ problem number (`23043` -> `testcase/boj/23043`) or a nested ID (`2026/1/high/4` -> `testcase/koi/2026/1/high/4`). An ID may appear under multiple reasons; use `#` comments for brief notes if needed.

## Categories

### Not yet implemented — keep existing sources

May be supported in the future. Do not delete existing reference solutions, though case providers may be stripped so the problem is not runnable.

- `interactive`: requires an interactor process.
- `functionImplementation`: grader-linked function or class implementation without standalone stdin/stdout.
- `twoStep`: multi-phase / encoder-decoder execution.
- `scoring`: partial-score or heuristic optimization without a crisp pass/fail contract (exact-optimum problems that can use `checker.cpp` do not belong here).
- `textOnly`: judge only accepts static plain-text answer submissions (e.g., Text-only or downloadable-dataset tasks) rather than executable stdin/stdout programs. Self-contained executable no-input problems use `outputOnly: true` and do not belong here.

### Permanently out of scope — delete existing sources

Will never be supported. Delete any existing problem directory in the same PR that adds its ID.

- `joke`: April Fools, `번외`, or novelty problems.
- `platformSpecific`: output depends on external judge state (e.g., user handle, solved count, or current judge clock/date). Self-contained no-input problems use `outputOnly: true` and do not belong here.
- `esotericLanguage`: judge only accepts esoteric or legacy languages not supported by testcase.ac (e.g., Golfscript, Aheui, Brainf**k, Befunge, Assembly, Fortran, Ada).
