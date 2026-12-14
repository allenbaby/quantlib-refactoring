# Assignment rubric audit

This audit maps the December 14, 2026 assignment PDF to repository evidence.
It supports review; the instructor and separate defense determine the grade.

## UML class hierarchy design - 15%

- Editable source: `diagrams/class-hierarchy.drawio`
- Rendered image: `diagrams/class-hierarchy.svg`
- Shows `PathPricer<Path>` inheritance, engine creation, payoff value ownership,
  borrowed `Path`, file-local scan dependency, and removed process/RNG links.
- Responsibilities and ownership direction are explained in `design.md`.
- Commit `3758513` precedes dependency-removal commit `9f096f7`.

## UML object links - 20%

- Editable source: `diagrams/object-sequence.drawio`
- Rendered image: `diagrams/object-sequence.svg`
- Traces a concrete engine/model/pricer/scan/payoff interaction.
- Shows shared path-pricer retention, path borrowing, value ownership, messages,
  return values, and absence of process/RNG links.

## Refactored code and build files - 35%

- Bounded production files are only the two pinned QuantLib files under `ql/`.
- `firstBarrierHit` extracts the duplicated inclusive scan.
- `DoubleBarrierPathPricer` no longer owns the unused stochastic process or RNG.
- `MCDoubleBarrierEngine::pathPricer()` no longer creates/passes the dead RNG.
- Active payoff queries `path.back()` directly.
- `implementation.patch` contains the complete production-only change.
- `git diff --check` verifies whitespace; original license headers remain.
- `extraction-source-map.json` maps exact sources, hashes, stubs, and semantics.

## Passing tests - 30%

- `./tests/run_all.sh` is the one-command reproduction entry point.
- 19 named checks exceed the minimum eight and cover calls, puts, knock-in,
  knock-out, low/high/neither, equality, first/last-step crossings, rebate
  discount timing, empty/error and dispatch cases.
- Two 4,096-path fixed-seed Monte Carlo prices are identical across baseline,
  student, and upstream binaries.
- Commands, tools, expected/actual values, and exit status are recorded under
  `evidence/`.
- The packaging/provenance validator passes as part of the same command.

## Other required repository items

- `manifest.json`: complete provenance, symbols, tools, contract, license, and
  one-command entry point.
- `baseline.md`: behavioral contract, method, reproduction, and rollback.
- `comparison.md`: three symbol/hunk comparisons, effects, random-generator
  reasoning, AI disclosure, and upstream-code disclosure.
- `limitations.md`: honest build/harness limits and rollback.
- `history.txt`: small ordered commits and UML-before-implementation evidence.
- `LICENSE.TXT` and original source headers: retained.

## External actions that cannot be proven by repository contents

- Push to a private GitHub repository.
- Share that repository with the instructor.
- Upload the final ZIP and paste the private GitHub URL by the Canvas deadline.
- Complete the separate 40-point defense, citing relative paths and symbols or
  test names in every response.

