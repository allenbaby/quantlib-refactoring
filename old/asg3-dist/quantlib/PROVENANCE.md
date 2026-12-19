# QuantLib track — provenance

Culled from the public repository of **QuantLib**, the open-source C++ library for quantitative
finance, at pinned revisions. Nothing here is modified from upstream except its location in this
distribution. This track connects to Assignment #2 (the options market model): the selected class
prices double-barrier options — calls and puts that knock in or knock out when the underlying price
crosses a low or a high barrier — by Monte Carlo simulation.

| | |
|---|---|
| Repository | https://github.com/lballabio/QuantLib |
| Baseline ("before") | [`32bb59db30e8bb402a1b5d47c453f207d826c1fb`](https://github.com/lballabio/QuantLib/tree/32bb59db30e8bb402a1b5d47c453f207d826c1fb) |
| Upstream result ("after") | [`aa7fd6312457eae9f4714031cd2a7dc7edff07e1`](https://github.com/lballabio/QuantLib/commit/aa7fd6312457eae9f4714031cd2a7dc7edff07e1) — "Remove redundant variables + Refactoring" (2020-04-30) |
| Selected files | `ql/experimental/barrieroption/mcdoublebarrierengine.cpp`, `.hpp` (same paths before and after) |
| Language / build | C++; QuantLib builds with CMake or autotools. A full library build is optional — see the build note on the assignment page |
| License | QuantLib's modified BSD license (`LICENSE.TXT`, as at the baseline commit) |

## Files in this folder

- `ql/experimental/barrieroption/mcdoublebarrierengine.cpp`, `.hpp` — the baseline files,
  byte-for-byte as at the baseline commit, at their upstream paths.
- `upstream-after/mcdoublebarrierengine.cpp`, `upstream-after/mcdoublebarrierengine.hpp` — the same
  files at the upstream result commit.
- `upstream-change.patch` — the exact upstream diff between the two revisions of these files.
- `LICENSE.TXT` — QuantLib's license, as at the baseline commit.

## The design problem

At the baseline, `DoubleBarrierPathPricer` carries dependencies it never uses for pricing (a
stochastic process and a separately seeded random-sequence generator that it advances on every
path), tracks the asset price in a temporary that only ever ends as the path's terminal value, and
repeats the barrier-crossing scan once for knock-out and once for knock-in. Upstream removed the
dead parameters and fields and replaced the temporary with a query for the terminal price; the
duplicated scan remains.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To re-verify
against upstream:

```
curl -s https://raw.githubusercontent.com/lballabio/QuantLib/32bb59db30e8bb402a1b5d47c453f207d826c1fb/ql/experimental/barrieroption/mcdoublebarrierengine.cpp | sha256sum
```
