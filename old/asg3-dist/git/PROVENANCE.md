# Git track — provenance

Culled from the public Git repository at pinned revisions. Nothing here is modified
from upstream except its location in this distribution.

| | |
|---|---|
| Repository | https://github.com/git/git.git |
| Baseline ("before") | `e73686f6e4a37183bff723ceff7cd74e50361fa8` |
| Upstream result ("after") | `3fc4eab466a3758ff57d8c823f244e29550a48d2` (2024-09-17, "apply: refactor `struct image` to use a `struct strbuf`") |
| Selected file | `apply.c` (same path before and after) |
| License | GNU GPL version 2 (`COPYING`, as at the baseline commit) |

## Files in this folder

- `apply.c` — the baseline file, byte-for-byte as at the baseline commit, at its upstream path.
- `upstream-after/apply.c` — the same file at the upstream result commit.
- `upstream-change.patch` — the exact upstream diff between the two revisions of this file.
- `COPYING` — GNU GPL version 2, as at the baseline commit.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To
re-verify against upstream:

```
curl -s https://raw.githubusercontent.com/git/git/e73686f6e4a37183bff723ceff7cd74e50361fa8/apply.c | sha256sum
```

The upstream change replaces the selected image-buffer ownership path with `struct strbuf`,
which also removes several leaks. When comparing, separate the preserved functional behavior
(what the apply path does) from the improved resource behavior (lifetime and cleanup).
