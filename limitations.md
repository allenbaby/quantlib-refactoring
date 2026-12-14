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

## Tested behavior

The suite tests 14 deterministic cases covering:

- knock-in and knock-out settlement;
- calls and puts;
- no hit, upper hit, lower hit, and barrier equality;
- first-hit rebate discounting;
- terminal payoff after an early hit; and
- constructor, path-length, and unknown-type validation.

It does not exhaustively test floating-point special values, malformed discount
vectors, very large paths, performance, thread behavior, stochastic path
generation, or end-to-end option valuation.

## Scope

Only the two pinned QuantLib files and the selected path-pricer behavior are in
scope. The student refactoring intentionally retains the unused process and
random-sequence constructor dependencies to avoid an API change. Their removal is
an independently useful change demonstrated by the upstream comparison.

The test-only compatibility and upstream-adapter headers are not proposed
QuantLib production code.

