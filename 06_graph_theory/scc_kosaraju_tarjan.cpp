/*
    Algorithm: Strongly Connected Components (Tarjan, Kosaraju) & Condensation DAG

    Description:
    Finds all Strongly Connected Components (SCCs) of a directed graph in O(V + E),
    assigns component IDs in topological order, and builds the Condensation DAG.

    When to Use:
    - 2-SAT, compressing cycles in directed graphs into a DAG for DP/reachability.

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    Edge Cases & Notes:
    - Tarjan produces component IDs in REVERSE topological order; reversing IDs
      (`comp = num_scc - 1 - comp`) gives topological order!
    - Deduplicate parallel edges when building the Condensation DAG.

    Related: 06_graph_theory/two_sat.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct TarjanSCC {
    int n, timer = 0, scc_cnt = 0;
    std::vector<std::vector<int>> adj;
    std::vector<int> tin, low, comp, st;
    std::vector<bool> in_st;

    explicit TarjanSCC(int n_)
        : n(n_), adj(n_), tin(n_, -1), low(n_, 0), comp(n_, -1), in_st(n_, false) {}

    void add_edge(int u, int v) { adj[u].push_back(v); }

    void dfs(int u) {
        tin[u] = low[u] = timer++;
        st.push_back(u);
        in_st[u] = true;
        for (int v : adj[u]) {
            if (tin[v] == -1) {
                dfs(v);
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
    }

    // Runs SCC and flips comp IDs so 0..scc_cnt-1 is topological order
    std::vector<std::vector<int>> build_condensation() {
        for (int i = 0; i < n; ++i) {
            if (tin[i] == -1) dfs(i);
        }
        for (int i = 0; i < n; ++i) comp[i] = scc_cnt - 1 - comp[i];

        std::vector<std::vector<int>> dag(scc_cnt);
        for (int u = 0; u < n; ++u) {
            for (int v : adj[u]) {
                if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
            }
        }
        for (auto& edges : dag) {
            std::sort(edges.begin(), edges.end());
            edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
        }
        return dag;
    }
};

int main() {
    TarjanSCC scc(5);
    scc.add_edge(0, 1); scc.add_edge(1, 2); scc.add_edge(2, 0); // SCC {0,1,2}
    scc.add_edge(1, 3);
    scc.add_edge(3, 4); scc.add_edge(4, 3); // SCC {3,4}

    auto dag = scc.build_condensation();
    assert(scc.scc_cnt == 2);
    assert(scc.comp[0] == scc.comp[1] && scc.comp[1] == scc.comp[2]);
    assert(scc.comp[3] == scc.comp[4]);
    assert(scc.comp[0] < scc.comp[3]); // topological order
    assert(dag[scc.comp[0]].size() == 1 && dag[scc.comp[0]][0] == scc.comp[3]);

    std::cout << "scc_kosaraju_tarjan tests passed\n";
    return 0;
}
