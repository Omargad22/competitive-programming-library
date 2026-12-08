#!/usr/bin/env python3
"""
Automated validation script for the Competitive Programming Library.
Compiles every standalone .cpp file with g++ (-std=c++17 or c++20, -O2, -Wall, -Wextra)
and executes it to verify all built-in assertions and tests pass.
"""

import argparse
import os
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# Files that require interactive stdin or intentionally demonstrate templates/sanitizers
# without self-terminating tests can be listed here if needed.
SKIP_RUN = {
    "14_interactive_problems/interactive_protocol.cpp",
    "14_interactive_problems/query_handling.cpp",
    "14_interactive_problems/flushing_output.cpp",
    "14_interactive_problems/debugging_interactive.cpp",
    "16_templates/default_contest_template.cpp",
    "16_templates/icpc_team_template.cpp",
}


def find_cpp_files(filter_dir: str | None = None) -> list[Path]:
    base = ROOT / filter_dir if filter_dir else ROOT
    files = sorted(base.rglob("*.cpp"))
    return [f for f in files if "build" not in f.parts and ".git" not in f.parts]


def validate_file(cpp_path: Path, std: str, tmp_dir: Path) -> tuple[Path, bool, str, float]:
    rel = cpp_path.relative_to(ROOT).as_posix()
    exe_name = rel.replace("/", "_").replace(".cpp", "")
    if os.name == "nt":
        exe_name += ".exe"
    exe_path = tmp_dir / exe_name

    compile_cmd = [
        "g++",
        f"-std={std}",
        "-O2",
        "-Wall",
        "-Wextra",
        "-Wshadow",
        str(cpp_path),
        "-o",
        str(exe_path),
    ]

    t0 = time.perf_counter()
    res = subprocess.run(compile_cmd, capture_output=True, text=True)
    if res.returncode != 0:
        return cpp_path, False, f"COMPILE ERROR:\n{res.stderr.strip()}", time.perf_counter() - t0

    if rel not in SKIP_RUN:
        run_res = subprocess.run([str(exe_path)], capture_output=True, text=True, timeout=15)
        if run_res.returncode != 0:
            return (
                cpp_path,
                False,
                f"RUNTIME ERROR (exit {run_res.returncode}):\n{run_res.stderr.strip()}",
                time.perf_counter() - t0,
            )

    return cpp_path, True, "OK", time.perf_counter() - t0


def main() -> int:
    parser = argparse.ArgumentParser(description="Compile and test all CP library .cpp files.")
    parser.add_argument("--std", default="c++17", choices=["c++17", "c++20"], help="C++ standard")
    parser.add_argument("--dir", default=None, help="Optional subdirectory to validate")
    parser.add_argument("--jobs", type=int, default=4, help="Parallel worker threads")
    args = parser.parse_args()

    files = find_cpp_files(args.dir)
    if not files:
        print("No .cpp files found.")
        return 0

    print(f"Validating {len(files)} file(s) with -std={args.std}...")
    failed = []

    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futures = {pool.submit(validate_file, f, args.std, tmp_dir): f for f in files}
            for fut in as_completed(futures):
                path, ok, msg, elapsed = fut.result()
                rel = path.relative_to(ROOT).as_posix()
                if ok:
                    print(f"  [PASS] {rel} ({elapsed:.2f}s)")
                else:
                    print(f"  [FAIL] {rel} ({elapsed:.2f}s)\n{msg}")
                    failed.append((rel, msg))

    print(f"\nSummary: {len(files) - len(failed)}/{len(files)} passed.")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
