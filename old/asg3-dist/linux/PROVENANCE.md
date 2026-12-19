# Linux kernel track — provenance

Culled from the public Linux kernel history at pinned revisions. Nothing here is modified
from upstream except its location in this distribution.

| |---|
|---|---|
| Repository | https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git (mirror: https://github.com/torvalds/linux.git) |
| Baseline ("before") | `7a839d9ed76f945d3b224e64904bf81f2bb7e9c0` |
| Upstream result ("after") | `a4836d617168c883e18f570f30304e7f98978657` (2026-10-12, "NFSD: Refactor nfsd_proc_create()") |
| Selected file | `fs/nfsd/nfsproc.c` — `nfsd_proc_create` mixes decoding, validation and execution |
| Upstream result shape | A single-file refactor (+71/−67) that restructures the CREATE procedure into bounded helpers while preserving wire behavior |
| License | GNU GPL version 2 (`COPYING`, as at the baseline commit) |

## Files in this folder

- `fs/nfsd/nfsproc.c` — the baseline file, byte-for-byte as at the baseline commit, at its
  upstream path (1238 lines).
- `upstream-after/nfsproc.c` — the same file at the upstream result commit.
- `upstream-change.patch` — the complete upstream commit in `git format-patch` form.
- `COPYING` — GNU GPL version 2, as at the baseline commit.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To
re-verify a file against upstream, fetch it at the pinned commit and compare hashes:

```
curl -s https://raw.githubusercontent.com/torvalds/linux/7a839d9ed76f945d3b224e64904bf81f2bb7e9c0/fs/nfsd/nfsproc.c | sha256sum
```

The upstream change is a procedural decomposition of one NFS procedure. It is the
comparison baseline for your own bounded refactoring, not the specification of your design.
A full kernel build is not required to reason about this file; a source-based comparison
with honest build notes is acceptable when a build is infeasible.
