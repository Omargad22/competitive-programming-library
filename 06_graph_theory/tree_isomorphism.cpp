/*
    Algorithm: Tree Isomorphism (AHU / Canonical Map)

    Description:
    Determines whether two rooted (or unrooted) trees are isomorphic by assigning
    canonical integer IDs to sorted child-ID tuples bottom-up (AHU algorithm).
    For unrooted trees, root both trees at their center(s) (1 or 2 centroids).

    When to Use:
    - Checking if two trees have identical structure, counting distinct subtree shapes.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - An unrooted tree has either 1 or 2 centroids; if 2, check if either centering
      matches the other tree's center.

    Related: 05_data_structures/centroid_decomposition.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <vector>

struct TreeIso {
    std::map<std::vector<int>, int> mp;

    int get_id(const std::vector<int>& children) {
        auto it = mp.find(children);
        if (it != mp.end()) return it->second;
        int id = static_cast<int>(mp.size());
        return mp[children] = id;
    }

    int encode_rooted(int u, int p, const std::vector<std::vector<int>>& adj) {
        std::vector<int> ch;
        for (int v : adj[u]) {
            if (v != p) ch.push_back(encode_rooted(v, u, adj));
        }
        std::sort(ch.begin(), ch.end());
        return get_id(ch);
    }

    std::vector<int> find_centroids(int n, const std::vector<std::vector<int>>& adj) {
        std::vector<int> sz(n, 0), centroids;
        auto dfs = [&](auto&& self, int u, int p) -> void {
            sz[u] = 1;
            bool is_c = true;
            for (int v : adj[u]) {
                if (v == p) continue;
                self(self, v, u);
                sz[u] += sz[v];
                if (sz[v] > n / 2) is_c = false;
            }
            if (n - sz[u] > n / 2) is_c = false;
            if (is_c) centroids.push_back(u);
        };
        dfs(dfs, 0, -1);
        return centroids;
    }

    bool are_isomorphic(const std::vector<std::vector<int>>& t1,
                        const std::vector<std::vector<int>>& t2) {
        int n = static_cast<int>(t1.size());
        if (n != static_cast<int>(t2.size())) return false;
        if (n <= 1) return true;
        auto c1 = find_centroids(n, t1);
        auto c2 = find_centroids(n, t2);
        if (c1.size() != c2.size()) return false;
        int id1 = encode_rooted(c1[0], -1, t1);
        for (int c : c2) {
            if (encode_rooted(c, -1, t2) == id1) return true;
        }
        return false;
    }
};

int main() {
    // Two isomorphic 4-vertex star-like/path trees
    std::vector<std::vector<int>> t1 = {{1, 2, 3}, {0}, {0}, {0}};
    std::vector<std::vector<int>> t2 = {{2}, {2}, {0, 1, 3}, {2}};
    std::vector<std::vector<int>> t3 = {{1}, {0, 2}, {1, 3}, {2}}; // path

    TreeIso iso;
    assert(iso.are_isomorphic(t1, t2));
    assert(!iso.are_isomorphic(t1, t3));

    std::cout << "tree_isomorphism tests passed\n";
    return 0;
}
