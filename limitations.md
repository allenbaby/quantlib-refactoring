# Limitations

## Build boundary

The culled assignment package does not include the complete QuantLib repository,
and QuantLib is not installed in the execution environment. A full library build
was therefore not performed. Instead, the tests compile the actual selected
production `.cpp` against a compatibility header limited to the types the path
pricer uses.

This is stronger than reimplementing the algorithm in a test, but it does not
verify integration with QuantLib's complete headers, build system, binary ABI, or
Monte Carlo engine factory.

`extraction-source-map.json` records the exact selected-source checksums, every
stubbed dependency and its semantic role, and the fixed-seed harness boundary.

## Tested behavior

The suite tests 14 deterministic cases covering:

- knock-in and knock-out settlement;
- calls and puts;
- no hit, upper hit, lower hit, and barrier equality;
- first-hit rebate discounting;
- terminal payoff after an early hit; and
- constructor, path-length, and unknown-type validation.

The fixed-seed harness generates 4,096 three-step paths and prices the full set
with the actual selected `DoubleBarrierPathPricer::operator()`. It demonstrates
identical aggregate prices before and after refactoring, but it is not the full
QuantLib `MCDoubleBarrierEngine` integrated with QuantLib's stochastic process.

The suite does not exhaustively test floating-point special values, malformed
discount vectors, very large paths, performance, thread behavior, or the full
QuantLib build/ABI.

## Scope

Only the two pinned QuantLib files and selected path-pricer behavior are in
scope. The refactoring removes the unused process and random-generator
dependencies, changes the selected constructor and its sole in-repository call
site, directly queries the terminal price, and extracts the shared scan.

The test-only compatibility and upstream-adapter headers are not proposed
QuantLib production code.

`astyle` is not installed in the execution environment. The two production
files retain QuantLib's existing four-space layout and were checked for trailing
whitespace with `git diff --check`; no bulk reformat was mixed into the change.

## Reproduce and roll back

Run all baseline, student, upstream, Monte Carlo equivalence, packaging, and
provenance checks with:

```sh
./tests/run_all.sh
```

Restore only the selected production files to their imported baseline with:

```sh
git restore --source=d783f52dad38ca4e4f68817b720bd22b3c10553e -- \
  ql/experimental/barrieroption/mcdoublebarrierengine.cpp \
  ql/experimental/barrieroption/mcdoublebarrierengine.hpp
```

