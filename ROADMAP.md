# Competitive Programming Library Roadmap

This document tracks the implementation, testing, and documentation status of every topic in the repository.

Legend:
- `[x]` Implemented, compiled (`-std=c++17` & `-std=c++20`), and tested
- `[ ]` Pending

---

## Stage 2: 01. C++ Fundamentals & 02. STL

### 01. C++ Fundamentals (`01_cpp_fundamentals/`)
- [x] `fast_io.cpp` — Fast I/O (`ios::sync_with_stdio`, `cin.tie`, fast integer reader)
- [x] `bit_manipulation.cpp` — Bitwise operations, `__builtin_popcountll`, `clz`, `ctz`
- [x] `references_and_pointers.cpp` — References, pointers, `std::ref`, memory safety
- [x] `lambda_functions.cpp` — Generic lambdas, recursive lambdas (`y_combinator` / `auto&&`)
- [x] `structs_and_classes.cpp` — POD structs, constructors, structured initialization
- [x] `custom_comparators.cpp` — Function objects, lambdas, strict weak ordering
- [x] `operator_overloading.cpp` — Arithmetic, stream, and comparison operator overloading
- [x] `pair_and_tuple.cpp` — `std::pair`, `std::tuple`, `tie`, lexicographical comparison
- [x] `structured_bindings.cpp` — C++17 structured bindings in loops and functions
- [x] `useful_cpp_tricks.cpp` — `emplace_back`, `clamp`, `exchange`, `all_of`/`any_of`, Pragmas/macros notes

### 02. STL (`02_stl/`)
- [x] `vector_usage.cpp` — `std::vector`, `reserve`, `shrink_to_fit`, 2D vectors
- [x] `string_usage.cpp` — `std::string`, `substr`, `find`, `stoi`/`to_string`, `string_view`
- [x] `pair_tuple_usage.cpp` — Practical STL patterns with `pair` and `tuple`
- [x] `stack_queue_deque.cpp` — `stack`, `queue`, `deque` operations and idioms
- [x] `priority_queue_usage.cpp` — Max-heap, min-heap, custom comparator heap
- [x] `set_and_multiset.cpp` — `set`, `multiset`, `lower_bound`, erasing single element in `multiset`
- [x] `map_and_unordered_map.cpp` — `map`, `unordered_map`, custom hash (`splitmix64`) against anti-hash tests
- [x] `unordered_set_usage.cpp` — `unordered_set` with safe custom hash
- [x] `bitset_usage.cpp` — `std::bitset`, `_Find_first`, `_Find_next`, subset DP speedup
- [x] `list_and_array.cpp` — `std::list` (splice/iterators) and `std::array`
- [x] `sorting_algorithms.cpp` — `std::sort`, `stable_sort`, `partial_sort`, `is_sorted`
- [x] `binary_search_stl.cpp` — `binary_search`, `lower_bound`, `upper_bound`, `equal_range`
- [x] `permutations_and_nth_element.cpp` — `next_permutation`, `prev_permutation`, `nth_element`
- [x] `accumulate_and_iota.cpp` — `std::accumulate`, `partial_sum`, `adjacent_difference`, `iota`
- [x] `unique_and_erase.cpp` — Erase-remove idiom, `std::unique`, deduplication
- [x] `coordinate_compression.cpp` — Sorting + `unique` + `lower_bound` mapping
- [x] `pbds_ordered_set.cpp` — GNU PBDS `tree` (`order_of_key`, `find_by_order`)

---

## Stage 3: 03. Mathematics & 04. Number Systems and Bitmask

### 03. Mathematics (`03_mathematics/`)
- [x] `gcd_lcm.cpp` — Euclidean GCD, LCM without overflow
- [x] `extended_euclidean.cpp` — Extended GCD, linear Diophantine equations
- [x] `modular_arithmetic.cpp` — Reusable `ModInt` struct with `+, -, *, /, pow, inv`
- [x] `binary_and_modular_exponentiation.cpp` — Binary exponentiation & modular exponentiation
- [x] `modular_inverse.cpp` — Fermat's Little Theorem, Extended GCD, and O(N) batch inverse
- [x] `sieve_of_eratosthenes.cpp` — Classic sieve, segmented sieve
- [x] `linear_sieve.cpp` — O(N) Euler linear sieve & Smallest Prime Factor (SPF)
- [x] `prime_factorization.cpp` — Trial division, SPF factorization, Pollard's Rho + Miller-Rabin
- [x] `euler_totient.cpp` — Single `phi(n)` and sieve `phi[1..N]`
- [x] `divisors.cpp` — Divisor generation, number of divisors, sum of divisors
- [x] `mobius_function.cpp` — Mobius function `mu[1..N]` via linear sieve & Mobius inversion
- [x] `chinese_remainder_theorem.cpp` — General CRT (non-coprime moduli supported)
- [x] `wilsons_and_fermats_theorems.cpp` — Wilson's theorem, Fermat's theorem, `n! mod p`
- [x] `combinatorics_ncr_npr.cpp` — Precomputed factorials/inv-factorials, `nCr`, `nPr`, Lucas' theorem
- [x] `pascal_triangle_and_catalan.cpp` — Pascal's triangle `nCr` (any mod) & Catalan numbers
- [x] `inclusion_exclusion.cpp` — Inclusion-Exclusion principle examples (coprime count, derangements)
- [x] `pigeonhole_principle.cpp` — Subarray sum divisible by N via Pigeonhole principle
- [x] `probability_and_expected_value.cpp` — Linearity of expectation, DP probability/expected value
- [x] `matrix_exponentiation.cpp` — Generic matrix multiplication & power
- [x] `fast_fibonacci.cpp` — Fast doubling Fibonacci in `O(log n)`
- [x] `gaussian_elimination.cpp` — Real, modulo `p`, and XOR (GF(2)) Gaussian elimination
- [x] `floor_sum.cpp` — AtCoder-style `floor_sum(n, m, a, b)` in `O(log m)`
- [x] `integer_sqrt.cpp` — Exact `isqrt` and `k`-th root without floating-point precision loss
- [x] `advanced_number_theory.cpp` — Discrete Log (BSGS), Primitive Root, Tonelli-Shanks (Sqrt mod p)

### 04. Number Systems and Bitmask (`04_number_systems_and_bitmask/`)
- [x] `bitmask_basics.cpp` — Bitmask set representation, operations, bit iteration
- [x] `submask_and_supermask_enumeration.cpp` — `O(3^n)` submask enumeration & supermask enumeration
- [x] `sos_dp.cpp` — Sum over Subsets DP (`O(n 2^n)`)
- [x] `bitmask_dp.cpp` — TSP / Hamiltonian path bitmask DP
- [x] `gray_code.cpp` — Gray code generation and inverse
- [x] `xor_tricks.cpp` — XOR swap, prefix XOR, `1..n` XOR, missing/single number
- [x] `xor_basis.cpp` — Linear XOR Basis (max XOR, kth XOR, check span)
- [x] `meet_in_the_middle.cpp` — Subset sum / XOR with `N <= 40` via Meet in the Middle

---

## Stage 4: 05. Data Structures (`05_data_structures/`)
- [x] `dsu.cpp` — Disjoint Set Union (path compression + union by size/rank)
- [x] `dsu_rollback.cpp` — DSU with Rollback (no path compression, undo stack)
- [x] `fenwick_tree.cpp` — 1D BIT (point update, range sum, binary lifting on BIT)
- [x] `fenwick_tree_2d.cpp` — 2D Fenwick Tree
- [x] `segment_tree.cpp` — Recursive Segment Tree (generic monoid)
- [x] `segment_tree_lazy.cpp` — Segment Tree with Lazy Propagation
- [x] `segment_tree_iterative.cpp` — Iterative Segment Tree (bottom-up, fast constant factor)
- [x] `persistent_segment_tree.cpp` — Persistent Segment Tree (k-th smallest on subarray)
- [x] `dynamic_segment_tree.cpp` — Sparse / Dynamic Segment Tree (`[0, 10^9]`)
- [x] `merge_sort_tree.cpp` — Merge Sort Tree (count `<= k` in range `[l, r]`)
- [x] `sparse_table.cpp` — Sparse Table (`O(1)` idempotent RMQ)
- [x] `disjoint_sparse_table.cpp` — Disjoint Sparse Table (`O(1)` associative range query)
- [x] `sqrt_decomposition.cpp` — Block-based Sqrt Decomposition
- [x] `mos_algorithm.cpp` — Mo's Algorithm (Hilbert order optimization)
- [x] `mos_with_updates.cpp` — Mo's Algorithm with Point Updates (`O(N^(5/3))`)
- [x] `treap.cpp` — Randomized Treap (split, merge, order statistics)
- [x] `implicit_treap.cpp` — Implicit Treap (array with reverse, range add, split/merge)
- [x] `monotonic_stack_and_queue.cpp` — Next Greater Element & Sliding Window Min/Max
- [x] `cartesian_tree.cpp` — Linear-time Cartesian Tree construction
- [x] `heavy_light_decomposition.cpp` — HLD with Segment Tree for path & subtree queries
- [x] `centroid_decomposition.cpp` — Centroid Decomposition (tree distances / updates)
- [x] `wavelet_tree.cpp` — Wavelet Tree (k-th smallest, range count `<= k`, range frequency)
- [x] `li_chao_tree.cpp` — Li Chao Tree for dynamic convex hull / line queries

---

## Stage 5: 06. Graph Theory (`06_graph_theory/`)
- [x] `graph_representation.cpp` — Adjacency list, compressed CSR, edge list
- [x] `dfs_and_bfs.cpp` — DFS, BFS, connected components, flood fill
- [x] `cycle_detection.cpp` — Cycle detection in directed (3-color) & undirected graphs
- [x] `topological_sort.cpp` — DFS-based & Kahn's algorithm topological sort
- [x] `bipartite_check.cpp` — 2-coloring BFS/DFS bipartite check
- [x] `mst_kruskal_prim.cpp` — Kruskal's & Prim's Minimum Spanning Tree
- [x] `dijkstra.cpp` — Dijkstra's shortest path (`O((V+E) log V)`)
- [x] `bellman_ford.cpp` — Bellman-Ford + negative cycle detection/extraction
- [x] `floyd_warshall.cpp` — All-pairs shortest paths + negative cycle check
- [x] `dag_shortest_path.cpp` — Shortest/longest path in DAG via topological order
- [x] `zero_one_bfs_and_multisource_bfs.cpp` — 0-1 BFS (`deque`) & Multi-source BFS
- [x] `scc_kosaraju_tarjan.cpp` — Kosaraju, Tarjan SCC, & Condensation DAG
- [x] `bridges_and_articulation_points.cpp` — Tarjan bridges, articulation points, BCC
- [x] `eulerian_path_circuit.cpp` — Hierholzer's algorithm (directed & undirected)
- [x] `hamiltonian_path.cpp` — Bitmask DP Hamiltonian path/cycle
- [x] `lca_binary_lifting.cpp` — Binary Lifting LCA + path aggregates
- [x] `euler_tour_and_tree_diameter.cpp` — Euler tour flattening & Tree Diameter (2x BFS / DP)
- [x] `virtual_tree.cpp` — Auxiliary / Virtual Tree construction (`O(k log k)`)
- [x] `max_flow_dinic_edmonds_karp.cpp` — Dinic's (`O(V^2 E)` / `O(E sqrt(V))`) & Edmonds-Karp
- [x] `min_cost_max_flow.cpp` — MCMF using SPFA / Dijkstra with Johnson potentials
- [x] `bipartite_matching_hopcroft_karp.cpp` — Kuhn's & Hopcroft-Karp (`O(E sqrt(V))`)
- [x] `two_sat.cpp` — 2-SAT solver using Tarjan SCC
- [x] `functional_graphs.cpp` — Succinct graph cycle detection & binary lifting jumps
- [x] `tree_isomorphism.cpp` — Rooted & unrooted tree isomorphism (AHU / hashing)

---

## Stage 6: 07. Dynamic Programming (`07_dynamic_programming/`)
- [x] `basic_and_fibonacci_dp.cpp` — Memoization vs tabulation, space-optimized Fibonacci/stairs
- [x] `grid_dp.cpp` — Grid paths, min-cost path, obstacles
- [x] `knapsack_and_subset_sum.cpp` — 0/1 Knapsack, Unbounded Knapsack, Subset Sum, Coin Change
- [x] `lis_and_lcs.cpp` — `O(n log n)` LIS with reconstruction, LCS, Edit Distance, Longest Common Substring
- [x] `interval_dp.cpp` — Matrix chain / burst balloons / palindrome partition style Interval DP
- [x] `digit_dp.cpp` — Digit DP template (count numbers in `[L, R]` with property)
- [x] `tree_and_rerooting_dp.cpp` — Tree DP (independent set / subtree sizes) & Rerooting DP
- [x] `dag_and_graph_dp.cpp` — Longest path in DAG, DP on functional/state graphs
- [x] `string_and_probability_dp.cpp` — Edit/regex/palindrome DP & Probability/Expected Value DP
- [x] `divide_and_conquer_dp.cpp` — D&C DP Optimization (`O(K N log N)`)
- [x] `knuth_optimization.cpp` — Knuth's Optimization (`O(N^2)`)
- [x] `convex_hull_trick.cpp` — Monotonic CHT (`O(N)`) & LineContainer (`O(N log N)`)
- [x] `li_chao_tree_dp.cpp` — Li Chao Tree DP optimization example
- [x] `monotonic_queue_dp.cpp` — Bounded Knapsack / Sliding Window DP optimization
- [x] `profile_dp.cpp` — Broken Profile DP (domino tiling `N x M`)

---

## Stage 7: 08. Strings, 09. Searching & Sorting, 10. Greedy, 11. Geometry

### 08. String Algorithms (`08_string_algorithms/`)
- [x] `string_hashing.cpp` — Single & Double Polynomial Rolling Hash
- [x] `kmp_and_z_algorithm.cpp` — Prefix Function (KMP) & Z-Algorithm
- [x] `manacher.cpp` — Manacher's `O(N)` longest palindromic substring
- [x] `trie.cpp` — Standard Trie & Binary Bitwise Trie
- [x] `aho_corasick.cpp` — Aho-Corasick Automaton (multi-pattern matching)
- [x] `suffix_array_and_lcp.cpp` — `O(N log N)` Suffix Array + Kasai's `O(N)` LCP Array
- [x] `suffix_automaton.cpp` — Suffix Automaton (distinct substrings, occurrences, LCS)
- [x] `lyndon_and_booth.cpp` — Duval's Lyndon Factorization & Booth's `O(N)` Minimum Rotation

### 09. Searching and Sorting (`09_searching_and_sorting/`)
- [x] `binary_and_ternary_search.cpp` — Binary Search, Binary Search on Answer, Ternary Search
- [x] `parallel_binary_search.cpp` — Parallel Binary Search (offline multi-query binary search)
- [x] `sorting_and_inversions.cpp` — Merge Sort (with Inversion Count), Quick Sort, Counting Sort, Radix Sort

### 10. Greedy Algorithms (`10_greedy_algorithms/`)
- [x] `interval_greedy.cpp` — Activity Selection, Interval Scheduling, Interval Covering
- [x] `huffman_and_exchange_arguments.cpp` — Huffman Coding & Exchange Argument scheduling
- [x] `two_pointers_sliding_window_sweep.cpp` — Two Pointers, Sliding Window, Sweep Line

### 11. Computational Geometry (`11_computational_geometry/`)
- [x] `point_vector_primitives.cpp` — 2D Point/Vector, Dot/Cross product, Orientation
- [x] `line_and_segment_intersection.cpp` — Line intersection, Segment intersection, Point-to-segment distance
- [x] `polygon_algorithms.cpp` — Polygon Area (Shoelace), Point in Polygon (winding/ray & `O(log N)` convex)
- [x] `convex_hull.cpp` — Andrew's Monotonic Chain & Graham Scan
- [x] `closest_pair_and_rotating_calipers.cpp` — Closest Pair (`O(N log N)`) & Rotating Calipers (diameter)
- [x] `circle_and_half_plane.cpp` — Circle-Line/Circle-Circle intersection & Half-Plane Intersection (`O(N log N)`)

---

## Stage 8: 12. Game Theory, 13. Advanced, 14. Interactive, 15. Debugging, 16. Templates

### 12. Game Theory (`12_game_theory/`)
- [x] `nim_and_sprague_grundy.cpp` — Nim Game, Mex, Grundy Numbers, Sprague-Grundy, Game DP

### 13. Advanced Techniques (`13_advanced_techniques/`)
- [x] `small_to_large_dsu_on_tree.cpp` — Small-to-Large merging & DSU on Tree (Sack)
- [x] `offline_dynamic_connectivity.cpp` — Divide & Conquer on Queries + DSU with Rollback
- [x] `randomized_and_sqrt_tricks.cpp` — Randomized hashing, Freivalds' algorithm, Sqrt batching/heavy-light

### 14. Interactive Problems (`14_interactive_problems/`)
- [x] `interactive_protocol.cpp` — Interactive problem template, query handling, flushing, local testing notes

### 15. Debugging and Testing (`15_debugging_and_testing/`)
- [x] `debug_template.cpp` — Pretty-print `dbg(...)` macro for containers/tuples
- [x] `random_generator_and_stress_test.cpp` — `mt19937_64` generator, differential testing, sanitizer guide

### 16. Templates (`16_templates/`)
- [x] `default_contest_template.cpp` — Fast, clean single-file contest template
- [x] `icpc_team_template.cpp` — ICPC multi-test & fast I/O template
- [x] `graph_template.cpp` — Reusable graph + BFS/DFS/Dijkstra starter
- [x] `math_and_modint_template.cpp` — ModInt + Comb + Prime starter
- [x] `geometry_template.cpp` — 2D Point/Line/Polygon starter
