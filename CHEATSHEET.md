# Competitive Programming Cheatsheet

## 1. Constraints to Expected Time Complexity (1–2s TL, ~10^8 ops/sec)

| Max `N` | Expected Complexity | Typical Algorithms |
|---------|---------------------|--------------------|
| `N <= 10` | `O(N!)` | Permutations, brute-force backtracking |
| `N <= 20` | `O(2^N)` or `O(N * 2^N)` | Bitmask DP, subset enumeration |
| `N <= 40` | `O(2^(N/2))` | Meet in the Middle |
| `N <= 500` | `O(N^3)` | Floyd-Warshall, Interval DP, Gaussian Elimination |
| `N <= 5,000` | `O(N^2)` | 2D DP, Quadratic tree DP, Pascal's triangle |
| `N <= 100,000` | `O(N sqrt(N))` or `O(N log^2 N)` | Mo's, Sqrt decomp, HLD, Merge Sort Tree |
| `N <= 500,000` | `O(N log N)` | Sorting, SegTree, BIT, Dijkstra, Suffix Array |
| `N <= 10^7` | `O(N)` | Linear Sieve, KMP, Z, Manacher, Two Pointers |
| `N <= 10^18` | `O(log N)` or `O(sqrt(N))` | Binary Search, Matrix Exp, Pollard's Rho |

---

## 2. Essential STL Pitfalls

- `std::accumulate(v.begin(), v.end(), 0LL)` — **always `0LL`**, never `0` (int overflow).
- `std::set::lower_bound(x)` — **never** `std::lower_bound(s.begin(), s.end(), x)` (O(N) vs O(log N)).
- `std::multiset::erase(x)` — erases **all** copies; use `ms.erase(ms.find(x))` for one copy.
- `std::unordered_map` — **always** use a `splitmix64` custom hash on Codeforces.
- `__builtin_clz(0)` / `__builtin_ctz(0)` — Undefined Behavior; always guard `x == 0`.
- `1LL << k` — use `1ULL << k` or `1LL << k` when `k >= 31`.

---

## 3. Key Math Formulas

- **Sum of `1..n`:** `n(n+1)/2` | **Sum of squares:** `n(n+1)(2n+1)/6`
- **Geometric series:** `sum_{i=0}^{k-1} r^i = (r^k - 1) / (r - 1)`
- **Stars and Bars:** Non-negative solutions to `x_1 + ... + x_k = n` is `C(n + k - 1, k - 1)`.
- **Catalan:** `C_n = C(2n, n) / (n + 1)` (`1, 1, 2, 5, 14, 42, 132, ...`).
- **Derangements:** `D_n = (n - 1)(D_{n-1} + D_{n-2})`.
- **Euler's Formula (Planar Graphs):** `V - E + F = 2` (connected).
- **Pick's Theorem:** `Area = I + B / 2 - 1` (`2*Area = 2*I + B - 2`).
- **Mobius Inversion:** `[n == 1] = sum_{d | n} mu(d)`.
- **Totient Sum:** `n = sum_{d | n} phi(d)`.
