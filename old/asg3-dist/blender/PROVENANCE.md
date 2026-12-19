# Blender track — provenance

Culled from the public Blender repository at pinned revisions. Nothing here is modified
from upstream except its location in this distribution.

| | |
|---|---|
| Repository | https://github.com/blender/blender.git |
| Baseline ("before") | `47ce7bbecc57bf5a6e648d18db035d2ee78f43e7` |
| Upstream result ("after") | `b550d0be23284b6fe1fd991a490d78e6d3b6ba25` (2026-06-08, "Cleanup: Move anim_filter.c to C++") |
| Selected file | `source/blender/editors/animation/anim_filter.c` → `anim_filter.cc` |
| License | GNU GPL; the file's SPDX header declares GPL-2.0-or-later. `COPYING` is the upstream license statement at the baseline commit. |

## Files in this folder

- `source/blender/editors/animation/anim_filter.c` — the baseline file, byte-for-byte as at the
  baseline commit. The upstream path is preserved so this file maps 1:1 onto the repository.
- `upstream-after/anim_filter.cc` — the same file at the upstream result commit, for the
  comparison phase.
- `upstream-change.patch` — the exact upstream diff between the two (`a/` = before, `b/` = after).
- `COPYING` — the upstream license statement at the baseline commit.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To
re-verify any file against upstream, fetch it at the pinned commit and compare hashes:

```
curl -s https://raw.githubusercontent.com/blender/blender/47ce7bbecc57bf5a6e648d18db035d2ee78f43e7/source/blender/editors/animation/anim_filter.c | sha256sum
```

The upstream change is chiefly a C-to-C++ migration of the whole animation directory, so its
diff mixes the mechanical rename and include changes with the substantive ones. It is a
comparison baseline, not the specification of your own refactoring.
