# OpenCV track — provenance

Culled from the public OpenCV repository at pinned revisions. Nothing here is modified
from upstream except its location in this distribution.

| | |
|---|---|
| Repository | https://github.com/opencv/opencv.git |
| Baseline ("before") | `db37d38eb4c1faa9dd98d5fcc89bae19c4843ef6` |
| Upstream result ("after") | `ae93a81ec0808011788171fe1de6a3a19c459907` (merge of PR #29389, "cvtColor_refactor") |
| Selected file | `modules/imgproc/src/color_yuv.simd.hpp` (same path before and after) |
| License | Apache License 2.0 (`LICENSE`, as at the baseline commit) |

## Files in this folder

- `modules/imgproc/src/color_yuv.simd.hpp` — the baseline file, byte-for-byte as at the
  baseline commit, at its upstream path.
- `upstream-after/color_yuv.simd.hpp` — the same file at the upstream result commit.
- `upstream-change.patch` — the exact upstream diff between the two revisions of this file.
- `LICENSE` — Apache License 2.0, as at the baseline commit.

## Verify

`SOURCE-MAP.json` in the distribution root records the SHA-256 of every file here. To
re-verify against upstream:

```
curl -s https://raw.githubusercontent.com/opencv/opencv/db37d38eb4c1faa9dd98d5fcc89bae19c4843ef6/modules/imgproc/src/color_yuv.simd.hpp | sha256sum
```

The upstream change mixes the YCrCb/YUV coefficient-selection extraction with SIMD and IPP
optimizations and HAL plumbing. For the comparison phase, compare only the
coefficient-selection extraction; the optimizations are outside the selected behavior.
