#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.11"
# dependencies = ["playwright>=1.50"]
# ///
"""Standalone headed-Chromium BOJ submission ingester with Xtigervnc + noVNC auth mirroring."""

from __future__ import annotations

import argparse
import contextlib
import json
import os
import re
import shutil
import signal
import socket
import subprocess
import sys
import time
from pathlib import Path
from typing import Any

try:
    import fcntl
except ImportError:  # pragma: no cover - Windows
    fcntl = None

from playwright.sync_api import Page, sync_playwright

NOVNC_WEB_DIR = Path("/usr/share/novnc")
DEFAULT_PROFILE_DIR = Path.home() / ".cache" / "testcase-ac" / "boj-profile"
VIEWPORT = {"width": 1280, "height": 800}

EXTRACT_JS = r"""
() => {
  const td = [...document.querySelectorAll('table tbody tr td')];
  const res = td[4]?.querySelector('span') ?? td[4];
  const isFullAC = !!res?.classList.contains('result-ac');
  const code =
    document.querySelector('textarea[name="source"]')?.value ??
    document.querySelector('.CodeMirror')?.CodeMirror?.getValue() ??
    null;
  return {
    url: location.href,
    titleTag: document.title,
    submissionId: td[0]?.textContent.trim() ?? '',
    user: td[1]?.textContent.trim() ?? '',
    problemId: td[2]?.textContent.trim() ?? '',
    title: td[3]?.textContent.trim() ?? '',
    result: res?.textContent.trim() ?? '',
    isFullAC,
    language: td[7]?.textContent.trim() ?? '',
    length: td[8]?.textContent.trim() ?? '',
    codeBytes: code === null ? null : new TextEncoder().encode(code).length,
    code,
  };
}
"""


def parse_submission_id(raw: str) -> str:
    raw = raw.strip()
    if raw.isdigit():
        return raw
    m = re.search(r"acmicpc\.net/source/(\d+)", raw)
    if m:
        return m.group(1)
    raise ValueError(f"Expected BOJ submission ID or https://acmicpc.net/source/<ID>, got: {raw!r}")


def find_free_port() -> int:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.bind(("127.0.0.1", 0))
        return int(s.getsockname()[1])


def find_free_display(start: int = 99, end: int = 199) -> int:
    for d in range(start, end):
        if not Path(f"/tmp/.X{d}-lock").exists() and not Path(f"/tmp/.X11-unix/X{d}").exists():
            return d
    raise RuntimeError("No free X11 display number found")


def wait_for_tcp(host: str, port: int, timeout: float = 10.0) -> None:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.settimeout(0.2)
            if s.connect_ex((host, port)) == 0:
                return
        time.sleep(0.1)
    raise TimeoutError(f"Timed out waiting for {host}:{port}")


def wait_for_x_socket(display_num: int, timeout: float = 10.0) -> None:
    sock_path = Path(f"/tmp/.X11-unix/X{display_num}")
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if sock_path.exists():
            return
        time.sleep(0.1)
    raise TimeoutError(f"Timed out waiting for X11 socket {sock_path}")


class VirtualDisplay:
    """Ephemeral Xtigervnc display + on-demand websockify/noVNC mirror."""

    def __init__(self, width: int = 1280, height: int = 800) -> None:
        self.width = width
        self.height = height
        self.display_num: int | None = None
        self.vnc_port: int | None = None
        self.http_port: int | None = None
        self._xvnc: subprocess.Popen[bytes] | None = None
        self._websockify: subprocess.Popen[bytes] | None = None

    @property
    def display_env(self) -> str:
        assert self.display_num is not None
        return f":{self.display_num}"

    def start(self) -> None:
        xvnc_bin = shutil.which("Xtigervnc") or shutil.which("Xvnc")
        if not xvnc_bin:
            raise RuntimeError(
                "No local GUI display detected and Xtigervnc/Xvnc is not installed "
                "(install tigervnc/novnc/websockify, pass --native-display if a local screen is visible, "
                "or use the agent-browser + ingest-local.py fallback)"
            )
        self.display_num = find_free_display()
        self.vnc_port = find_free_port()
        cmd = [
            xvnc_bin,
            f":{self.display_num}",
            "-geometry",
            f"{self.width}x{self.height}",
            "-depth",
            "24",
            "-rfbport",
            str(self.vnc_port),
            "-localhost",
            "-SecurityTypes",
            "None",
            "-nolisten",
            "tcp",
        ]
        self._xvnc = subprocess.Popen(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        wait_for_x_socket(self.display_num)
        wait_for_tcp("127.0.0.1", self.vnc_port)

    def start_novnc(self) -> tuple[int, str]:
        if self._websockify is not None and self.http_port is not None:
            url = f"http://127.0.0.1:{self.http_port}/vnc.html?autoconnect=true&resize=scale&reconnect=true"
            return self.http_port, url
        ws_bin = shutil.which("websockify")
        if not ws_bin or not NOVNC_WEB_DIR.is_dir():
            raise RuntimeError("novnc and websockify must be installed (sudo apt install novnc websockify)")
        assert self.vnc_port is not None
        self.http_port = find_free_port()
        cmd = [
            ws_bin,
            f"--web={NOVNC_WEB_DIR}",
            f"127.0.0.1:{self.http_port}",
            f"127.0.0.1:{self.vnc_port}",
        ]
        self._websockify = subprocess.Popen(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        wait_for_tcp("127.0.0.1", self.http_port)
        url = f"http://127.0.0.1:{self.http_port}/vnc.html?autoconnect=true&resize=scale&reconnect=true"
        return self.http_port, url

    def stop_novnc(self) -> None:
        if self._websockify is not None:
            self._websockify.terminate()
            try:
                self._websockify.wait(timeout=3)
            except subprocess.TimeoutExpired:
                self._websockify.kill()
            self._websockify = None
            self.http_port = None

    def stop(self) -> None:
        self.stop_novnc()
        if self._xvnc is not None:
            self._xvnc.terminate()
            try:
                self._xvnc.wait(timeout=3)
            except subprocess.TimeoutExpired:
                self._xvnc.kill()
            self._xvnc = None


def needs_human_interaction(page: Page, submission_id: str) -> tuple[bool, str, dict[str, Any] | None]:
    url = page.url
    if "/login" in url:
        return True, "redirected_to_login", None
    try:
        data = page.evaluate(EXTRACT_JS)
    except Exception:
        return True, "page_navigating", None

    title_lower = (data.get("titleTag") or "").lower()
    if "just a moment" in title_lower or "attention required" in title_lower or "cloudflare" in title_lower:
        return True, "cloudflare_challenge", data
    if f"/source/{submission_id}" not in url:
        return True, f"unexpected_url:{url}", data
    if not data.get("problemId") or not data.get("result"):
        # Could be 403 / access denied or still loading
        body_text = ""
        with contextlib.suppress(Exception):
            body_text = (page.locator("body").inner_text(timeout=1000) or "")[:300]
        if "403" in title_lower or "403" in body_text or "권한" in body_text or "Forbidden" in body_text:
            return True, "access_denied_need_different_account_or_login", data
        return True, "submission_table_missing", data
    return False, "ready", data


def has_native_display() -> bool:
    if sys.platform == "darwin":
        if os.environ.get("SSH_CONNECTION") or os.environ.get("SSH_TTY"):
            return False
        with contextlib.suppress(Exception):
            out = subprocess.run(
                ["launchctl", "managername"],
                capture_output=True,
                text=True,
                timeout=2,
            ).stdout.strip()
            if out and out != "Aqua":
                return False
        return True
    if sys.platform == "win32":
        return not (os.environ.get("SSH_CONNECTION") or os.environ.get("SSH_TTY"))
    return bool(os.environ.get("DISPLAY") or os.environ.get("WAYLAND_DISPLAY"))


def find_repo_root() -> Path:
    script_path = Path(__file__).resolve()
    for parent in script_path.parents:
        if (parent / "testcase").is_dir() and (parent / "tests" / "verify" / "run_problems.sh").is_file():
            return parent
    cwd = Path.cwd().resolve()
    for parent in [cwd, *cwd.parents]:
        if (parent / "testcase").is_dir():
            return parent
    raise RuntimeError("Could not locate repository root")


def run_local_ingest(
    payload: dict[str, Any],
    repo_root: Path,
    extra_args: list[str],
) -> tuple[int, dict[str, Any], str]:
    local_script = Path(__file__).resolve().parent / "ingest-local.py"
    cmd = [sys.executable, str(local_script), "-", "--repo-root", str(repo_root), *extra_args]
    proc = subprocess.run(cmd, input=json.dumps(payload), capture_output=True, text=True)
    parsed: dict[str, Any]
    try:
        parsed = json.loads(proc.stdout)
    except json.JSONDecodeError:
        parsed = {"ok": False, "error": "ingest_parse_failed", "stdout": proc.stdout, "stderr": proc.stderr}
    return proc.returncode, parsed, proc.stderr.strip()


def git_commit_ingested(repo_root: Path, saved_path: str, problem_id: str, submission_id: str) -> str:
    add_paths = [saved_path]
    meta_rel = f"testcase/boj/{problem_id}/metadata.yaml"
    diff_meta = subprocess.run(
        ["git", "status", "--porcelain", "--", meta_rel],
        cwd=str(repo_root),
        capture_output=True,
        text=True,
        check=True,
    ).stdout.strip()
    if diff_meta:
        add_paths.append(meta_rel)

    subprocess.run(["git", "add", "--", *add_paths], cwd=str(repo_root), check=True)
    msg = f"Add verified BOJ {problem_id} reference solution ({submission_id})"
    subprocess.run(["git", "commit", "-m", msg], cwd=str(repo_root), check=True, capture_output=True, text=True)
    sha = subprocess.run(
        ["git", "rev-parse", "--short", "HEAD"],
        cwd=str(repo_root),
        capture_output=True,
        text=True,
        check=True,
    ).stdout.strip()
    return sha


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Verify and ingest BOJ submission(s) using headed Playwright + Xtigervnc/noVNC auth mirroring."
    )
    parser.add_argument("submissions", nargs="+", help="BOJ submission ID(s) or https://acmicpc.net/source/<ID> URL(s)")
    parser.add_argument("--profile-dir", type=Path, default=DEFAULT_PROFILE_DIR, help="Persistent Chromium profile dir")
    parser.add_argument("--auth-timeout", type=int, default=300, help="Seconds to wait for human auth in noVNC (default: 300)")
    parser.add_argument("--no-open", action="store_true", help="Do not call `t3 browser open` automatically on auth")
    parser.add_argument("--force-vnc", action="store_true", help="Always use Xtigervnc even if a native display is detected")
    parser.add_argument("--native-display", action="store_true", help="Always use the native display instead of Xtigervnc")
    parser.add_argument("--extract-only", action="store_true", help="Only verify and print extracted JSON (do not write/ingest)")
    parser.add_argument("--no-commit", action="store_true", help="Do not git commit after ingesting")
    parser.add_argument("--repo-root", type=Path, help="Explicit repo root (auto-detected by default)")
    parser.add_argument("--filename", help="Explicit target filename (only for single submission)")
    parser.add_argument("--author", help="Optional explicit metadata.yaml authors override")
    parser.add_argument("--allow-duplicate", action="store_true", help="Allow adding even if identical correct* exists")
    parser.add_argument("--skip-verify", action="store_true", help="Skip ./tests/verify/run_problems.sh")
    args = parser.parse_args()

    try:
        submission_ids = [parse_submission_id(s) for s in args.submissions]
    except ValueError as exc:
        print(json.dumps({"ok": False, "error": "invalid_argument", "detail": str(exc)}, indent=2))
        sys.exit(2)

    if args.filename and len(submission_ids) > 1:
        print(json.dumps({"ok": False, "error": "filename_only_for_single_submission"}, indent=2))
        sys.exit(2)

    repo_root = args.repo_root.resolve() if args.repo_root else find_repo_root()
    args.profile_dir.mkdir(parents=True, exist_ok=True)
    lock_path = args.profile_dir.parent / f"{args.profile_dir.name}.lock"

    use_vnc = args.force_vnc or (not args.native_display and not has_native_display())
    vdisp: VirtualDisplay | None = None

    def cleanup(*_args: Any) -> None:
        if vdisp is not None:
            vdisp.stop()

    signal.signal(signal.SIGINT, lambda *a: (cleanup(), sys.exit(130)))
    signal.signal(signal.SIGTERM, lambda *a: (cleanup(), sys.exit(143)))

    results: list[dict[str, Any]] = []
    any_failed = False

    with lock_path.open("w") as lock_file:
        if fcntl is not None:
            fcntl.flock(lock_file.fileno(), fcntl.LOCK_EX)
        try:
            if use_vnc:
                vdisp = VirtualDisplay(VIEWPORT["width"], VIEWPORT["height"])
                vdisp.start()
                os.environ["DISPLAY"] = vdisp.display_env

            with sync_playwright() as p:
                context = p.chromium.launch_persistent_context(
                    user_data_dir=str(args.profile_dir),
                    headless=False,
                    viewport=VIEWPORT,
                    ignore_default_args=["--enable-automation"],
                    args=[
                        "--disable-blink-features=AutomationControlled",
                        "--window-position=0,0",
                        f"--window-size={VIEWPORT['width']},{VIEWPORT['height']}",
                    ],
                )
                try:
                    page = context.pages[0] if context.pages else context.new_page()

                    for sid in submission_ids:
                        url = f"https://www.acmicpc.net/source/{sid}"
                        page.goto(url, wait_until="domcontentloaded", timeout=30000)

                        need_auth, reason, data = needs_human_interaction(page, sid)
                        if need_auth:
                            mirror_info: dict[str, Any] = {
                                "event": "auth_required",
                                "submissionId": sid,
                                "reason": reason,
                                "url": page.url,
                            }
                            if vdisp is not None:
                                port, novnc_url = vdisp.start_novnc()
                                mirror_info["novncPort"] = port
                                mirror_info["novncUrl"] = novnc_url
                                if not args.no_open and shutil.which("t3"):
                                    subprocess.Popen(
                                        ["t3", "browser", "open", novnc_url],
                                        stdout=subprocess.DEVNULL,
                                        stderr=subprocess.DEVNULL,
                                    )
                            else:
                                with contextlib.suppress(Exception):
                                    page.bring_to_front()
                                mirror_info["message"] = "Please sign in to BOJ in the opened Chromium window."
                            print(json.dumps(mirror_info, ensure_ascii=False), file=sys.stderr, flush=True)

                            deadline = time.monotonic() + args.auth_timeout
                            while time.monotonic() < deadline:
                                page.wait_for_timeout(1000)
                                need_auth, reason, data = needs_human_interaction(page, sid)
                                if not need_auth:
                                    break
                            if vdisp is not None:
                                vdisp.stop_novnc()
                            if need_auth or data is None:
                                any_failed = True
                                results.append(
                                    {"ok": False, "submissionId": sid, "error": "auth_timeout", "reason": reason}
                                )
                                continue

                        assert data is not None
                        if not data.get("isFullAC"):
                            any_failed = True
                            results.append(
                                {
                                    "ok": False,
                                    "submissionId": sid,
                                    "problemId": data.get("problemId"),
                                    "result": data.get("result"),
                                    "error": "not_full_ac",
                                }
                            )
                            continue

                        if args.extract_only:
                            summary = {k: v for k, v in data.items() if k != "code"}
                            summary["ok"] = True
                            results.append(summary)
                            continue

                        extra_args: list[str] = []
                        if args.filename:
                            extra_args.extend(["--filename", args.filename])
                        if args.author:
                            extra_args.extend(["--author", args.author])
                        if args.allow_duplicate:
                            extra_args.append("--allow-duplicate")
                        if args.skip_verify:
                            extra_args.append("--skip-verify")

                        rc, ingest_res, ingest_err = run_local_ingest(data, repo_root, extra_args)
                        if ingest_err:
                            print(ingest_err, file=sys.stderr)
                        if rc != 0:
                            any_failed = True
                            results.append(ingest_res)
                            continue

                        if not args.no_commit:
                            sha = git_commit_ingested(repo_root, ingest_res["savedPath"], ingest_res["problemId"], sid)
                            ingest_res["commit"] = sha
                        results.append(ingest_res)
                finally:
                    context.close()
        finally:
            cleanup()

    output = results[0] if len(results) == 1 else {"ok": not any_failed, "results": results}
    print(json.dumps(output, ensure_ascii=False, indent=2))
    sys.exit(1 if any_failed else 0)


if __name__ == "__main__":
    main()
