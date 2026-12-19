# CSC 582 final project — culled upstream source distribution

This folder is the working distribution of the open-source code slices for the CSC 582
Fall 2026 final project (Assignment #3, historical refactoring). The project is an amalgam
of real refactorings from seven open-source projects — Digital, QuantLib, Blender, OpenCV, Git,
FreeCAD, and the Linux kernel — and each track folder holds the exact upstream file at its pinned
"before" revision, the upstream "after" revision for the comparison phase, the exact
upstream change, and the upstream license.

```
asg3-dist/
├── SOURCE-MAP.json            machine-readable provenance: repos, commits, paths, SHA-256 of every file
├── digital/                   Add.java + Sub.java @ a4789afc → 31cd0d1b (Java logic simulator; add-sub dependency; ties to Asg 1)
├── quantlib/                  mcdoublebarrierengine.cpp/.hpp @ 32bb59db → aa7fd631 (C++ finance; dead dependencies removed; ties to Asg 2)
├── blender/                   anim_filter.c @ 47ce7bbe → anim_filter.cc @ b550d0be (C-to-C++ migration)
├── opencv/                    color_yuv.simd.hpp @ db37d38e → ae93a81e (coefficient extraction + SIMD)
├── git/                       apply.c @ e73686f6 → 3fc4eab4 (struct image → struct strbuf)
├── freecad/                   Base64.h @ 5b30bdc2 → 9b11c367 (filter classes extracted to Base64Filter.h)
└── linux/                     fs/nfsd/nfsproc.c @ 7a839d9e → a4836d61 (nfsd_proc_create decomposed)
```

Each track folder preserves the upstream path of its selected file, carries the upstream
license file, and includes a `PROVENANCE.md` with the pinned 40-character commit hashes,
the upstream change, and a one-line re-verification command.

The student-facing assignment description and the assessment rules live with the project
materials (`../asg3-refactoring/`). Nothing in this distribution replaces them; it removes
the need to clone seven large repositories by handing you the pinned slices
directly, with full provenance so anything here can be re-checked against the public
upstreams.

## Integrity and re-verification

Every file was fetched at its pinned commit from the public repository; `SOURCE-MAP.json`
records its SHA-256. Upstream paths are preserved inside each track folder, so `blender/source/
blender/editors/animation/anim_filter.c` in this distribution maps 1:1 onto the same path in
the Blender repository at commit `47ce7bbe…`. Each `PROVENANCE.md` shows the one-line
re-verification command.

## Licenses

The upstream projects are GPL-3.0 (Digital), QuantLib's modified BSD license (QuantLib),
GPL-2.0-or-later (Blender, per-file SPDX headers), Apache-2.0
(OpenCV), GPL-2.0 (Git and the Linux kernel), and LGPL (FreeCAD). Their license files are
included unmodified at each track's root, and every source file keeps its original
copyright and license headers. Work derived from these files must retain those notices.
