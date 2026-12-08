/*
    Topic: Graph Representation (Adjacency List, Edge List, CSR / Forward Star)

    Description:
    Three standard graph representations in C++ CP:
    1. Adjacency List (`vector<vector<int>>` / `vector<vector<pair<int, long long>>>`).
    2. Edge List (`vector<Edge>`) for Kruskal / Bellman-Ford.
    3. Compressed Sparse Row (CSR) for ultra-fast cache-friendly traversal when V, E ~ 10^6.

    When to Use:
    - Adjacency List: default for 95% of graph problems.
    - CSR: tight memory/time limits with millions of edges.

    Time Complexity: O(V + E) construction and full traversal.
    Space Complexity: O(V + E).

    Edge Cases & Notes:
    - Handle 0-based vs 1-based vertex indexing consistently.
    - For undirected graphs, add both (u, v) and (v, u).

    Related: 06_graph_theory/dfs_and_bfs.cpp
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

struct CSRGraph {
    int n;
    vector<int> head, to, nxt;

    CSRGraph(int n_, int m_reserve = 0) : n(n_), head(n_, -1) {
        to.reserve(m_reserve);
        nxt.reserve(m_reserve);
    }

    void add_edge(int u, int v) {
        to.push_back(v);
        nxt.push_back(head[u]);
        head[u] = static_cast<int>(to.size()) - 1;
    }

    int degree(int u) const {
        int cnt = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) ++cnt;
        return cnt;
    }
};

int main() {
    CSRGraph g(4, 4);
    g.add_edge(0, 1);
    g.add_edge(0, 2);
    g.add_edge(1, 3);
    assert(g.degree(0) == 2);
    assert(g.degree(1) == 1);
    assert(g.degree(3) == 0);

    cout << "graph_representation tests passed\n";
    return 0;
}
