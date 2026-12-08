# Competitive Programming Library (`competitive-programming-library`)

A comprehensive, contest-ready **C++17** (with **C++20** compatibility) reference library for competitive programming, ICPC contests, Codeforces, and advanced problem-solving.

Every algorithm lives in its own standalone `.cpp` file with:
- Clear explanation, when to use, time/space complexity, and edge cases.
- Clean, minimal-overhead C++17 implementation (no `<bits/stdc++.h>` outside contest templates).
- Built-in `assert`-based unit tests & brute-force checks so every file compiles and validates independently.

---

## Table of Contents

| # | Category | Description | Link |
|---|----------|-------------|------|
| 01 | C++ Fundamentals | Fast I/O, bit manipulation, lambdas, comparators, structured bindings | [01_cpp_fundamentals](01_cpp_fundamentals/README.md) |
| 02 | STL | Containers, sorting, binary search, coordinate compression, PBDS | [02_stl](02_stl/README.md) |
| 03 | Mathematics | Number theory, modular arithmetic, combinatorics, linear algebra, NTT-prep | [03_mathematics](03_mathematics/README.md) |
| 04 | Number Systems & Bitmask | Submask enumeration, SOS DP, Gray code, XOR basis, Meet in the Middle | [04_number_systems_and_bitmask](04_number_systems_and_bitmask/README.md) |
| 05 | Data Structures | DSU, Fenwick, Segment Trees, Sparse Tables, Mo's, Treaps, HLD, Centroid, Wavelet, Li Chao | [05_data_structures](05_data_structures/README.md) |
| 06 | Graph Theory | Shortest paths, MST, SCC, Bridges, LCA, Virtual Tree, Max Flow, MCMF, 2-SAT | [06_graph_theory](06_graph_theory/README.md) |
| 07 | Dynamic Programming | Knapsack, LIS/LCS, Interval, Digit, Tree/Rerooting, D&C, Knuth, CHT, Profile | [07_dynamic_programming](07_dynamic_programming/README.md) |
| 08 | String Algorithms | Double hashing, KMP, Z, Manacher, Trie, Aho-Corasick, Suffix Array, SAM, Duval | [08_string_algorithms](08_string_algorithms/README.md) |
| 09 | Searching & Sorting | Binary/Ternary search, Parallel Binary Search, Merge Sort inversions, Radix Sort | [09_searching_and_sorting](09_searching_and_sorting/README.md) |
| 10 | Greedy Algorithms | Interval scheduling/covering, Huffman, Exchange Arguments, Two Pointers, Sweep Line | [10_greedy_algorithms](10_greedy_algorithms/README.md) |
| 11 | Computational Geometry | 2D primitives, intersections, polygons, Convex Hull, Rotating Calipers, Half-Plane | [11_computational_geometry](11_computational_geometry/README.md) |
| 12 | Game Theory | Nim, Mex, Sprague-Grundy theorem, Game DP | [12_game_theory](12_game_theory/README.md) |
| 13 | Advanced Techniques | Small-to-Large / DSU on Tree, Offline Dynamic Connectivity, Freivalds, Sqrt tricks | [13_advanced_techniques](13_advanced_techniques/README.md) |
| 14 | Interactive Problems | Interactive protocol, flushing, query handling, local mock testing | [14_interactive_problems](14_interactive_problems/README.md) |
| 15 | Debugging & Testing | `dbg(...)` pretty-printer, `mt19937_64` generator, differential stress testing | [15_debugging_and_testing](15_debugging_and_testing/README.md) |
| 16 | Templates | Default contest, ICPC team, Graph, Math/ModInt, and Geometry starters | [16_templates](16_templates/README.md) |

---

## Reference Guides

- [ROADMAP.md](ROADMAP.md) — Complete topic index and validation status.
- [CHEATSHEET.md](CHEATSHEET.md) — Time complexities, constraints-to-complexity guide, STL & math formulas.
- [PATTERNS.md](PATTERNS.md) — Problem-solving pattern recognition guide.
- [REFERENCES.md](REFERENCES.md) — Curated books, blogs, and online judges.
- [CONTRIBUTING.md](CONTRIBUTING.md) — Code & documentation standards for adding algorithms.

---

## How to Use & Compile

### Supported C++ Standards
- **Default:** C++17 (`-std=c++17`)
- **Compatible:** C++20 (`-std=c++20`)

### Compile a Single File
```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wshadow 06_graph_theory/dijkstra.cpp -o dijkstra
./dijkstra
```

### Validate the Entire Repository
Requires Python 3.10+ and `g++`:
```bash
python3 scripts/validate.py --std c++17
python3 scripts/validate.py --std c++20
```

## License

MIT License — see [LICENSE](LICENSE).
