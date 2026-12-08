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

struct TreeIso {
    map<vector<int>, int> mp;

    int get_id(const vector<int>& children) {
        auto it = mp.find(children);
        if (it != mp.end()) return it->second;
        int id = static_cast<int>(mp.size());
        return mp[children] = id;
    }

    int encode_rooted(int u, int p, const vector<vector<int>>& adj) {
        vector<int> ch;
        for (int v : adj[u]) {
            if (v != p) ch.push_back(encode_rooted(v, u, adj));
        }
        sort(all(ch));
        return get_id(ch);
    }

    vector<int> find_centroids(int n, const vector<vector<int>>& adj) {
        vector<int> sz(n, 0), centroids;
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

    bool are_isomorphic(const vector<vector<int>>& t1,
                        const vector<vector<int>>& t2) {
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
    vector<vector<int>> t1 = {{1, 2, 3}, {0}, {0}, {0}};
    vector<vector<int>> t2 = {{2}, {2}, {0, 1, 3}, {2}};
    vector<vector<int>> t3 = {{1}, {0, 2}, {1, 3}, {2}}; // path

    TreeIso iso;
    assert(iso.are_isomorphic(t1, t2));
    assert(!iso.are_isomorphic(t1, t3));

    cout << "tree_isomorphism tests passed\n";
    return 0;
}
