# FreeCAD track — provenance

Culled from the public FreeCAD repository at pinned revisions. Nothing here is modified
from upstream except its location in this distribution.

| | |
|---|---|
| Repository | https://github.com/FreeCAD/FreeCAD.git |
| Baseline ("before") | `5b30bdc2f0fca9a8c2613b471a7c218ebd96a0d3` |
| Upstream result ("after") | `9b11c36708fc98b69d4db05abc12361cf889e784` (2023-10-10, "Base/Toponaming: Refactor to extract filters to new file", Chris Hennes) |
| Selected file | `src/Base/Base64.h` — the stream filter classes live in the codec header |
| Upstream result shape | A new `src/Base/Base64Filter.h` (+340) receives the filter classes; `Base64.h` sheds them (−296); includes and `CMakeLists.txt` are updated |
| License | GNU LGPL (see `LICENSE`, as at the baseline commit) |

## Files in this folder

- `src/Base/Base64.h` and `src/Base/Base64.cpp` — the baseline files, byte-for-byte as at
  the baseline commit, at their upstream paths.
- `upstream-after/Base64.h` and `upstream-after/Base64Filter.h` — the same files at the
  upstream result commit.
- `upstream-change.patch` — the complete upstream commit in `git format-patch` form,
  covering every touched file (`Base64.cpp`, `Base64.h`, the new `Base64Filter.h`,
  `CMakeLists.txt`, `Reader.cpp`, `Writer.cpp`).
- `LICENSE` — the upstream license as at the baseline commit.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To
re-verify a file against upstream, fetch it at the pinned commit and compare hashes:

```
curl -s https://raw.githubusercontent.com/FreeCAD/FreeCAD/5b30bdc2f0fca9a8c2613b471a7c218ebd96a0d3/src/Base/Base64.h | sha256sum
```

The upstream change is a module extraction: filter classes leave the codec header for
their own cohesive header. It is the comparison baseline for your own bounded extraction,
not the specification of your design.
