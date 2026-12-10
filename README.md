# Vault Heist: The Escape Network

A graph-algorithms game for **Design and Analysis of Algorithms - Deliverable 2**.
Rook has stolen the Star Sigil from the castle Vault. The grounds are a graph: districts are vertices, streets are edges.
Across **5 acts and 10 missions** the player makes the decisions a real algorithm would make while the game shows the
algorithm's live state (queue, stack, heap, distance table, Union-Find, low-links, flows).

Written in **C++20 + SFML 2.6.2**, following the project's coding restrictions: no STL containers or algorithms,
no enums, no virtual functions, templates, lambdas or globals. Every data structure is hand-written.

![Mission screen](docs/screenshots/07_dijkstra_decision.png)

---

## 1. Setup

| Need | Version |
|------|---------|
| Visual Studio | 2026 (v145 toolset) with "Desktop development with C++" |
| SFML | 2.6.2 - **already included** in `DS_D2/include` and `DS_D2/lib` (linked statically) |
| Runtime | `DS_D2/runtime/openal32.dll` (copied next to the game automatically) |

Nothing else needs to be installed.

## 2. Build and run

1. Open `DS_D2.slnx` in Visual Studio.
2. Choose **x64** and **Debug** (shows a console log) or **Release** (no console window).
3. Press **F5**.

The post-build step copies `assets/`, `data/` and `openal32.dll` next to `DS_D2.exe`, so the game in
`x64/Debug` or `x64/Release` also runs by double-clicking the exe.
When started from Visual Studio, the working folder is `DS_D2/DS_D2`.

Command line build (from `DS_D2/DS_D2`):

```
msbuild DS_D2.vcxproj -p:Configuration=Release -p:Platform=x64
```

## 3. Run the tests

The logic layer compiles on its own as a console program (no SFML):

```
cd DS_D2\DS_D2
tools\build_tests.bat
```

This builds `build/tests/DS_D2_Tests.exe`, runs **153 tests**, and writes:

* `docs/TEST_REPORT.md`: every test with its input, expected output, actual output and PASS or FAIL
* `docs/EXECUTION_EVIDENCE.md`: a full execution record (initial graph, every intermediate state, final output and
  Validator checks) for every algorithm on the campaign graphs

## 4. Controls

| Key / mouse | Action |
|-------------|--------|
| **Step** / `Space` / `Right` | Next algorithm state (stops at your decisions) |
| **Run** / `Enter` | Run to completion at the toolbar speed (auto-answers count as assisted: max 1 star) |
| **Restart** / `R` | Restore the mission's initial state |
| **Hint** / `H` | Show the rule for the current decision (free) |
| Click a district / street | Answer, select, or walk Rook along a street |
| `1`-`4` | Choose an answer button |
| `C` / `X` | Confirm / clear a multi-selection |
| `Esc` | Pause menu (Resume, Settings, Main Menu, Quit) |
| `M` or the speaker icon | Mute / unmute |
| `F11` | Fullscreen |

Settings (music volume, sound-effects volume, mute, fullscreen, replay intro, reset progress) are in the main menu,
on the campaign map (gear) and in the pause menu.

## 5. Game flow

Intro cinematic → Main menu → Campaign map (5 acts) → Act panel (2 missions) → Briefing letter → Mission →
Result (stars, Validator report, reference answer, explanation) → next mission ... → Finale.

Progress (stars, best heat, attempts, unlocks) is saved to `savegame.txt`; settings are saved to `settings.txt`.
Delete these two files to start a fresh campaign, or use **Settings → Reset progress**.

| Mission | Algorithm | Player decisions |
|---------|-----------|------------------|
| 1.1 Map the City | adjacency list / matrix / edge list | degree, neighbours, matrix cell, cheapest street, theory |
| 1.2 Scout the Districts | BFS, DFS, components, cycle | next BFS / DFS district, component count, cycle street |
| 2.1 Fastest Escape | Dijkstra (binary heap) | next district to settle, then walk the route (heat = cost) |
| 2.2 Toll Trap | Bellman-Ford | relax / skip each road in pass 1, unreachable cycle, still-relaxing road |
| 3.1 Build the Tunnel | Kruskal + Union-Find | accept / reject each street in sorted order |
| 3.2 Power the District | Prim (binary heap) | cheapest crossing street |
| 4.1 Schedule the Heist | Kahn topological sort | any ready task, then report the cycle |
| 4.2 Crew Assignment | bipartite BFS 2-colouring | team for each member, then the conflict street |
| 5.1 Find the Weak Point | bridges + articulation points | new low-link at back edges, select cut vertices, select bridges |
| 5.2 Escape Capacity | Edmonds-Karp | bottleneck of each augmenting path, select the minimum cut |

## 6. Project structure

```
DS_D2/                      solution folder (DS_D2.slnx)
└── DS_D2/                  project folder (DS_D2.vcxproj)
    ├── src/
    │   ├── main.cpp        only creates App and runs it
    │   ├── App.*           window, screens, transitions (graphics side)
    │   ├── logic/          LOGIC LAYER - no SFML
    │   │   ├── IntList, IntQueue, IntStack, MinHeap, UnionFind   hand-written data structures
    │   │   ├── Graph, AlgoStep, StepList, AlgoResult              graph model + recorded states
    │   │   ├── TraversalAlgorithms, PathAlgorithms, SpanningTreeAlgorithms,
    │   │   │   OrderAlgorithms, CutAlgorithms, FlowAlgorithms     the GraphAlgorithms module
    │   │   ├── Validator, ValidationReport                        independent correctness checks
    │   │   ├── LevelData, LevelManager                            loads the 10 predefined graphs
    │   │   ├── ScoreManager, SaveManager                          heat, stars, save files
    │   │   └── MissionPhase, MissionSession                       turns algorithm states into missions
    │   ├── controller/GameController.*                            the only bridge logic <-> graphics
    │   ├── graphics/       AssetManager, AudioManager, UiPainter, Button, Slider,
    │   │                   ParticleSystem, SpriteAnimation, GraphRenderer, StatePanel
    │   └── screens/        Intro, Menu, Map, Briefing, Level, Result, HowTo, Settings, Finale
    ├── data/levels/        level_1_1.json ... level_5_2.json (graphs, story, reference answers)
    ├── assets/             game-ready art, sprites, fonts, music, sound effects
    ├── tests/              console tests + execution evidence writer
    ├── tools/              build_assets.py, make_audio.py, update_vs_project.py, build_tests.bat
    ├── docs/               REPORT.md, TEST_REPORT.md, EXECUTION_EVIDENCE.md, screenshots/
    ├── runtime/            openal32.dll
    ├── README.md, CODE_EXPLANATION.md, instructions.md
    └── include/, lib/      SFML 2.6.2
```

## 7. Assets and audio

All art comes from the provided `Assets/` folder. `tools/build_assets.py` only resizes the backgrounds and cuts the
sprite sheets and UI kit into frames and icons; the original pictures are not changed. `gameAudio.mp3` is converted to
OGG (SFML 2.6 cannot read MP3) and is the theme music. The mission music loops and the sound effects (vault, alarm,
hacking blips, spells, footsteps, star chimes...) are synthesized by `tools/make_audio.py`, so there are no licence
issues. To rebuild them: `python tools/build_assets.py` and `python tools/make_audio.py` (needs Pillow, numpy, scipy,
soundfile).

## 8. Robustness

* A missing texture is replaced by a fallback and logged; a missing font falls back to a system font; missing sounds
  or music are skipped silently; missing level files show a red banner and those missions cannot be started.
* The window can be resized to any size: the 1600x900 scene is letter-boxed and mouse input is mapped correctly.
* The game runs at about 60 frames per second on every screen (measured: 56-60 FPS during Run with particles).
