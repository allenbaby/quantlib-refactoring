#!/bin/sh
set -eu

cd "$(dirname "$0")/.."

echo "=== Pinned baseline ==="
./tests/run_baseline_tests.sh

echo "=== Student refactoring ==="
./tests/run_tests.sh

echo "=== Pinned upstream ==="
./tests/run_upstream_tests.sh

echo "=== Packaging and provenance ==="
python3 tools/validate_bundle.py .

