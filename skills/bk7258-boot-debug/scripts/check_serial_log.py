#!/usr/bin/env python3
"""Deterministic serial boot log checker for BK7258 openVela bring-up.

Usage: python3 check_serial_log.py <log_file>
Exit codes: 0 if file parsed successfully (even when markers are missing).
"""
import re
import sys
from pathlib import Path

PATTERNS = {
    "early_a": r"(?m)^A\b|\b\[?A\]?\s*$",
    "early_b": r"(?m)^B\b|\b\[?B\]?\s*$",
    "early_c": r"(?m)^C\b|\b\[?C\]?\s*$",
    "nsh_banner": r"NuttShell\s*\(NSH\)",
    "nsh_prompt": r"(?m)^nsh>\s*",
    "fault_keywords": r"(?i)(HardFault|BusFault|UsageFault|MemManage|PANIC|Assertion failed|assert\s*\()",
    "beken_boot": r"(?i)(BK7258|armino|cpu[012]|flash|psram|GC9D01|GC2145)",
}


def main() -> int:
    if len(sys.argv) != 2:
        print("Usage: python3 check_serial_log.py <log_file>", file=sys.stderr)
        return 2

    log_path = Path(sys.argv[1])
    if not log_path.is_file():
        print(f"ERROR: log file not found: {log_path}", file=sys.stderr)
        return 1

    text = log_path.read_text(encoding="utf-8", errors="replace")
    lines = text.splitlines()
    print(f"LOG_FILE: {log_path.name}")
    print(f"BYTES: {log_path.stat().st_size}")
    print(f"LINES: {len(lines)}")

    if not text.strip():
        print("VERDICT: EMPTY_LOG")
        return 0

    found = {}
    for key, pat in PATTERNS.items():
        matches = re.findall(pat, text)
        found[key] = len(matches)
        print(f"CHECK {key}: {len(matches)}")

    if found["fault_keywords"] > 0:
        print("VERDICT: FAULT_DETECTED")
    elif found["nsh_prompt"] > 0:
        print("VERDICT: NSH_REACHED")
    elif found["early_a"] or found["early_b"] or found["early_c"]:
        print("VERDICT: EARLY_BOOT_MARKER_ONLY")
    elif found["beken_boot"] > 0:
        print("VERDICT: FACTORY_OR_SDK_LOG_DETECTED")
    else:
        print("VERDICT: UNKNOWN_OUTPUT")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
