#!/bin/sh
set -eu

cd "$(dirname "$0")/.."

echo "=== Pinned baseline ==="
./tests/run_baseline_tests.sh

echo "=== Student refactoring ==="
./tests/run_tests.sh

echo "=== Pinned upstream ==="
./tests/run_upstream_tests.sh

echo "=== Fixed-seed Monte Carlo equivalence ==="
python3 tests/verify_monte_carlo_equivalence.py

echo "=== Packaging and provenance ==="
python3 tools/validate_bundle.py .

