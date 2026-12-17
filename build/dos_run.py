#!/usr/bin/env python3
"""Minimal headless DOSBox-X runner for DJGPP assembly/link commands."""
from __future__ import annotations

import argparse
import os
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

HEADLESS_ARGS = [
    "-nogui", "-nomenu", "-nopromptfolder", "-fastlaunch",
    "-set", "mixer nosound=true",
    "-set", "midi mididevice=none",
]


def _reap(work: Path) -> None:
    needle = f"mount c {work}"
    try:
        out = subprocess.run(["ps", "-eo", "pid,args"], capture_output=True, text=True).stdout
    except OSError:
        return
    for line in out.splitlines()[1:]:
        if "dosbox-x" in line and needle in line:
            try:
                os.kill(int(line.split(None, 1)[0]), signal.SIGTERM)
            except (ValueError, ProcessLookupError):
                pass


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--work", type=Path, required=True)
    ap.add_argument("--mount", nargs=2, action="append", default=[])
    ap.add_argument("--set", dest="env_sets", action="append", default=[])
    ap.add_argument("--cmd", action="append", required=True)
    ap.add_argument("--timeout", type=int, default=1800)
    args = ap.parse_args()

    dosbox = shutil.which("dosbox-x")
    if not dosbox:
        sys.stderr.write("error: dosbox-x not found in PATH\n")
        return 2

    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    cmd = [dosbox, *HEADLESS_ARGS, "-c", f"mount c {work}"]
    for drive, path in args.mount:
        cmd += ["-c", f"mount {drive} {Path(path).resolve()}"]
    for kv in args.env_sets:
        cmd += ["-c", f"set {kv}"]
    for c in args.cmd:
        cmd += ["-c", c]
    cmd += ["-c", "exit"]

    env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
    proc = subprocess.Popen(cmd, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                            start_new_session=True)
    try:
        rc = proc.wait(timeout=args.timeout)
    except subprocess.TimeoutExpired:
        try:
            os.killpg(proc.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        _reap(work)
        sys.stderr.write(f"error: dosbox-x timed out after {args.timeout}s\n")
        return 124
    time.sleep(0.1)
    _reap(work)
    return rc


if __name__ == "__main__":
    sys.exit(main())
