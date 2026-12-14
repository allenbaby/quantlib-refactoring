#!/usr/bin/env python3
"""Verify fixed-seed Monte Carlo outputs across all three compiled variants."""

import pathlib
import re
import subprocess
import sys


ROOT = pathlib.Path(__file__).resolve().parents[1]
EXECUTABLES = {
    "baseline": ROOT / "build/test_baseline_double_barrier_path_pricer",
    "student": ROOT / "build/test_double_barrier_path_pricer",
    "upstream": ROOT / "build/test_upstream_double_barrier_path_pricer",
}
PATTERN = re.compile(r"^FIXED_SEED_MC ([^=]+)=(.+)$", re.MULTILINE)


def prices(executable: pathlib.Path) -> dict[str, str]:
    output = subprocess.check_output([executable], text=True)
    result = dict(PATTERN.findall(output))
    if len(result) != 2:
        raise RuntimeError(f"expected two Monte Carlo prices from {executable}")
    return result


observed = {name: prices(path) for name, path in EXECUTABLES.items()}
expected = observed["baseline"]

for name, values in observed.items():
    if values != expected:
        print(f"FAIL: fixed-seed Monte Carlo differs for {name}", file=sys.stderr)
        print(f"baseline={expected}", file=sys.stderr)
        print(f"{name}={values}", file=sys.stderr)
        sys.exit(1)

print(
    "PASS: fixed-seed Monte Carlo prices are identical across "
    "baseline, student, and upstream"
)
for label, value in expected.items():
    print(f"  {label}={value}")

