# Comparison with the historical upstream change

## Result

Baseline, student, and pinned upstream implementations pass the same 19 named
checks. Their two 4,096-path fixed-seed Monte Carlo prices are bit-for-bit equal:

```text
knock-out call = 5.5867774908204222
knock-in put   = 10.277487283443939
```

Both refactorings remove dead dependencies and use the terminal path query. The
student implementation additionally extracts the duplicated barrier scan that
upstream left in place.

## Concrete comparison 1: constructor and owned state

In baseline `DoubleBarrierPathPricer::DoubleBarrierPathPricer`, hunk around the
constructor parameters, both `diffProcess` and `sequenceGen` are accepted and
copied to `diffProcess_` and `sequenceGen_`. Baseline never queries the process,
and `operator()` discards `sequenceGen_.nextSequence().value` in local `u`.

Both the student and upstream hunks remove those parameters and fields. Both
also update `MCDoubleBarrierEngine::pathPricer()` so it no longer creates a
separately seeded generator or passes `process_`.

Effect: coupling and ownership improve. The path pricer owns only settlement
inputs it uses; process and path-generation responsibilities stay in the engine.
The constructor/API becomes narrower, and the sole in-repository caller changes
atomically.

## Concrete comparison 2: terminal-price bookkeeping

Baseline `DoubleBarrierPathPricer::operator()` initializes `asset_price`, updates
it for every path node, and assigns `path.back()` after a hit. Its value at every
active return is therefore the terminal path value.

Upstream replaces the temporary with `terminal_price = path.back()`. The student
implementation queries `path.back()` directly in the payoff expression.

Effect: both remove misleading mutable state and improve cohesion. Upstream's
name can aid debugging; the direct student query makes the invariant explicit
with one less local. Both return identical prices.

## Concrete comparison 3: duplicated barrier scan

Upstream retains two loops in `DoubleBarrierPathPricer::operator()`, each testing
`new_asset_price >= barrierHigh_ || new_asset_price <= barrierLow_` and recording
`knockNode`.

The student hunk adds file-local `firstBarrierHit(const Path&, Real, Real)` and
calls it once. The `activeOnHit == barrierWasHit` expression then captures the
four-row knock-in/knock-out state table documented in `design.md`.

Effect: cohesion improves because one helper owns barrier observation and the
operator owns settlement. The inclusive financial boundary rule has one source,
so knock-in and knock-out cannot drift. The helper is file-local, avoiding a new
public API or ownership relationship.

## Why random-generator removal cannot alter a price

The baseline call to `nextSequence()` has no data-flow path to the return value:
its vector is assigned to `u`, and `u` is never read. The privately stored
generator cannot be observed by a caller. All price inputs come from `path`,
barrier/payoff fields, and `discounts_`. Removing the generator changes only
dead work, not the sampled paths supplied by the Monte Carlo model. The explicit
fixed-seed equivalence check confirms the static argument dynamically.

## AI assistance and upstream-code disclosure

OpenAI Codex assisted with repository setup, test-harness construction, test and
documentation drafting, UML source generation, C++ edits, and verification. The
student must review the repository and be able to explain every symbol and test
before the defense.

The supplied upstream patch and `upstream-after` files were inspected and are
preserved under `upstream-reference/` for comparison and executable evidence.
The dependency-removal portion intentionally reaches the same design as
upstream because that is part of the assigned QuantLib boundary. The student
implementation's `firstBarrierHit` extraction and active-state formulation are
not present in upstream. No upstream file was substituted wholesale for either
selected production file.

## Evidence paths

- `evidence/baseline.txt`: exact pinned baseline, 19 checks.
- `evidence/refactored.txt`: student implementation, same 19 checks.
- `evidence/upstream.txt`: pinned upstream result, same 19 checks.
- `upstream-reference/upstream-change.patch`: exact historical diff.

