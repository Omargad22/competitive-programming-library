/*
    Algorithm: Trie (String Trie & Binary Bitwise Trie)

    Description:
    1. String Trie: Prefix tree for lowercase strings (insert, count exact/prefix).
    2. Binary Trie: Prefix tree over 30-bit integers supporting max_xor(x) and
       erase(x) in O(30) time.

    When to Use:
    - Dictionary prefix matching, autocomplete, max XOR pair / subarray XOR queries.

    Time Complexity: O(|S|) per string op, O(B) per integer op.
    Space Complexity: O(total characters) or O(N * B).

    Edge Cases & Notes:
    - Using a flat `vector<Node>` pool is much faster and safer than `new/delete`.

    Related: 08_string_algorithms/aho_corasick.cpp, 04_number_systems_and_bitmask/xor_basis.cpp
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

struct StringTrie {
    struct Node {
        array<int, 26> nxt;
        int pass = 0, end = 0;
        Node() { nxt.fill(-1); }
    };
    vector<Node> nodes{Node{}};

    void insert(const string& s) {
        int u = 0;
        ++nodes[u].pass;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[u].nxt[c] == -1) {
                nodes[u].nxt[c] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            u = nodes[u].nxt[c];
            ++nodes[u].pass;
        }
        ++nodes[u].end;
    }

    int count_prefix(const string& p) const {
        int u = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (nodes[u].nxt[c] == -1) return 0;
            u = nodes[u].nxt[c];
        }
        return nodes[u].pass;
    }
};

struct BinaryTrie {
    static constexpr int B = 30;
    struct Node {
        int nxt[2] = {-1, -1};
        int cnt = 0;
    };
    vector<Node> nodes{Node{}};

    void add(int x, int delta = 1) {
        int u = 0;
        nodes[u].cnt += delta;
        for (int b = B - 1; b >= 0; --b) {
            int bit = (x >> b) & 1;
            if (nodes[u].nxt[bit] == -1) {
                nodes[u].nxt[bit] = static_cast<int>(nodes.size());
                nodes.emplace_back();
            }
            u = nodes[u].nxt[bit];
            nodes[u].cnt += delta;
        }
    }

    int max_xor(int x) const {
        if (nodes[0].cnt == 0) return 0;
        int u = 0, ans = 0;
        for (int b = B - 1; b >= 0; --b) {
            int bit = (x >> b) & 1;
            int want = bit ^ 1;
            if (nodes[u].nxt[want] != -1 && nodes[nodes[u].nxt[want]].cnt > 0) {
                ans |= (1 << b);
                u = nodes[u].nxt[want];
            } else {
                u = nodes[u].nxt[bit];
            }
        }
        return ans;
    }
};

int main() {
    StringTrie st;
    st.insert("apple");
    st.insert("app");
    st.insert("apricot");
    assert(st.count_prefix("ap") == 3);
    assert(st.count_prefix("app") == 2);
    assert(st.count_prefix("b") == 0);

    BinaryTrie bt;
    bt.add(3);
    bt.add(10);
    bt.add(5);
    assert(bt.max_xor(2) == 8);  // 2 ^ 10 = 8
    assert(bt.max_xor(6) == 12); // 6 ^ 10 = 12
    bt.add(10, -1);              // erase 10
    assert(bt.max_xor(6) == 5);  // 6 ^ 3 = 5

    cout << "trie tests passed\n";
    return 0;
}
