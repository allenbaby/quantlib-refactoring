# QuantLib Double-Barrier Path Pricer Refactoring

CSC 582 Assignment 3 project using the pinned QuantLib track. The project
characterizes and refactors `DoubleBarrierPathPricer` while retaining QuantLib's
original license and source headers.

## Scope

- Baseline: `32bb59db30e8bb402a1b5d47c453f207d826c1fb`
- Upstream comparison: `aa7fd6312457eae9f4714031cd2a7dc7edff07e1`
- Selected production files:
  `ql/experimental/barrieroption/mcdoublebarrierengine.cpp` and `.hpp`
- Selected behavior: double-barrier hit detection and knock-in/knock-out payoff
  selection in `DoubleBarrierPathPricer::operator()`
- Bounded change: remove dead process/random-generator dependencies, query the
  terminal path value directly, and extract one shared barrier scan

## Reproduce

```sh
./tests/run_all.sh
```

The test harness compiles the actual selected `.cpp` file against a small,
test-only compatibility header. This isolates the path-pricing algorithm because
the culled assignment distribution does not include the complete QuantLib build.
The compatibility layer is not production code and does not replace the selected
implementation.

The one-command entry point compiles and runs the exact pinned baseline, student
implementation, and pinned upstream result; verifies two fixed-seed Monte Carlo
prices across all three; and runs the packaging/provenance validator.

## Submission

The Canvas instructions set the deadline as **Tuesday, December 15, 2026 at
11:59 PM Pacific**. Submit a ZIP snapshot and the private GitHub URL, then take
the separate defense against that submitted repository state.

