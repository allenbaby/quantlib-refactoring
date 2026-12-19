# Digital track — provenance

Culled from the public repository of **Digital**, H. Neemann's Java simulator for digital logic
circuits, at pinned revisions. Nothing here is modified from upstream except its location in this
distribution. This track connects to Assignment #1 (the four-bit adder built from logic gates):
`Add` is Digital's multi-bit adder component with carry-in and carry-out, and `Sub` is its subtractor.

| | |
|---|---|
| Repository | https://github.com/hneemann/Digital |
| Baseline ("before") | [`a4789afc8c7b94a713e70ac88808907b1607a2d4`](https://github.com/hneemann/Digital/tree/a4789afc8c7b94a713e70ac88808907b1607a2d4) |
| Upstream result ("after") | [`31cd0d1b4b6cc5009f681dea692c17ed9303464a`](https://github.com/hneemann/Digital/commit/31cd0d1b4b6cc5009f681dea692c17ed9303464a) — "refactored the add-sub dependency" (2016-08-20) |
| Selected files | `src/main/java/de/neemann/digital/core/arithmetic/Add.java`, `Sub.java` (same paths before and after) |
| Language / build | Java; the project builds with Maven (`mvn package`) |
| License | GNU GPL v3 (`LICENSE`, as at the baseline commit) |

## Files in this folder

- `src/main/java/de/neemann/digital/core/arithmetic/Add.java`, `Sub.java` — the baseline files,
  byte-for-byte as at the baseline commit, at their upstream paths.
- `upstream-after/Add.java`, `upstream-after/Sub.java` — the same files at the upstream result commit.
- `upstream-change.patch` — the exact upstream diff between the two revisions of these files.
- `LICENSE` — GNU GPL v3, as at the baseline commit.

## The design problem

At the baseline, `Sub extends Add` and overrides `readInputs()`, reaching directly into four
`protected` fields of its superclass (`a`, `b`, `cIn`, `value`). The subclass depends on the
superclass's representation, not on its behavior. Upstream encapsulated the fields and introduced a
protected hook for the arithmetic (a template method), so `Sub` overrides only the operation.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To re-verify
against upstream:

```
curl -s https://raw.githubusercontent.com/hneemann/Digital/a4789afc8c7b94a713e70ac88808907b1607a2d4/src/main/java/de/neemann/digital/core/arithmetic/Add.java | sha256sum
```
