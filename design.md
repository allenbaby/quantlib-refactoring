# Refactoring design

## Problem

`DoubleBarrierPathPricer` has three structural problems at the pinned baseline:

1. `operator()` repeats the same inclusive barrier scan for `KnockOut` and
   `KnockIn`.
2. It stores a stochastic process and random-sequence generator that never
   contribute to a price. Each call advances the generator but discards the
   generated vector.
3. It tracks `asset_price` through the loop even though every active result uses
   only the terminal value, `path.back()`.

The duplicated financial boundary rule can drift, while the dead dependencies
make a path-pricing object appear responsible for path generation that actually
belongs to the Monte Carlo layer.

## Proposed design

Introduce a file-local function in `mcdoublebarrierengine.cpp`:

```text
firstBarrierHit(path, lowBarrier, highBarrier) -> Size or Null<Size>()
```

The helper owns only the common observation rule. `operator()` will validate
the path, invoke the scan once, derive active state from barrier type and hit
presence, and select the unchanged payoff or rebate calculation.

Remove `diffProcess_` and `sequenceGen_` from `DoubleBarrierPathPricer`, remove
their constructor parameters, and update the sole in-repository construction
site in `MCDoubleBarrierEngine::pathPricer()`. Query `path.back()` directly when
an active option is paid.

The scan helper belongs in an unnamed namespace because it owns no state and
should not enlarge QuantLib's public header API.

## Behavior-preservation argument

Let `H` be true exactly when the original loop finds an index `i` for which
`path[i] >= barrierHigh_ || path[i] <= barrierLow_`. The helper uses the same
iteration order, inclusive comparisons, and first-hit index.

| Barrier type | `H` | Active | Result |
|---|---:|---:|---|
| KnockOut | false | true | terminal payoff × terminal discount |
| KnockOut | true | false | rebate × first-hit discount |
| KnockIn | false | false | rebate × terminal discount |
| KnockIn | true | true | terminal payoff × terminal discount |

This is equivalent to the baseline branches. Constructor validation, minimum
path length, unknown-type failure, payoff construction, and discount selection
remain unchanged. The selected path-pricer constructor becomes narrower; its
only in-repository caller changes with it.

Removing the random generator cannot change a price. The baseline stores
`nextSequence().value` in local `u`, but neither `u` nor `sequenceGen_` appears
on a data-flow path to `isOptionActive`, `knockNode`, `payoff_`, `discounts_`, or
the returned `Real`. Likewise, `diffProcess_` is stored but never queried. The
fixed-seed Monte Carlo cases make this reasoning executable.

## Class organization and ownership

`DoubleBarrierPathPricer` remains a concrete subtype of `PathPricer<Path>`.
`MCDoubleBarrierEngine` creates it, and the Monte Carlo model retains it through
the path-pricer interface. The pricer owns `PlainVanillaPayoff` and its discount
vector by value. Each `Path` is borrowed as a const reference for one call. The
file-local helper borrows that path and owns no state.

After refactoring, the pricer neither owns nor aliases a stochastic process or
random generator. Generated-path ownership stays in the Monte Carlo layer and
settlement ownership stays in the path pricer.

The required UML views are:

- `diagrams/class-hierarchy.*`: inheritance, creation, value ownership, and
  dependencies in the proposed class structure.
- `diagrams/object-sequence.*`: a concrete caller trace from engine construction
  through one knock-out path price.

The earlier activity diagrams remain as versioned supporting views showing the
control-flow extraction before and after the first implementation step.

## Risks and controls

- **Off-by-one error:** scanning starts at index 1, matching the original loops.
- **Changed boundary semantics:** comparisons remain inclusive at both barriers.
- **Wrong rebate time:** the helper returns immediately at the first hit.
- **Wrong post-hit payoff value:** active options use `path.back()`.
- **Unknown enum handling:** the failing default is retained.
- **Hidden RNG effect:** identical 4,096-path fixed-seed results are required for
  baseline, student, and upstream variants.
- **Ownership regression:** UML makes removed process/generator links explicit
  while retaining payoff and discount value ownership.

The 19-case characterization suite covers these controls.

