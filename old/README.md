# CSC 582 Assignment #3 — Final Project Starter Package

This package contains everything you need to start the Open-Source Refactoring final
project. The full assignment description, the UML-first design requirements, every
required deliverable, and the grading breakdown live on the Canvas page
"Assignment #3: Open-Source Refactoring (Final Project)" — read that page first.

Contents:

- `asg3-dist/` — the seven tracks: Digital (Java logic simulator), QuantLib (C++ finance),
  Blender, OpenCV, Git, FreeCAD, and the Linux kernel. Each
  track folder holds the pinned "before" file at its exact upstream revision, the
  upstream "after" revision, the exact upstream change, and the upstream license.
  `SOURCE-MAP.json` records every repository, commit, and SHA-256.
- `templates/manifest.json` — the manifest template you fill in (track, commits,
  selected symbols, tool versions, reproduction command, contract, license).
- `tools/validate_bundle.py` — the packaging validator. Run it against your own
  repository before your defense attempt: `python3 tools/validate_bundle.py /path/to/your/repo`.
- `sources/history.json` — the pinned provenance list (repositories, 40-character
  commits, file paths).

Getting started:

1. Choose exactly ONE track from `asg3-dist/` and read its `PROVENANCE.md`. Work on any
   other project, file, or code, or a mix of tracks, will not receive credit.
2. Create a private GitHub repository for your project and share it with the instructor.
3. Copy `templates/manifest.json`, `tools/`, and `sources/` into it (the validator
   needs `sources/history.json` beside `tools/`).
4. Write your characterization tests against the "before" code FIRST; record
   `evidence/baseline.txt` before you edit any production code.
5. Design your refactoring in UML before implementing; commit the diagrams before
   your implementation commits.
6. Refactor in small reversible commits; record `evidence/refactored.txt` and, where
   feasible, `evidence/upstream.txt`.
7. Run the validator, then submit on Canvas (upload your repository zip and paste
   your GitHub URL) by **Tuesday, December 15, 2026, 11:59 PM Pacific**, as stated
   in the assignment PDF.

The defense quiz is graded against the repository state you submit. Later pushes
cannot retroactively support an earlier attempt.
