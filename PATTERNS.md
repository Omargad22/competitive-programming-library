# Problem-Solving Patterns Guide

Use this quick-recognition guide during contests to map problem symptoms to the right technique.

## Searching & Optimization
- **"Minimize the maximum" / "Maximize the minimum"** -> Binary Search on Answer (`09_searching_and_sorting/binary_and_ternary_search.cpp`).
- **Offline multi-query "earliest time condition holds"** -> Parallel Binary Search (`09_searching_and_sorting/parallel_binary_search.cpp`).
- **Unimodal cost function** -> Ternary Search (`09_searching_and_sorting/binary_and_ternary_search.cpp`).

## Arrays & Range Queries
- **Static RMQ (min/max/gcd)** -> Sparse Table (`05_data_structures/sparse_table.cpp`).
- **Static associative non-idempotent range query** -> Disjoint Sparse Table (`05_data_structures/disjoint_sparse_table.cpp`).
- **Point update + prefix/range sum** -> Fenwick Tree (`05_data_structures/fenwick_tree.cpp`).
- **Range update + range query** -> Lazy Segment Tree (`05_data_structures/segment_tree_lazy.cpp`).
- **Range k-th smallest / count <= k** -> Persistent SegTree (`05_data_structures/persistent_segment_tree.cpp`) or Wavelet Tree (`05_data_structures/wavelet_tree.cpp`).
- **Offline range frequency / mode / distinct** -> Mo's Algorithm (`05_data_structures/mos_algorithm.cpp`).

## Trees
- **Path queries with updates** -> Heavy-Light Decomposition (`05_data_structures/heavy_light_decomposition.cpp`).
- **Subtree queries (static)** -> Euler Tour + Fenwick/SegTree (`06_graph_theory/euler_tour_and_tree_diameter.cpp`).
- **Subtree distinct colors / frequencies (offline)** -> DSU on Tree / Small-to-Large (`13_advanced_techniques/small_to_large_dsu_on_tree.cpp`).
- **Count paths of length K / dynamic nearest marked** -> Centroid Decomposition (`05_data_structures/centroid_decomposition.cpp`).
- **Queries on subsets of K vertices across tree** -> Virtual Tree (`06_graph_theory/virtual_tree.cpp`).
- **Answer needed for every root** -> Rerooting DP (`07_dynamic_programming/tree_and_rerooting_dp.cpp`).

## Graphs
- **0/1 edge weights** -> 0-1 BFS (`06_graph_theory/zero_one_bfs_and_multisource_bfs.cpp`).
- **Directed cycles collapsing into DAG** -> Tarjan SCC (`06_graph_theory/scc_kosaraju_tarjan.cpp`).
- **Boolean pairwise constraints `(a OR b)`** -> 2-SAT (`06_graph_theory/two_sat.cpp`).
- **Min-cut / Project selection / Bipartite matching** -> Dinic's Max Flow (`06_graph_theory/max_flow_dinic_edmonds_karp.cpp`).
- **Dynamic edge add/remove (offline)** -> Offline Dynamic Connectivity (`13_advanced_techniques/offline_dynamic_connectivity.cpp`).

## Dynamic Programming
- **`dp[i] = min_j (m_j * x_i + c_j)`** -> Convex Hull Trick (`07_dynamic_programming/convex_hull_trick.cpp`) or Li Chao Tree (`05_data_structures/li_chao_tree.cpp`).
- **Partition into K subarrays with Quadrangle Inequality** -> D&C DP (`07_dynamic_programming/divide_and_conquer_dp.cpp`).
- **Interval DP with Quadrangle Inequality** -> Knuth Optimization (`07_dynamic_programming/knuth_optimization.cpp`).
- **Subset sums over masks `N <= 20`** -> SOS DP (`04_number_systems_and_bitmask/sos_dp.cpp`).
