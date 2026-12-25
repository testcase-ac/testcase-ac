#!/usr/bin/env python3
"""Local ingestion script for a BOJ submission JSON exported from acmicpc.net/source/{ID}."""

from __future__ import annotations

import argparse
import difflib
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Any

try:
    import yaml
except ImportError:  # pragma: no cover - stdlib fallback
    yaml = None


# (extension, default_tag, required_override, compile_fallback_override)
LANGUAGE_RULES: list[tuple[re.Pattern[str], tuple[str, str, str | None, str | None]]] = [
    (re.compile(r"^C\+\+2[36]\b", re.I), (".cpp", "cpp23", None, None)),
    (re.compile(r"^C\+\+20\b", re.I), (".cpp", "cpp23", None, "cpp20")),
    (re.compile(r"^C\+\+17\b", re.I), (".cpp", "cpp23", None, "cpp17")),
    (re.compile(r"^C\+\+1[14]\b", re.I), (".cpp", "cpp23", None, "cpp14")),
    (re.compile(r"^C\+\+\b", re.I), (".cpp", "cpp23", None, "cpp17")),
    (re.compile(r"^C(?:11|17|2x|23)\b", re.I), (".c", "c11", None, None)),
    (re.compile(r"^C(?:99|90)\b", re.I), (".c", "c11", None, "c99")),
    (re.compile(r"^PyPy\s*3\b", re.I), (".py", "python3", "pypy3", None)),
    (re.compile(r"^Python\s*3\b", re.I), (".py", "python3", None, None)),
    (re.compile(r"^Java\b", re.I), (".java", "java", None, None)),
    (re.compile(r"^node\.?js\b", re.I), (".js", "nodejs", None, None)),
    (re.compile(r"^Go\b", re.I), (".go", "golang", None, None)),
    (re.compile(r"^Kotlin(?:\s*\(JVM\))?$", re.I), (".kt", "kotlin", None, None)),
    (re.compile(r"^Rust\b", re.I), (".rs", "rust2021", None, None)),
    (re.compile(r"^C#\b", re.I), (".cs", "csharp", None, None)),
]

INCOMPLETE_PROBLEM_MESSAGES = {
    "problem has no validator",
    "problem has no case provider",
}

DEFAULT_SIMILARITY_THRESHOLD = 0.90
TOKEN_RE = re.compile(r"[A-Za-z_]\w*|\d+|[^\s\w]")
C_FAMILY_COMMENT_RE = re.compile(
    r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|/\*.*?\*/|//[^\n]*',
    re.S,
)
PY_COMMENT_RE = re.compile(
    r'("""[\s\S]*?"""|\'\'\'[\s\S]*?\'\'\'|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|#[^\n]*',
)


def fail(error: str, **extra: Any) -> None:
    print(json.dumps({"ok": False, "error": error, **extra}, ensure_ascii=False, indent=2))
    sys.exit(1)


def find_repo_root(explicit: str | None) -> Path:
    if explicit:
        return Path(explicit).resolve()
    script_path = Path(__file__).resolve()
    for parent in script_path.parents:
        if (parent / "testcase").is_dir() and (parent / "tests" / "verify" / "run_problems.sh").is_file():
            return parent
    cwd = Path.cwd().resolve()
    for parent in [cwd, *cwd.parents]:
        if (parent / "testcase").is_dir():
            return parent
    fail("repo_root_not_found")
    raise AssertionError("unreachable")


def map_boj_language(boj_lang: str) -> tuple[str, str, str | None, str | None] | None:
    lang = boj_lang.strip()
    for pattern, mapping in LANGUAGE_RULES:
        if pattern.match(lang):
            return mapping
    return None


def unsupported_reasons(repo_root: Path, problem_id: str) -> list[str]:
    path = repo_root / "testcase" / "boj" / "unsupported.yaml"
    if not path.is_file():
        return []
    text = path.read_text(encoding="utf-8")
    reasons: list[str] = []
    if yaml is not None:
        data = yaml.safe_load(text) or {}
        for key, value in data.items():
            if key == "schemaVersion" or not isinstance(value, list):
                continue
            if any(str(item) == problem_id for item in value):
                reasons.append(str(key))
        return reasons

    current_key: str | None = None
    for raw_line in text.splitlines():
        line = raw_line.split("#", 1)[0].rstrip()
        if not line:
            continue
        if not line.startswith(" ") and line.endswith(":"):
            key = line[:-1].strip()
            current_key = None if key == "schemaVersion" else key
        elif current_key and line.lstrip().startswith("- "):
            val = line.lstrip()[2:].strip().strip("'\"")
            if val == problem_id and current_key not in reasons:
                reasons.append(current_key)
    return reasons


def is_correct_file(filename: str) -> bool:
    stem = Path(filename).stem
    return stem == "correct" or stem.startswith("correct_")


def is_rejected_file(filename: str) -> bool:
    stem = Path(filename).stem
    return stem == "rejected" or stem.startswith("rejected_")


def choose_filename(
    problem_dir: Path,
    ext: str,
    submission_id: str,
    requested: str | None,
) -> str:
    if requested:
        if "/" in requested or "\\" in requested or not is_correct_file(requested):
            fail("invalid_filename", filename=requested, detail="Filename must be correct.<ext> or correct_*.<ext>")
        if Path(requested).suffix.lower() != ext:
            fail("extension_mismatch", filename=requested, expectedExtension=ext)
        if (problem_dir / requested).exists():
            fail("filename_exists", filename=requested)
        return requested

    if submission_id.isdigit():
        by_id = f"correct_{submission_id}{ext}"
        if not (problem_dir / by_id).exists():
            return by_id
    default_name = f"correct{ext}"
    if not (problem_dir / default_name).exists():
        return default_name
    idx = 2
    while (problem_dir / f"correct_{idx}{ext}").exists():
        idx += 1
    return f"correct_{idx}{ext}"


def strip_comments(code: str, ext: str) -> str:
    if ext == ".py":
        return PY_COMMENT_RE.sub(lambda m: m.group(1) or "", code)
    return C_FAMILY_COMMENT_RE.sub(lambda m: m.group(1) or "", code)


def tokenize_code(code: str, ext: str) -> list[str]:
    return TOKEN_RE.findall(strip_comments(code, ext))


def find_similar_solution(
    problem_dir: Path,
    code: str,
    ext: str,
    role_predicate: Any,
    threshold: float = DEFAULT_SIMILARITY_THRESHOLD,
) -> tuple[str, str, float] | None:
    if not problem_dir.is_dir():
        return None
    normalized = code.replace("\r\n", "\n").strip()
    new_tokens = tokenize_code(code, ext)
    best_near: tuple[float, str] | None = None

    for entry in sorted(problem_dir.iterdir()):
        if not entry.is_file() or not role_predicate(entry.name):
            continue
        existing_raw = entry.read_text(encoding="utf-8", errors="replace")
        if existing_raw.replace("\r\n", "\n").strip() == normalized:
            return entry.name, "exact", 1.0
        existing_tokens = tokenize_code(existing_raw, entry.suffix.lower())
        if not new_tokens or not existing_tokens:
            continue
        if new_tokens == existing_tokens:
            return entry.name, "formatting_or_comments_only", 1.0
        ratio = difflib.SequenceMatcher(None, new_tokens, existing_tokens).ratio()
        if ratio >= threshold and (best_near is None or ratio > best_near[0]):
            best_near = (ratio, entry.name)

    if best_near is not None:
        return best_near[1], "near_duplicate", round(best_near[0], 3)
    return None


def find_duplicate(
    problem_dir: Path,
    code: str,
    ext: str,
    threshold: float = DEFAULT_SIMILARITY_THRESHOLD,
) -> tuple[str, str, float] | None:
    return find_similar_solution(problem_dir, code, ext, is_correct_file, threshold)


def find_rejected_match(
    problem_dir: Path,
    code: str,
    ext: str,
    threshold: float = DEFAULT_SIMILARITY_THRESHOLD,
) -> tuple[str, str, float] | None:
    return find_similar_solution(problem_dir, code, ext, is_rejected_file, threshold)


def yaml_quote(value: str) -> str:
    escaped = value.replace("\\", "\\\\").replace('"', '\\"')
    return f'"{escaped}"'


def upsert_yaml_map_entry(metadata_path: Path, section: str, key: str, value: str) -> None:
    lines = metadata_path.read_text(encoding="utf-8").splitlines()
    section_header = f"{section}:"
    entry_line = f"  {key}: {value}"
    for i, line in enumerate(lines):
        if line.strip() == section_header and not line.startswith(" "):
            j = i + 1
            while j < len(lines) and (lines[j].startswith("  ") or lines[j].strip() == ""):
                if lines[j].startswith(f"  {key}:"):
                    lines[j] = entry_line
                    metadata_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
                    return
                j += 1
            insert_at = j
            while insert_at > i + 1 and lines[insert_at - 1].strip() == "":
                insert_at -= 1
            lines.insert(insert_at, entry_line)
            metadata_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
            return
    if lines and lines[-1].strip() != "":
        lines.append("")
    lines.extend([section_header, entry_line])
    metadata_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def run_verify(repo_root: Path, problem_rel: str) -> tuple[int, dict[str, Any] | None, str]:
    with tempfile.NamedTemporaryFile(prefix="verify_report_", suffix=".json", delete=False) as tf:
        report_path = Path(tf.name)
    try:
        env = os.environ.copy()
        env["VERIFY_REPORT_JSON"] = str(report_path)
        proc = subprocess.run(
            [str(repo_root / "tests" / "verify" / "run_problems.sh"), problem_rel],
            cwd=str(repo_root),
            env=env,
            capture_output=True,
            text=True,
        )
        report: dict[str, Any] | None = None
        if report_path.is_file() and report_path.stat().st_size > 0:
            try:
                parsed = json.loads(report_path.read_text(encoding="utf-8"))
                if isinstance(parsed, list) and parsed:
                    report = parsed[0]
                elif isinstance(parsed, dict):
                    report = parsed
            except json.JSONDecodeError:
                report = None
        output = (proc.stdout + "\n" + proc.stderr).strip()
        return proc.returncode, report, output
    finally:
        report_path.unlink(missing_ok=True)


def summarize_verify(report: dict[str, Any] | None) -> dict[str, Any]:
    if not report:
        return {}
    timings = report.get("referenceTimings") or []
    slowest = None
    if timings:
        top = max(timings, key=lambda t: t.get("runtimeSeconds", 0.0))
        slowest = {
            "reference": top.get("referenceFilename"),
            "input": top.get("inputFilename"),
            "seed": top.get("seed"),
            "runtimeSeconds": top.get("runtimeSeconds"),
            "timeLimitSeconds": top.get("timeLimitSeconds"),
        }
    return {
        "sampledCasesCount": report.get("sampledCasesCount", 0),
        "runtimeSeconds": report.get("runtimeSeconds"),
        "slowestCase": slowest,
        "findings": report.get("findings") or [],
    }


def main() -> None:
    parser = argparse.ArgumentParser(description="Ingest a BOJ submission JSON into testcase/boj/<problemId>.")
    parser.add_argument("submission_json", help="Path to exported BOJ submission JSON (or '-' for stdin)")
    parser.add_argument("--repo-root", help="Repository root (auto-detected by default)")
    parser.add_argument("--filename", help="Explicit target filename (default: correct_<submissionId>.<ext>)")
    parser.add_argument("--author", help="Optional explicit metadata.yaml authors override for this file")
    parser.add_argument(
        "--allow-duplicate",
        action="store_true",
        help="Allow adding even if duplicate of correct* or near-duplicate of rejected* exists (exact/formatting-only rejected* matches remain blocked)",
    )
    parser.add_argument(
        "--similarity-threshold",
        type=float,
        default=DEFAULT_SIMILARITY_THRESHOLD,
        help=f"Token similarity threshold for near-duplicate blocking (default: {DEFAULT_SIMILARITY_THRESHOLD})",
    )
    parser.add_argument("--skip-verify", action="store_true", help="Skip ./tests/verify/run_problems.sh")
    args = parser.parse_args()

    repo_root = find_repo_root(args.repo_root)

    try:
        raw = sys.stdin.read() if args.submission_json == "-" else Path(args.submission_json).read_text(encoding="utf-8")
        data = json.loads(raw)
    except Exception as exc:
        fail("invalid_input_json", detail=str(exc))
        raise AssertionError("unreachable")

    if not data.get("isFullAC"):
        fail("not_full_ac", submissionId=data.get("submissionId"), result=data.get("result"))

    problem_id = str(data.get("problemId") or "").strip()
    submission_id = str(data.get("submissionId") or "").strip()
    language = str(data.get("language") or "").strip()
    title = str(data.get("title") or "").strip()
    code = data.get("code")

    if not problem_id.isdigit():
        fail("invalid_problem_id", problemId=problem_id)
    if not isinstance(code, str) or not code.strip():
        fail("missing_code", submissionId=submission_id)

    lang_info = map_boj_language(language)
    if lang_info is None:
        fail("unsupported_language", bojLanguage=language)
    ext, default_tag, required_override, fallback_override = lang_info

    reasons = unsupported_reasons(repo_root, problem_id)
    if reasons:
        fail("unsupported_problem", problemId=problem_id, reasons=reasons)

    problem_rel = f"testcase/boj/{problem_id}"
    problem_dir = repo_root / problem_rel

    rej_match = find_rejected_match(problem_dir, code, ext, args.similarity_threshold)
    if rej_match:
        rej_name, match_type, similarity = rej_match
        if match_type in ("exact", "formatting_or_comments_only"):
            fail(
                "matches_rejected_solution",
                problemId=problem_id,
                existingFile=f"{problem_rel}/{rej_name}",
                matchType=match_type,
                similarity=similarity,
            )
        if not args.allow_duplicate:
            fail(
                "similar_to_rejected_solution",
                problemId=problem_id,
                existingFile=f"{problem_rel}/{rej_name}",
                matchType=match_type,
                similarity=similarity,
                hint="Inspect the diff against the rejected solution to confirm the bug is fixed, then re-run with --allow-duplicate.",
            )

    if not args.allow_duplicate:
        dup = find_duplicate(problem_dir, code, ext, args.similarity_threshold)
        if dup:
            dup_name, match_type, similarity = dup
            fail(
                "duplicate_solution",
                problemId=problem_id,
                existingFile=f"{problem_rel}/{dup_name}",
                matchType=match_type,
                similarity=similarity,
            )

    problem_dir.mkdir(parents=True, exist_ok=True)
    filename = choose_filename(problem_dir, ext, submission_id, args.filename)
    saved_path = problem_dir / filename
    normalized_code = code.replace("\r\n", "\n").replace("\r", "\n")
    saved_path.write_text(normalized_code, encoding="utf-8", newline="\n")
    os.chmod(saved_path, 0o644)

    metadata_path = problem_dir / "metadata.yaml"
    applied_override = required_override
    warnings: list[str] = []

    if metadata_path.is_file():
        metadata_status = "existing"
        if applied_override:
            upsert_yaml_map_entry(metadata_path, "codes", filename, applied_override)
            metadata_status = "updated"
        if args.author:
            upsert_yaml_map_entry(metadata_path, "authors", filename, yaml_quote(args.author))
            metadata_status = "updated"
    else:
        metadata_status = "missing"
        if applied_override or args.author:
            lines: list[str] = []
            if applied_override:
                lines.extend(["codes:", f"  {filename}: {applied_override}"])
            if args.author:
                if lines:
                    lines.append("")
                lines.extend(["authors:", f"  {filename}: {yaml_quote(args.author)}"])
            metadata_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
            metadata_status = "partial_missing_limits"
        warning = f"metadata.yaml is missing in {problem_rel}; fill in problem metadata separately if available"
        warnings.append(warning)
        print(f"warning: {warning}", file=sys.stderr)

    result: dict[str, Any] = {
        "ok": True,
        "problemId": problem_id,
        "submissionId": submission_id,
        "user": data.get("user"),
        "title": title,
        "bojLanguage": language,
        "effectiveLanguage": applied_override or default_tag,
        "languageOverride": applied_override,
        "savedPath": f"{problem_rel}/{filename}",
        "bytesWritten": saved_path.stat().st_size,
        "metadataStatus": metadata_status,
    }
    if warnings:
        result["warnings"] = warnings

    if args.skip_verify:
        result["verificationStatus"] = "skipped"
        print(json.dumps(result, ensure_ascii=False, indent=2))
        return

    rc, report, output = run_verify(repo_root, problem_rel)
    findings = (report or {}).get("findings") or []
    error_findings = [f for f in findings if f.get("severity") == "error"]

    # If compilation of the newly ingested file failed under the newer default standard, retry with fallback tag.
    if (
        rc != 0
        and fallback_override
        and not applied_override
        and any(f.get("stage") == "compile" and f.get("filename") == filename for f in error_findings)
    ):
        applied_override = fallback_override
        if metadata_path.is_file():
            upsert_yaml_map_entry(metadata_path, "codes", filename, applied_override)
            if metadata_status == "existing":
                metadata_status = "updated"
        else:
            metadata_path.write_text(f"codes:\n  {filename}: {applied_override}\n", encoding="utf-8")
            metadata_status = "partial_missing_limits"
        result["effectiveLanguage"] = applied_override
        result["languageOverride"] = applied_override
        result["metadataStatus"] = metadata_status
        rc, report, output = run_verify(repo_root, problem_rel)
        findings = (report or {}).get("findings") or []
        error_findings = [f for f in findings if f.get("severity") == "error"]

    summary = summarize_verify(report)
    result.update(summary)

    if rc == 0:
        result["verificationStatus"] = "passed"
        print(json.dumps(result, ensure_ascii=False, indent=2))
        return

    if error_findings and all(
        f.get("stage") == "static" and f.get("message") in INCOMPLETE_PROBLEM_MESSAGES
        for f in error_findings
    ):
        result["verificationStatus"] = "compile_ok_incomplete_problem"
        print(json.dumps(result, ensure_ascii=False, indent=2))
        return

    result["ok"] = False
    result["verificationStatus"] = "failed"
    if not report and output:
        result["rawOutput"] = output[-2000:]
    print(json.dumps(result, ensure_ascii=False, indent=2))
    sys.exit(1)


if __name__ == "__main__":
    main()
