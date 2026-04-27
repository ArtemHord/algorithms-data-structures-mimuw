# algorithms-data-structures-mimuw

Lab solutions from the **Algorithms and Data Structures** course at the University of Warsaw (MIMUW).
All solutions are written in C++17 and are designed for competitive-programming style judging
(fast I/O, single binary per task, input from `stdin`, output to `stdout`).

---

## Labs

| Directory | File | Topic | Key concept |
|---|---|---|---|
| `lab1/` | `baz.cpp` | Maximising odd subset sum | Greedy, prefix sums |
| `lab1/` | `mat.cpp` | Minimum span over wildcard string | String scanning, sliding window |
| `lab2/` | `sor.cpp` | Counting stack-sortable permutations | Dynamic programming (interval DP) |
| `lab3/` | `mec.cpp` | Matching teams with bitmask constraints | Bitmask enumeration |
| `lab4/` | `moz.cpp` | Counting "beautiful" mosaics — sequences over `{0..k}` whose neighbours differ by at most 1 | 1-D DP with `dp[t+1][j] = dp[t][j-1] + dp[t][j] + dp[t][j+1]`, queries sorted by length |
| `lab5/` | `kin.cpp` | Range sum queries with point updates | Segment tree |
| `lab6/` | `mal.cpp` | Range colour assignment with counting | Segment tree with lazy propagation |
| `lab8/` | `prj.cpp` | k-th reachable node in DAG | Topological sort, DAG DP |
| `lab8/` | `lin.cpp` | Counting overlapping intervals on a line | Sweep line + segment tree |
| `lab9/` | `kap.cpp` | Shortest path between grid-placed nodes | Dijkstra |
| `lab10/` | `par.cpp` | Queries on tree paths | Tree diameter, binary lifting |
| `lab11/` | `lex.cpp` | Lexicographic substring comparison | String comparison |

The two **special** tasks are `lab4/moz.cpp` and `lab8/lin.cpp`.
Each of them has its own README in the corresponding directory describing the solution
in more detail:

- [`lab4/README.md`](lab4/README.md) — explanation of `moz.cpp`
- [`lab8/README.md`](lab8/README.md) — explanation of `lin.cpp`

---

## Build

The project uses CMake. Targets for every lab solution are declared in the root
`CMakeLists.txt`, so a single configure + build produces all binaries.

```bash
cmake -S . -B build/ -DCMAKE_BUILD_TYPE=Release
cmake --build build/

# Run any target, e.g.:
./build/kin < input.txt
```

---

## Structure

```
lab1/   lab2/   lab3/   ...   lab11/   # Lab solutions (one .cpp per task)
CMakeLists.txt                          # Root build file with one target per task
README.md
```

Task descriptions (PDFs) are kept in each subdirectory.
Directories that still need a PDF contain a `task.pdf.placeholder` marker.
