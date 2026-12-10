# Vault Heist: The Escape Network - Test Report

Generated automatically by `DS_D2_Tests.exe` (tests/TestMain.cpp). Every row is a real run of the logic layer.

**Result: 153 / 153 tests passed.**


## Hand-written containers

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 1 | Queue FIFO with circular wrap | enqueue 1,2,3 (cap 3), dequeue, enqueue 5 | full, first 1, then 235 | full, first 1, then 235 | PASS |
| 2 | Queue dequeue on empty | empty queue | -1 | -1 | PASS |
| 3 | Stack LIFO | push 7,8,9 | 987 | 987 | PASS |
| 4 | Min-heap pops in order (with growth) | 5 3 9 1 7 3 8 2 | 12335789 | 12335789 | PASS |
| 5 | Union-Find unite / find | unite(0,1), unite(3,4) | 3 sets, repeat unite false | 3 sets, repeat unite false | PASS |
| 6 | Growing list | add 20 squares, remove first | size 19, item[2] = 9 | size 19, item[2] = 9 | PASS |

## BFS / DFS

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 7 | BFS order on connected graph | A-B, A-C, B-D, C-D, D-E from A | ABCDE | ABCDE | PASS |
| 8 | BFS level of E (fewest streets) | same graph | 3 | 3 | PASS |
| 9 | BFS passes validator (once, real parents, reachable set) | same graph | true | true | PASS |
| 10 | DFS order on connected graph | same graph from A | ABDCE | ABDCE | PASS |
| 11 | DFS passes validator | same graph | true | true | PASS |
| 12 | BFS on disconnected graph reaches only its part | A-B, C-D from A | AB | AB | PASS |
| 13 | Disconnected BFS validated | A-B, C-D | true | true | PASS |
| 14 | DFS on disconnected graph from C | A-B, C-D from C | CD | CD | PASS |
| 15 | BFS single vertex | one vertex, no edges | 1 | 1 | PASS |
| 16 | DFS single vertex | one vertex, no edges | 1 | 1 | PASS |
| 17 | BFS rejects invalid source | source 5 in 1-vertex graph | false | false | PASS |

## Components / cycle detection

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 18 | Multiple components | A-B, C-D, D-E, F alone | 3 | 3 | PASS |
| 19 | Components validated by recount | same graph | true | true | PASS |
| 20 | Tree has no cycle | tree A-B, A-C, B-D, B-E | false | false | PASS |
| 21 | Tree forest property validated | same tree | true | true | PASS |
| 22 | Graph with a cycle | A-B, B-C, C-D, D-B, D-E | true | true | PASS |
| 23 | Detected cycle length | cycle B-C-D | 3 | 3 | PASS |
| 24 | Cycle validated (real streets, back edge on cycle) | same graph | true | true | PASS |

## Dijkstra

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 25 | Multiple candidate paths: best A->D | A-B 4, A-C 1, C-B 2, B-D 1, C-D 5 | 4 | 4 | PASS |
| 26 | Zero-weight edge D-E | D-E weight 0 | 4 | 4 | PASS |
| 27 | Unreachable vertex keeps infinity | F has no streets | true | true | PASS |
| 28 | Reconstructed shortest path A->E | same graph | ACBDE | ACBDE | PASS |
| 29 | Dijkstra validated (certificate, path weight, reference) | same graph | true | true | PASS |
| 30 | Dijkstra rejects negative weights | A->B 2, B->C -3 | false | false | PASS |
| 31 | Dijkstra with player preference list gives same distances | preferred = [A] | 4 | 4 | PASS |

## Bellman-Ford

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 32 | Negative edge, no negative cycle: dist B | A->B 4, A->C 5, C->B -3, B->D 2 | 2 | 2 | PASS |
| 33 | Negative edge, no negative cycle: dist D | same graph | 4 | 4 | PASS |
| 34 | No negative cycle reported | same graph | false | false | PASS |
| 35 | Bellman-Ford validated (certificate, route weights) | same graph | true | true | PASS |
| 36 | Source-reachable negative cycle detected | A->B 1, B->C -2, C->D 1, D->B -1 | true | true | PASS |
| 37 | Negative cycle weight | B->C->D->B | -2 | -2 | PASS |
| 38 | Negative cycle validated (real, negative, reachable) | same graph | true | true | PASS |
| 39 | Unreachable negative cycle is NOT reported | A->B 3; C->D -5, D->C 1 (not reachable) | false | false | PASS |
| 40 | Unreachable vertex keeps infinity | same graph | true | true | PASS |

## Minimum spanning tree

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 41 | Kruskal weight with equal weights | square of 1s, diagonals 2, tail 3 | 6 | 6 | PASS |
| 42 | Prim weight with equal weights | same graph | 6 | 6 | PASS |
| 43 | Kruskal: V-1 edges, connected, acyclic, agrees with Prim | same graph | true | true | PASS |
| 44 | Prim: V-1 edges, connected, acyclic, agrees with Kruskal | same graph | true | true | PASS |
| 45 | Hand-written insertion sort, ties by id | weights 5,3,3,1 | 3120 | 3120 | PASS |
| 46 | Disconnected graph: Kruskal reports forest | A-B, C-D | false | false | PASS |
| 47 | Spanning forest weight | A-B 2, C-D 4 | 6 | 6 | PASS |
| 48 | Disconnected graph: Prim reports forest | A-B, C-D | false | false | PASS |
| 49 | Prim forest weight | A-B 2, C-D 4 | 6 | 6 | PASS |

## Topological sort (Kahn)

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 50 | DAG default order | A->C, B->C, C->D | ABCD | ABCD | PASS |
| 51 | Order validated (every arrow forward) | same DAG | true | true | PASS |
| 52 | DAG with multiple valid orders (choose B first) | same DAG | BACD | BACD | PASS |
| 53 | Alternative order also validated | same DAG | true | true | PASS |
| 54 | Directed cycle detected | A->B, B->C, C->D, D->B | true | true | PASS |
| 55 | Only the acyclic prefix is output | same graph | 1 | 1 | PASS |
| 56 | Directed cycle validated | cycle B->C->D->B | true | true | PASS |

## Bipartite check

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 57 | Even cycle is bipartite | square A-B-C-D | true | true | PASS |
| 58 | Even cycle colouring validated | same graph | true | true | PASS |
| 59 | Tree is bipartite | A-B, A-C, C-D | true | true | PASS |
| 60 | Odd cycle is not bipartite | 5-cycle | false | false | PASS |
| 61 | Odd cycle proof length | 5-cycle | 5 | 5 | PASS |
| 62 | Odd cycle proof validated | 5-cycle | true | true | PASS |

## Bridges / articulation points

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 63 | Path graph: inner vertices are cut vertices | A-B-C-D | 2 | 2 | PASS |
| 64 | Path graph: every edge is a bridge | A-B-C-D | 3 | 3 | PASS |
| 65 | Path graph verified by removal + recount | A-B-C-D | true | true | PASS |
| 66 | Simple cycle: no cut vertex | square | 0 | 0 | PASS |
| 67 | Simple cycle: no bridge | square | 0 | 0 | PASS |
| 68 | Complete graph K4: no cut vertex | K4 | 0 | 0 | PASS |
| 69 | K4 verified by removal + recount | K4 | true | true | PASS |
| 70 | Bow-tie: shared vertex C is a cut vertex | two triangles sharing C | true | true | PASS |
| 71 | Bow-tie: no bridges | two triangles sharing C | 0 | 0 | PASS |

## Maximum flow (Edmonds-Karp)

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 72 | Classic network with multiple augmenting paths | CLRS 6-vertex network | 23 | 23 | PASS |
| 73 | More than one augmenting path used | same network | true | true | PASS |
| 74 | Capacity, conservation and max-flow = min-cut verified | same network | true | true | PASS |
| 75 | Network that needs a reverse residual edge | s-u-v-t, s-x-v, u-y-t | 2 | 2 | PASS |
| 76 | Reverse-edge network verified | same network | true | true | PASS |

## State recording

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 77 | Recording ON produces intermediate states | BFS on A-B-C | true | true | PASS |
| 78 | Recording OFF (NULL list) still gives the result | BFS on A-B-C | 3 | 3 | PASS |

## Level loading

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 79 | All ten predefined missions load | data/levels | 10 | 10 | PASS |
| 80 | Mission 1.1 type | level_1_1.txt | MAP_CITY | MAP_CITY | PASS |
| 81 | Mission 1.2 type | level_1_2.txt | SCOUT | SCOUT | PASS |
| 82 | Mission 2.1 type | level_2_1.txt | DIJKSTRA | DIJKSTRA | PASS |
| 83 | Mission 2.2 type | level_2_2.txt | BELLMAN_FORD | BELLMAN_FORD | PASS |
| 84 | Mission 3.1 type | level_3_1.txt | KRUSKAL | KRUSKAL | PASS |
| 85 | Mission 3.2 type | level_3_2.txt | PRIM | PRIM | PASS |
| 86 | Mission 4.1 type | level_4_1.txt | KAHN | KAHN | PASS |
| 87 | Mission 4.2 type | level_4_2.txt | BIPARTITE | BIPARTITE | PASS |
| 88 | Mission 5.1 type | level_5_1.txt | CUTS | CUTS | PASS |
| 89 | Mission 5.2 type | level_5_2.txt | FLOW | FLOW | PASS |
| 90 | Missing level folder is handled (no crash) | bad folder | 0 | 0 | PASS |

## Perfect play-through of all ten missions

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 91 | 1.1 Map the City: all correct choices | player answers every decision correctly | validation passed, 3 stars | 3/3 checks, 3 stars, 7/7 decisions | PASS |
| 92 | 1.2 Scout the Districts: all correct choices | player answers every decision correctly | validation passed, 3 stars | 14/14 checks, 3 stars, 11/11 decisions | PASS |
| 93 | 2.1 Fastest Escape: all correct choices | player answers every decision correctly | validation passed, 3 stars | 8/8 checks, 3 stars, 7/7 decisions | PASS |
| 94 | 2.2 Toll Trap: all correct choices | player answers every decision correctly | validation passed, 3 stars | 7/7 checks, 3 stars, 12/12 decisions | PASS |
| 95 | 3.1 Build the Tunnel: all correct choices | player answers every decision correctly | validation passed, 3 stars | 5/5 checks, 3 stars, 7/7 decisions | PASS |
| 96 | 3.2 Power the District: all correct choices | player answers every decision correctly | validation passed, 3 stars | 5/5 checks, 3 stars, 6/6 decisions | PASS |
| 97 | 4.1 Schedule the Heist: all correct choices | player answers every decision correctly | validation passed, 3 stars | 6/6 checks, 3 stars, 5/5 decisions | PASS |
| 98 | 4.2 Crew Assignment: all correct choices | player answers every decision correctly | validation passed, 3 stars | 5/5 checks, 3 stars, 8/8 decisions | PASS |
| 99 | 5.1 Find the Weak Point: all correct choices | player answers every decision correctly | validation passed, 3 stars | 3/3 checks, 3 stars, 4/4 decisions | PASS |
| 100 | 5.2 Escape Capacity: all correct choices | player answers every decision correctly | validation passed, 3 stars | 5/5 checks, 3 stars, 5/5 decisions | PASS |

## One wrong choice per mission

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 101 | 1.1 Map the City: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 102 | 1.2 Scout the Districts: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 103 | 2.1 Fastest Escape: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 104 | 2.2 Toll Trap: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 105 | 3.1 Build the Tunnel: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 106 | 3.2 Power the District: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 107 | 4.1 Schedule the Heist: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 108 | 4.2 Crew Assignment: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 109 | 5.1 Find the Weak Point: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |
| 110 | 5.2 Escape Capacity: one mistake | first decision answered wrong, then correct | 2 stars, 1 mistake | 2 stars, 1 mistake(s) | PASS |

## Heat / mistake budget exhausted

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 111 | 1.1 Map the City: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 112 | 1.2 Scout the Districts: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 113 | 2.1 Fastest Escape: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 8/26 | PASS |
| 114 | 2.2 Toll Trap: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 115 | 3.1 Build the Tunnel: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 116 | 3.2 Power the District: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 117 | 4.1 Schedule the Heist: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 118 | 4.2 Crew Assignment: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 119 | 5.1 Find the Weak Point: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |
| 120 | 5.2 Escape Capacity: keep answering wrong | every decision answered wrong | failed, 0 stars | failed, 0 stars, heat 100/100 | PASS |

## Run button (auto-complete)

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 121 | 1.1 Map the City: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 122 | 1.2 Scout the Districts: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 123 | 2.1 Fastest Escape: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 124 | 2.2 Toll Trap: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 125 | 3.1 Build the Tunnel: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 126 | 3.2 Power the District: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 127 | 4.1 Schedule the Heist: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 128 | 4.2 Crew Assignment: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 129 | 5.1 Find the Weak Point: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |
| 130 | 5.2 Escape Capacity: Run to completion | press Run from the start | valid result, capped at 1 star | valid, 1 star(s) | PASS |

## Restart

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 131 | Restart restores the initial level state | 1.2 finished with 2 mistakes, then Restart | phase 0, step 0, heat 0, not finished | phase 0, step 0, heat 0, not finished | PASS |
| 132 | Mission can be replayed for 3 stars after restart | 1.2 replay | 3 | 3 | PASS |

## Route mission (2.1) heat and stars

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 133 | Heat capacity = ceil(1.5 x 16) + 2 | reference cost 16 | 26 | 26 | PASS |
| 134 | Route within 1.25 x optimal | Vault-Hollow Oak-Witch Well-Ruined Arch-Centaur Camp-Airfield (19) | 2 stars | 2 stars, cost 19 | PASS |
| 135 | Valid but expensive route | Vault-Hollow Oak-Ruined Arch-Airfield (21) | 1 star | 1 stars, cost 21 | PASS |
| 136 | Wandering back and forth burns the heat budget | Vault <-> Hollow Oak repeatedly | caught, 0 stars | caught, heat 28 | PASS |

## Equally valid choices (ties)

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 137 | Choosing a different ready task is not a mistake | 4.1: pick Forge Key before Scout Tower | 0 | 0 | PASS |
| 138 | Alternative order still validates and earns 3 stars | 4.1 completed with the alternative order | valid, 3 stars | valid, 3 stars | PASS |

## Invalid interactions

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 139 | Clicks while no decision is pending cost nothing | 1.2 start: random clicks | 0 | 0 | PASS |
| 140 | Step cannot skip a pending decision | 1.2 first BFS decision | true | true | PASS |
| 141 | Clicking a district with no street is ignored | 2.1: Vault -> Airfield directly | 0 | 0 | PASS |
| 142 | Unloaded level cannot start | empty LevelData | false | false | PASS |
| 143 | Actions on an unstarted mission are safe | advance/autoStep | false | false | PASS |

## Save file and campaign progression

| # | Test | Input | Expected | Actual | Result |
|---|------|-------|----------|--------|--------|
| 144 | Mission 1 unlocked on a new campaign | no save file | true | true | PASS |
| 145 | Mission 2 locked on a new campaign | no save file | false | false | PASS |
| 146 | Clearing mission 1 unlocks mission 2 | 1.1 cleared with 2 stars | true | true | PASS |
| 147 | A worse replay keeps the best stars | replay 1.1 with 1 star | 2 | 2 | PASS |
| 148 | A failed attempt does not clear a mission | 1.2 failed | false | false | PASS |
| 149 | Progress survives a restart of the game | reload test_progress.txt | stars 2, attempts 2, 1.2 unlocked | stars 2, attempts 2, 1.2 unlocked | PASS |
| 150 | Settings saved and clamped | music 150, sound 35, muted | 100, 35, muted | 100, 35, muted | PASS |
| 151 | Reset progress locks mission 2 again | reset | false | false | PASS |
| 152 | Controller refuses a locked mission | start 5.2 on a new campaign | false | false | PASS |
| 153 | Controller records the result and unlocks the next mission | finish 1.1 perfectly | 3 stars, 1.2 unlocked | 3 stars, 1.2 unlocked | PASS |
