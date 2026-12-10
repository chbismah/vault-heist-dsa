# Code Explanation - Vault Heist: The Escape Network

This file explains the code in easy English. (The `.cpp` and `.h` files have no comments, as we asked on 19 Nov;
the explanations live here instead.)

The project has **two layers**:

* **Logic layer** (`src/logic`, `src/controller`): data structures, graph algorithms, rules, levels and save files.
  It never includes SFML, so it also compiles as the console test program.
* **Graphics layer** (`src/graphics`, `src/screens`, `App`): draws what the logic returns and sends clicks back.
  It never runs a graph algorithm itself.

`GameController` is the only bridge between them.

---

## 1. Hand-written data structures (`src/logic`)

| Class | Idea | Main functions |
|-------|------|----------------|
| `IntList` | growing array made with `new[]`; when full, a bigger array is allocated and the items are copied (`grow`) | `add`, `get`, `set`, `removeAt`, `contains`, `copyFrom` |
| `IntQueue` | circular array with `front`, `rear`, `count`. `rear = (rear + 1) % capacity` wraps around | `enqueue`, `dequeue`, `peek`, `itemAt` (for drawing front to rear), `removeValue` |
| `IntStack` | array + `top` index (`-1` = empty) | `push`, `pop`, `peek`, `itemAt` |
| `MinHeap` | binary min-heap in three parallel arrays (`keys`, `values`, `tags`). Parent of `i` is `(i-1)/2`, children `2i+1`, `2i+2`. Ties are broken by value then tag, so the order is always the same | `push` + `siftUp`, `popMin` + `siftDown`, `keyAt` for the state panel |
| `UnionFind` | `parent[]` and `rank[]`. `find` uses recursion with path compression; `unite` joins the smaller-rank root under the larger | `find`, `unite`, `sameSet`, `getSetCount` |

All of them free their memory in the destructor and forbid copying (`= delete`), so memory is never freed twice.

## 2. Graph model

`Graph` follows the PDF model: `Vertex {id, label, x, y}`, `Edge {id, from, to, weight, capacity, directed}`.

* Vertices and edges live in fixed arrays (`MAX_V = 16`, `MAX_E = 40`) and keep stable integer ids.
* The adjacency list is an array of linked lists of `AdjNode {edgeId, neighbor, next}`. `insertSorted` keeps every
  list in increasing neighbour id, so every algorithm visits neighbours in the same, explainable order
  ("alphabetical id order").
* Undirected street: added to both lists. Directed street: added to `outHead[from]` and to `inHead[to]` (the incoming
  list is needed by Kahn's cycle search and by Edmonds-Karp's reverse residual edges).
* `matrixValue(r, c)` answers the adjacency-matrix question; the edge array is the edge list.
* `copyFrom` rebuilds a graph; `clear` deletes every `AdjNode` (no leaks).

## 3. Recording algorithm states

The PDF asks each algorithm to "return its result and relevant execution states".

* `AlgoStep` is one snapshot: the state of every vertex and edge (`UNSEEN, FRONTIER, CURRENT, VISITED, ACCEPTED,
  REJECTED, GROUP_A, GROUP_B` as `static const int`, not an enum), up to 3 table columns (for example `dist` and
  `parent`), the data structure contents (`items`: queue / stack / heap / sorted edges), the output so far, a counter
  line and a message.
* A step can also be a **decision** (`PICK_VERTEX`, `PICK_EDGE`, `CHOICE`, `MULTI_VERTEX`, `MULTI_EDGE`). The
  algorithm itself fills in `acceptVertex[]` / `acceptEdge[]` / `correctOption`, which are the answers that are
  correct **at that moment of the real run**. Nothing is hard-coded.
* `StepList` is a growing array of `AlgoStep*`. Passing `NULL` instead of a list turns recording off (used by the
  Validator and for benchmarks).
* `AlgoResult` holds the final answer (order, parent, dist, colours, disc/low, chosen edges, flows, cycle...).

Every algorithm keeps one working `AlgoStep step`, changes it, and calls `record(...)` to copy it into the list.

## 4. The algorithms (the GraphAlgorithms module)

### TraversalAlgorithms
* `buildRepresentations`: copies every edge into the three representations step by step (mission 1.1).
* `bfs`: queue-based. Decision: "which district is explored next?" is asked only when two or more districts wait in
  the queue; the correct one is the queue's front.
* `dfs`: iterative with an explicit stack. Neighbours are pushed in **reverse** order so the smallest id ends on
  top. Already-visited copies are popped and skipped ("lazy" DFS). Decision: the top of the stack.
* `connectedComponents`: flood-fills (BFS) from every unlabelled vertex; each new start is a new component.
* `detectCycle`: recursive DFS that remembers the parent **edge**. A street to an already visited vertex that is not
  the parent edge is a back edge, so it closes a cycle; the cycle is rebuilt by walking parent links.

### PathAlgorithms
* `dijkstra`: rejects graphs with a negative weight. Uses `MinHeap` with **lazy deletion**: a heap entry whose key
  is larger than the current `dist` is outdated and is popped and ignored (shown as a `STALE` step). Decision: "which
  district do we settle next?". Every unsettled district with the minimum distance is accepted. If the player
  picks a different tied district, `MissionSession` passes the choices as `preferred` and the algorithm continues
  from that valid choice. Complexity O((V+E) log V).
* `bellmanFord`: up to V-1 passes over the edges in id order, stopping early when nothing changes. Decisions in pass 1:
  "relax or skip?". Then a check pass: if an edge still relaxes, a negative cycle is reachable. The cycle is found by
  relaxing once more, walking `parent` V times (to be sure we are inside the cycle), then following parents until we
  come back. An unreachable negative cycle stays at `inf` and is never reported (tested). O(VE).
* `buildPath`: follows parent links from target back to source.

### SpanningTreeAlgorithms
* `sortEdgesByWeight`: hand-written insertion sort (weight, then id).
* `kruskal`: for each sorted edge, `find(u) != find(v)` → accept and `unite`; else reject (cycle). Stops at V-1 edges;
  a disconnected graph gives a minimum spanning forest. O(E log E).
* `prim`: grows from the start vertex. Candidate edges are pushed into `MinHeap` (key = weight); an entry whose two
  ends are already in the tree is stale. Decision: the cheapest crossing edge (ties allowed). O(E log V).

### OrderAlgorithms
* `kahn`: in-degree table + ready queue. Any ready task is a valid choice (`acceptVertex` = whole queue); the player's
  choice is followed through `preferred`. If the queue empties before V outputs, the remaining vertices contain a
  directed cycle; `findRemainingCycle` walks incoming edges inside the remaining set until a vertex repeats. O(V+E).
* `bipartite`: BFS two-colouring. Every new neighbour gets the opposite colour (decision "which team?"). An edge with
  equal colours is a conflict; `buildOddCycle` climbs both BFS-tree paths to their common ancestor, which gives an odd
  cycle as proof. O(V+E).

### CutAlgorithms
* Recursive DFS with `disc` (discovery time) and `low` (smallest disc reachable with tree edges down and one back edge
  up). At a back edge `low[u] = min(low[u], disc[v])` (decision in mission 5.1). After a child returns,
  `low[u] = min(low[u], low[v])`. Tree edge (u, v) is a **bridge** if `low[v] > disc[u]`. Non-root u is an
  **articulation point** if a child has `low[v] >= disc[u]`; the root is one if it has 2+ DFS children. O(V+E).

### FlowAlgorithms
* `edmondsKarp`: BFS on the residual graph. A forward edge can carry `capacity - flow` more; a reverse residual edge
  (followed through the incoming list) can cancel `flow`. The path's bottleneck is pushed (decision: click the
  bottleneck). When BFS can no longer reach the sink, the vertices it still reaches are the source side of a minimum
  cut, and the full edges leaving them form the cut. O(V E^2).

## 5. Validator (independent checks)

`Validator` re-checks results with **different, simple methods** (PDF 7.1):
reachability by its own array-stack DFS, component recount, path weights re-added, optimality certificate ("no edge
can still relax"), MST checks with its own Union-Find (V-1 edges, acyclic, connected, Kruskal = Prim), "every arrow
points forward" for topological order, "no edge joins equal colours" plus an odd-cycle proof, **remove-and-recount**
for bridges and articulation points, and capacity / conservation / max-flow = min-cut for flows. It also compares
with the reference outcomes stored in the level files. Results go into `ValidationReport` (name, pass, detail).

## 6. Levels, score and save

* `LevelManager` reads `data/levels/level_A_B.json`. The file is loaded into one string and read by our own small
  `JsonReader` (no library). Pass 1 reads the single values (`type`, `directed`, `source`, `expect_*` ...), pass 2 reads
  the arrays `vertices`, `edges`, `extra` (edges that only exist in the second graph: trap road, new rule, new grudge),
  `lines` (dialogue) and `pair`. Each value is turned into the old `KEY value` text and given to `applyLine`, so the
  level rules did not change. It also loads story, objective and the reference answers.
* `ScoreManager` follows PDF 2.2 / 2.3. Route mission: heat capacity = `ceil(1.5 x optimal) + 2`, every street adds
  its cost, a wrong decision adds 2. Other missions: capacity 100, each mistake adds `ceil(100 / budget)`.
  Stars: 3 = valid, optimal, no mistakes; 2 = one mistake (route: also cost <= 1.25 x optimal); 1 = valid before the
  budget ran out, or Run answered for you; 0 = invalid or budget exhausted.
* `SaveManager` writes `savegame.txt` (`LEVEL index stars bestHeat cleared attempts`) and `settings.txt`. A mission is
  unlocked when the previous one is cleared. Bad or missing files never crash the game.

## 7. MissionSession (turning algorithms into missions)

A mission is a list of `MissionPhase`s (for example 1.2 = BFS, DFS, components, cycle). Each phase has a `StepList`
from the real algorithm, plus a few extra decision steps built from the algorithm's results (quiz questions,
"how many components?", "select every articulation point").

* `advance()` (Step) moves to the next state but refuses to skip an unanswered decision.
* `answerVertex / answerEdge / answerOption / confirmSelection` compare the answer with the step's accept masks.
  A correct answer moves on. A wrong one adds a mistake and heat; when the budget is exhausted the mission fails
  ("caught").
* **Ties:** if a correct answer differs from the algorithm's own choice (Dijkstra, Prim, Kahn), all choices so far are
  stored in `preferred` and the phase is **rebuilt by running the algorithm again**. The earlier states stay identical,
  and the rest of the run follows the player's choice.
* `autoStep()` (Run) answers for the player (marked "assisted", max 1 star) or walks the route using a fresh Dijkstra
  from Rook's current district.
* `finishMission()` runs the Validator, computes stars and pushes events (`CORRECT`, `WRONG`, `PHASE`, `MOVE`,
  `CAUGHT`...) that the graphics layer turns into sounds and animations.

## 8. Graphics layer

* `AssetManager`: finds the asset folder (tries `./`, `../`, ...), caches textures and sounds in fixed arrays, creates
  two generated textures (soft glow, sparkle) and falls back gracefully when a file is missing.
* `AudioManager`: two `sf::Music` objects for cross-fading, 16 `sf::Sound` voices, volumes and mute.
* `UiPainter`: drawing helpers in the UI kit's style (dark navy panels with gold borders, glows, stars, check and
  cross marks, dashed lines, arrows, text wrapping).
* `Button`, `Slider`: simple widgets. `STYLE_HOTSPOT` buttons sit invisibly on top of the buttons painted into the
  provided art (menu, campaign map, pause panel) and add a glow on hover.
* `ParticleSystem`: one fixed array of 900 particles drawn in three batched vertex arrays (fast).
* `SpriteAnimation`: plays a horizontal strip of frames cut from the provided sprite sheets.
* `GraphRenderer`: maps level coordinates (0..1000 x 0..600) into the canvas, draws streets (dashes, glows, arrows,
  weight / flow labels, ✓ / ✗ badges) and districts (state ring + second cue). It also does hit-testing.
* `StatePanel`: draws the step's queue / stack / heap, the table and the output; for mission 1.1 it draws the
  adjacency list, the matrix and the edge list.
* Screens: `IntroScreen` (cinematic), `MenuScreen`, `MapScreen` (act panel, real stars, locks), `BriefingScreen`
  (owl letter + dialogue), `LevelScreen` (canvas, panel, toolbar, heat bar, Rook and the Warden, pause menu,
  endings), `ResultScreen`, `HowToScreen`, `SettingsOverlay`, `FinaleScreen`.
* `App`: creates the window, keeps the 1600x900 scene letter-boxed on any window size, switches screens with a fade,
  and dispatches with plain `if / else` on a screen name (no virtual functions).

## 9. Viva quick answers

* **Why a min-heap with lazy deletion?** We cannot "decrease a key" in our simple heap, so we push a new entry and
  ignore the old one when it is popped. Each edge adds at most one entry, giving O((V+E) log V).
* **Why does Bellman-Ford need V-1 passes?** A shortest path has at most V-1 edges, and pass k fixes every path with
  k edges.
* **Why are reverse residual edges essential?** They let a later path cancel flow that an earlier path sent the wrong
  way (mission 5.2 path 4 uses one).
* **How is the game sure the algorithm really runs?** Every state shown comes from `StepList` produced while the
  algorithm runs, decisions are checked against those states, and `docs/EXECUTION_EVIDENCE.md` records whole runs.
