# Refactoring design

## Problem

`DoubleBarrierPathPricer::operator()` performs the same inclusive barrier scan
twice. The `KnockOut` and `KnockIn` cases differ only in whether a hit activates
or deactivates the option. Both loops:

- visit path elements 1 through `n - 1`;
- test `price >= barrierHigh_ || price <= barrierLow_`;
- record the first hit index; and
- use the terminal path value when an active option is paid.

This duplication makes the financial boundary rule easy to change in one branch
but not the other. It also obscures that barrier observation and option-type
settlement are separate decisions.

## Proposed design

Introduce a file-local function in `mcdoublebarrierengine.cpp`:

```text
firstBarrierHit(path, lowBarrier, highBarrier) -> Size or Null<Size>()
```

The helper owns only the common observation rule. `operator()` will:

1. validate the path length as before;
2. invoke the common scan once;
3. derive active/inactive state from barrier type and hit presence; and
4. select the unchanged payoff or rebate calculation.

The helper belongs in an unnamed namespace because it is an implementation
detail, requires no object state beyond explicit parameters, and should not
enlarge QuantLib's public header API.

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

This table is equivalent to the two baseline branches. Constructor validation,
the minimum path length, unknown-type failure, payoff construction, discount
selection, and public signatures remain unchanged.

## Scope decisions

This student design addresses duplicated barrier observation without changing
the constructor or engine call site. The baseline's unused stochastic-process
and random-sequence dependencies are deliberately left in place for API
compatibility in this bounded refactoring. They will be evaluated separately
against the historical upstream change in `comparison.md`.

## Risks and controls

- **Off-by-one error:** scanning starts at index 1, matching the original loops.
- **Changed boundary semantics:** comparisons remain inclusive at both barriers.
- **Wrong rebate time:** the helper returns immediately at the first hit.
- **Wrong post-hit payoff value:** active options explicitly use `path.back()`.
- **Unknown enum handling:** settlement retains an explicit failing default.

The unchanged characterization suite covers each of these controls.

