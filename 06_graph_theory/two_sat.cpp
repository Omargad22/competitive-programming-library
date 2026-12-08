/*
    Algorithm: 2-SAT Solver (Tarjan SCC)

    Description:
    Solves boolean satisfiability for 2-CNF formulas (clauses of the form (a OR b))
    in linear time by building the implication graph (~a -> b, ~b -> a) and
    finding Strongly Connected Components.

    When to Use:
    - Binary choice problems with pairwise constraints (e.g., (x_i = A OR x_j = B)).

    Time Complexity: O(N + M) where N = variables, M = clauses.
    Space Complexity: O(N + M).

    Edge Cases & Notes:
    - Variable `i` (0..n-1) has positive literal `2*i` and negated literal `2*i + 1`.
    - Formula is satisfiable iff for all i, `comp[2*i] != comp[2*i + 1]`.
    - In Tarjan's SCC (reverse topological order), `val[i] = (comp[2*i] < comp[2*i + 1])`.

    Related: 06_graph_theory/scc_kosaraju_tarjan.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct TwoSAT {
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<bool> ans;

    explicit TwoSAT(int n_) : n(n_), adj(2 * n_), ans(n_, false) {}

    // Adds clause (a == val_a) OR (b == val_b)
    void add_or(int a, bool val_a, int b, bool val_b) {
        int u = 2 * a + (val_a ? 0 : 1);
        int v = 2 * b + (val_b ? 0 : 1);
        adj[u ^ 1].push_back(v);
        adj[v ^ 1].push_back(u);
    }

    void add_true(int a, bool val_a) { add_or(a, val_a, a, val_a); }

    bool solve() {
        int N = 2 * n, timer = 0, scc_cnt = 0;
        std::vector<int> tin(N, -1), low(N, 0), comp(N, -1), st;
        std::vector<bool> in_st(N, false);

        auto dfs = [&](auto&& self, int u) -> void {
            tin[u] = low[u] = timer++;
            st.push_back(u);
            in_st[u] = true;
            for (int v : adj[u]) {
                if (tin[v] == -1) {
                    self(self, v);
                    low[u] = std::min(low[u], low[v]);
                } else if (in_st[v]) {
                    low[u] = std::min(low[u], tin[v]);
                }
            }
            if (low[u] == tin[u]) {
                while (true) {
                    int v = st.back();
                    st.pop_back();
                    in_st[v] = false;
                    comp[v] = scc_cnt;
                    if (v == u) break;
                }
                ++scc_cnt;
            }
        };

        for (int i = 0; i < N; ++i) {
            if (tin[i] == -1) dfs(dfs, i);
        }
        for (int i = 0; i < n; ++i) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            // Lower Tarjan comp ID means later in topological order
            ans[i] = comp[2 * i] < comp[2 * i + 1];
        }
        return true;
    }
};

int main() {
    TwoSAT ts(3);
    // (x0 OR x1), (~x0 OR x2), (~x1 OR ~x2), (x0)
    ts.add_or(0, true, 1, true);
    ts.add_or(0, false, 2, true);
    ts.add_or(1, false, 2, false);
    ts.add_true(0, true);
    assert(ts.solve());
    assert(ts.ans[0] == true && ts.ans[2] == true && ts.ans[1] == false);

    ts.add_true(1, true); // contradiction with ~x1
    assert(!ts.solve());

    std::cout << "two_sat tests passed\n";
    return 0;
}
