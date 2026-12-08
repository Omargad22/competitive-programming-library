/*
    Algorithm: Suffix Automaton (SAM)

    Description:
    Minimal deterministic finite automaton recognizing all suffixes of a string S
    in O(N) states and O(N) transitions:
    - Count distinct substrings in O(N).
    - Check substring existence in O(|P|).
    - Compute Longest Common Substring of two strings in O(|S| + |T|).

    When to Use:
    - Distinct substrings, substring occurrence counts, LCS of two strings.

    Time Complexity: O(N * log(SIGMA)) or O(N * SIGMA) build.
    Space Complexity: O(N * SIGMA) (at most 2*N - 1 states).

    Edge Cases & Notes:
    - Each state `v` represents end-pos equivalence class of lengths
      `(len[link[v]], len[v]]`; so `len[v] - len[link[v]]` distinct substrings!

    Related: 08_string_algorithms/suffix_array_and_lcp.cpp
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

struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1;
        map<char, int> next;
    };

    vector<State> st;
    int last = 0;

    explicit SuffixAutomaton(int reserve_n = 0) {
        st.reserve(2 * reserve_n + 2);
        st.push_back(State{0, -1, {}});
    }

    void extend(char c) {
        int cur = static_cast<int>(st.size());
        st.push_back(State{st[last].len + 1, 0, {}});
        int p = last;
        while (p != -1 && !st[p].next.count(c)) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = static_cast<int>(st.size());
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    ll count_distinct_substrings() const {
        ll ans = 0;
        for (size_t i = 1; i < st.size(); ++i) {
            ans += st[i].len - st[st[i].link].len;
        }
        return ans;
    }

    int longest_common_substring(const string& t) const {
        int v = 0, l = 0, best = 0;
        for (char c : t) {
            while (v != 0 && !st[v].next.count(c)) {
                v = st[v].link;
                l = st[v].len;
            }
            if (st[v].next.count(c)) {
                v = st[v].next.at(c);
                ++l;
            }
            best = max(best, l);
        }
        return best;
    }
};

int main() {
    string s = "banana";
    SuffixAutomaton sam(static_cast<int>(s.size()));
    for (char c : s) sam.extend(c);

    assert(sam.count_distinct_substrings() == 15);
    assert(sam.longest_common_substring("ananas") == 5); // "anana"

    cout << "suffix_automaton tests passed\n";
    return 0;
}
