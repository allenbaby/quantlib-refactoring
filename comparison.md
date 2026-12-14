# Comparison with the historical upstream change

## Summary

Both implementations preserve the characterized path-pricing results, but they
target different maintainability problems. The student implementation removes
the duplicated barrier scan while preserving the public constructor. Historical
upstream removes unused dependencies and temporary values while retaining the two
similar scan branches.

The same 14-check suite passes against the baseline, student refactoring, and
pinned upstream implementation.

## Side-by-side comparison

| Concern | Student implementation | Historical upstream |
|---|---|---|
| Barrier scan | One file-local `firstBarrierHit` helper | Separate KnockOut and KnockIn loops remain |
| Boundary rule | Written once | Still written twice |
| First-hit index | Returned directly by the helper | Assigned within each branch |
| Terminal price | Uses `path.back()` directly | Stores `path.back()` in `terminal_price` |
| Stochastic process dependency | Retained for constructor compatibility | Removed from constructor and object state |
| Random sequence dependency | Retained, including its baseline advancement | Removed from construction, state, and execution |
| Engine call site | Unchanged | Stops creating/passing the unused generator and process |
| Header/API impact | None | Constructor signature and private layout change |
| Primary benefit | One authoritative barrier-observation rule | Less coupling, state, and unnecessary work |

## Common behavior

Both versions preserve inclusive low/high barrier comparisons, start observation
at the second path node, select the first hit for a knock-out rebate, use the
terminal path value for active option payoff, discount knock-in no-hit rebates at
maturity, and retain the original validation messages.

Both also remove the baseline's incremental `asset_price` bookkeeping. At
baseline, that variable always becomes `path.back()` before an active payoff is
calculated, so direct terminal access is equivalent.

## Design tradeoffs

The student version is safer for source compatibility: existing code can still
construct `DoubleBarrierPathPricer` with the original process and sequence
arguments. Its cost is that those objects remain coupled to the pricer and the
unused sequence is still advanced on each call. Keeping that advancement also
minimizes non-result state changes relative to baseline, although the generated
values never affect pricing.

Upstream's narrower constructor better reflects the actual needs of the class.
It reduces memory, construction work, and misleading dependencies, but changes
the direct constructor API and leaves duplicated financial boundary logic.

## Preferred follow-up

A follow-up production change could combine both strengths: first migrate call
sites to upstream's dependency-free constructor, then retain the student's
single-scan helper. Those should be separate commits because constructor/API
cleanup and algorithm-structure cleanup have different review and compatibility
risks.

## Evidence

- `evidence/baseline.txt`: 14 checks pass on the pinned baseline.
- `evidence/refactored.txt`: the same 14 checks pass on the student commit.
- `evidence/upstream.txt`: the same 14 checks pass on the pinned upstream files.
- `upstream-reference/upstream-change.patch`: exact supplied historical diff.

