# Baseline characterization

## Selected behavior

The selected symbol is `QuantLib::DoubleBarrierPathPricer::operator()`, plus
constructor validation needed to create the object. At baseline, the operator has
two nearly identical loops: one for `DoubleBarrier::KnockOut` and one for
`DoubleBarrier::KnockIn`.

## Behavioral contract

For a path with at least two samples:

1. A barrier is hit when a sample after the initial value is less than or equal
   to the low barrier, or greater than or equal to the high barrier.
2. The first barrier hit determines the knock-out rebate discount time.
3. A knock-out option with no hit pays its vanilla payoff at the terminal path
   value, discounted at the terminal discount factor.
4. A knock-out option with a hit pays the rebate discounted at the first hit.
5. A knock-in option with a hit pays its vanilla payoff at the terminal path
   value, discounted at the terminal discount factor.
6. A knock-in option with no hit pays the rebate discounted at the terminal
   discount factor.
7. Call and put payoff behavior, inclusive barrier comparisons, and the existing
   constructor/path/type validation failures remain unchanged.

The refactoring must not change these results for the same inputs.

## Characterization method

The assignment distribution contains two selected QuantLib files rather than the
full QuantLib dependency graph. The test build therefore compiles the unmodified
production `.cpp` with a test-only compatibility header that supplies the exact
types used by `DoubleBarrierPathPricer`. Tests execute the production constructor
and call operator; they do not duplicate the pricing algorithm.

The 19 named checks cover knock-in and knock-out paths, calls and puts, upper and
lower hits, boundary equality, first-step and last-step crossings, first-hit
discounting, use of the terminal value after an early hit, empty/error cases,
dispatch failure, and fixed-seed Monte Carlo prices.

## One-command reproduction and rollback

Run every baseline, student, upstream, and packaging check with:

```sh
./tests/run_all.sh
```

To restore the selected production files to the exact imported baseline in a
working tree, use:

```sh
git restore --source=d783f52dad38ca4e4f68817b720bd22b3c10553e -- \
  ql/experimental/barrieroption/mcdoublebarrierengine.cpp \
  ql/experimental/barrieroption/mcdoublebarrierengine.hpp
```

This rollback command intentionally changes only the two selected production
files; tests, evidence, and provenance remain available.

