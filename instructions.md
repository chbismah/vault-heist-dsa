# Work Log - Vault Heist: The Escape Network (Deliverable 2)

This file records what was done, as asked in our coding conditions (section 8).

## What was built

* A complete SFML 2.6.2 game with an intro cinematic, main menu, campaign map, briefing, 10 missions, results,
  how-to-play pages, settings and a finale.
* The logic layer (`src/logic`, `src/controller`) has no SFML. It holds hand-written data structures (IntList,
  IntQueue, IntStack, MinHeap, UnionFind), the Graph model, all required algorithms (BFS, DFS, components,
  undirected cycle detection, Dijkstra, Bellman-Ford with negative-cycle detection, Kruskal, Prim, Kahn, bipartite
  check, bridges and articulation points, Edmonds-Karp with min cut), an independent Validator, level loading,
  scoring and saving.
* 10 predefined level files in `data/levels` with fixed graphs, story, dialogue and reference answers.
* Tests: `tools\build_tests.bat` → 153 / 153 pass. Reports: `docs/TEST_REPORT.md`, `docs/EXECUTION_EVIDENCE.md`.

## Rules followed

no STL containers or algorithms - no enums - no globals - no virtual functions, templates, lambdas, smart pointers or
`auto` - every class in its own .h/.cpp with include guards - `main.cpp` only creates `App` - no comments in .cpp/.h
(explanations are in `CODE_EXPLANATION.md`) - only allowed headers (`<iostream> <string> <fstream> <sstream> <cstdio>
<cmath> <cstdlib>` plus SFML in the graphics layer) - every `new` has a matching `delete`.

Leaf height = 1: the trees from Deliverable 1 are not part of this deliverable, so no height code exists here.

## Asset and audio work

* `tools/build_assets.py`: resizes the provided backgrounds, cuts the sprite sheets and UI kit into frames and icons.
  The Warden (enemy) frames are small in the source sheet, so they are upscaled 2x with Lanczos, sharpened and given
  more contrast so they stay crisp in the game (fix for "the enemy looks blurry").
* `tools/make_audio.py`: converts `gameAudio.mp3` to OGG (theme music) and synthesizes mission music and sound effects.

## Changes after user feedback (29 Nov 2026)

1. **Intro made clearer and more visual:** chapter titles ("Chapter I - The Theft" ...), captions on dark gold-edged
   plates, cinematic letter-box bars and a progress line, a flying owl with a sparkle trail, red alarm sweep and an
   "ALARM" stamp, a full-size sharp Warden reveal with glowing eyes, light rays behind the logo and a tagline.
   Backgrounds are brighter (less vignette). Modifier keys (Alt/Shift/Ctrl) no longer skip the intro by accident.
2. **Enemy no longer blurry:** sharper source frames (see above). The Warden is drawn at full opacity with a thin green
   rim light instead of a faded, oversized sprite. Briefing, failure result, how-to-play and intro use the
   high-resolution Warden portrait.

## How to run

Open `DS_D2.slnx` → x64 → Debug or Release → F5. See `README.md` for all details.
