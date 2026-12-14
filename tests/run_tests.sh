#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
mkdir -p build

test_cxx="${CXX:-c++}"
"$test_cxx" \
    -std=c++17 \
    -Wall -Wextra -Wpedantic -Wno-unused-variable \
    -Itests/stubs-refactored \
    ql/experimental/barrieroption/mcdoublebarrierengine.cpp \
    tests/test_double_barrier_path_pricer.cpp \
    -o build/test_double_barrier_path_pricer

./build/test_double_barrier_path_pricer

