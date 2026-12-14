#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
mkdir -p build

test_cxx="${CXX:-c++}"
"$test_cxx" \
    -std=c++17 \
    -Wall -Wextra -Wpedantic \
    -Itests/stubs-upstream \
    upstream-reference/mcdoublebarrierengine.cpp \
    tests/test_double_barrier_path_pricer.cpp \
    -o build/test_upstream_double_barrier_path_pricer

./build/test_upstream_double_barrier_path_pricer

