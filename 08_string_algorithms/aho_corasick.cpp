/*
    Algorithm: Aho-Corasick Automaton

    Description:
    Builds a Trie + failure links (`link`) + compressed automaton transitions (`go`)
    for a dictionary of patterns, enabling O(|Text|) multi-pattern matching and
    DP on forbidden/required dictionary words.

    When to Use:
    - Searching multiple patterns simultaneously in a text.
    - String DP avoiding/counting occurrences of dictionary words.

    Time Complexity: O(sum(|P_i|) * SIGMA + |Text|)
    Space Complexity: O(sum(|P_i|) * SIGMA)

    Edge Cases & Notes:
    - Aggregate match counts along failure links in BFS order (`bfs_order`)
      to count occurrences of EVERY pattern in O(|Text| + sum(|P_i|))!

    Related: 08_string_algorithms/trie.cpp, 08_string_algorithms/kmp_and_z_algorithm.cpp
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

struct AhoCorasick {
    static constexpr int SIGMA = 26;
    struct Node {
        array<int, SIGMA> nxt{};
        int link = 0;
        int out_cnt = 0;
        vector<int> pat_ids;
        Node() { nxt.fill(0); }
    };

    vector<Node> nodes{Node{}};
    vector<int> bfs_order;
    int num_patterns = 0;

    int add_pattern(const string& s) {
        int u = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[u].nxt[c] == 0) {
                nodes[u].nxt[c] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            u = nodes[u].nxt[c];
        }
        int id = num_patterns++;
        nodes[u].pat_ids.push_back(id);
        ++nodes[u].out_cnt;
        return id;
    }

    void build() {
        queue<int> q;
        for (int c = 0; c < SIGMA; ++c) {
            if (nodes[0].nxt[c] != 0) q.push(nodes[0].nxt[c]);
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            bfs_order.push_back(u);
            int f = nodes[u].link;
            nodes[u].out_cnt += nodes[f].out_cnt;
            for (int c = 0; c < SIGMA; ++c) {
                int v = nodes[u].nxt[c];
                if (v != 0) {
                    nodes[v].link = nodes[f].nxt[c];
                    q.push(v);
                } else {
                    nodes[u].nxt[c] = nodes[f].nxt[c];
                }
            }
        }
    }

    // Returns frequency of each pattern id in `text`
    vector<int> count_occurrences(const string& text) const {
        vector<int> hits(nodes.size(), 0);
        int u = 0;
        for (char ch : text) {
            u = nodes[u].nxt[ch - 'a'];
            ++hits[u];
        }
        for (int i = static_cast<int>(bfs_order.size()) - 1; i >= 0; --i) {
            int v = bfs_order[i];
            hits[nodes[v].link] += hits[v];
        }
        vector<int> ans(num_patterns, 0);
        for (size_t node = 0; node < nodes.size(); ++node) {
            for (int pid : nodes[node].pat_ids) ans[pid] += hits[node];
        }
        return ans;
    }
};

int main() {
    AhoCorasick ac;
    int id0 = ac.add_pattern("he");
    int id1 = ac.add_pattern("she");
    int id2 = ac.add_pattern("hers");
    int id3 = ac.add_pattern("his");
    ac.build();

    auto cnt = ac.count_occurrences("ahishers");
    assert(cnt[id0] == 1); // "he" in "hers"
    assert(cnt[id1] == 1); // "she" in "shers"
    assert(cnt[id2] == 1); // "hers"
    assert(cnt[id3] == 1); // "his"

    cout << "aho_corasick tests passed\n";
    return 0;
}
