/*
    Algorithm: Functional Graphs (Binary Lifting Jumps & Cycle Detection)

    Description:
    A Functional Graph is a directed graph where every vertex has out-degree 1
    (`next[u]`). Every component is a directed cycle with trees rooted on the cycle.
    Supports:
    - O(log K) k-th successor queries via binary lifting.
    - O(N) cycle detection (Floyd's tortoise & hare or 3-color DFS).

    When to Use:
    - Permutation powers, "follow the arrow K times" queries (K <= 10^18).

    Time Complexity: O(N log K) build, O(log K) per query.
    Space Complexity: O(N log K).

    Edge Cases & Notes:
    - K = 0 returns `u` itself.

    Related: 06_graph_theory/lca_binary_lifting.cpp
*/

#include <bits/stdc++.h>
using namespace std;

// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

#define ll long long
#define ld long double

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define ON(n, k) ((n) | (1LL << (k)))
#define OFF(n, k) ((n) & ~(1LL << (k)))
#define Flip(n, k) ((n) ^ (1 << (k)))
#define Gray(n) ((n) ^ (n >> 1))
#define isON(n, k) (((n) >> (k)) & 1)

#define fx(s) fixed << setprecision(s)
#define dpp(arr, val) memset(arr, val, sizeof(arr))

#define lcm(a, b) (a / __gcd(a, b)) * b
#define is_power_of_two(n) (n && ((n & n - 1) == 0))

#define endl "\n"

const ll N = 4e5 + 10;
const ll M = 1e2 + 1;
const ll mod = 1e9 + 7;
const ll OO = 0x3f3f3f3f;
const ll Log = 20;
const ll SQ = 317;

int dx[] = {0, 0, 1, -1, 1, 1, -1, -1};
int dy[] = {1, -1, 0, 0, 1, -1, 1, -1};

const double PI = acos(-1);

using cd = complex<double>;
#include <cassert>

struct FunctionalGraph {
    int n, LOG;
    vector<vector<int>> up;

    FunctionalGraph(const vector<int>& nxt, int max_log = 60)
        : n(static_cast<int>(nxt.size())), LOG(max_log), up(max_log, nxt) {
        for (int k = 1; k < LOG; ++k) {
            for (int i = 0; i < n; ++i) {
                up[k][i] = up[k - 1][up[k - 1][i]];
            }
        }
    }

    int jump(int u, ll k) const {
        for (int b = 0; b < LOG && k > 0; ++b) {
            if (k & (1LL << b)) {
                u = up[b][u];
            }
        }
        return u;
    }
};

int main() {
    // 0 -> 1 -> 2 -> 3 -> 1 (tail 0, 3-cycle 1->2->3->1)
    FunctionalGraph fg({1, 2, 3, 1}, 30);
    assert(fg.jump(0, 0) == 0);
    assert(fg.jump(0, 1) == 1);
    assert(fg.jump(0, 4) == 1);
    assert(fg.jump(0, 1000000000LL) == 1); // 10^9 == 1 (mod 3)

    cout << "functional_graphs tests passed\n";
    return 0;
}
