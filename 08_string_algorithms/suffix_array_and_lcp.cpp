/*
    Algorithm: Suffix Array (O(N log N)) & Kasai's LCP Array (O(N))

    Description:
    Builds the Suffix Array `sa[0..n-1]` (sorted suffixes of `s`) in O(N log N)
    via prefix-doubling + counting sort, and Kasai's LCP array `lcp[i] = LCP(sa[i], sa[i+1])`
    in O(N) time.

    When to Use:
    - Counting distinct substrings: `N*(N+1)/2 - sum(lcp)`.
    - Longest repeated substring, pattern matching via binary search on `sa`.

    Time Complexity: O(N log N) for SA, O(N) for LCP.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Appends a sentinel `char(0)` internally during SA construction, then strips it
      so `sa` has size `N` for the original string `s`.
    - Handle `n == 0` and `n == 1` cleanly.

    Related: 08_string_algorithms/suffix_automaton.cpp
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

vector<int> build_suffix_array(const string& s) {
    string t = s + '\0';
    int n = static_cast<int>(t.size());
    const int ALPH = 256;
    vector<int> p(n), c(n), cnt(max(ALPH, n), 0);

    for (int i = 0; i < n; ++i) ++cnt[static_cast<unsigned char>(t[i])];
    for (int i = 1; i < ALPH; ++i) cnt[i] += cnt[i - 1];
    for (int i = 0; i < n; ++i) p[--cnt[static_cast<unsigned char>(t[i])]] = i;

    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (t[p[i]] != t[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }

    vector<int> pn(n), cn(n);
    for (int h = 0; (1 << h) < n; ++h) {
        for (int i = 0; i < n; ++i) {
            pn[i] = p[i] - (1 << h);
            if (pn[i] < 0) pn[i] += n;
        }
        fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; ++i) ++cnt[c[pn[i]]];
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) p[--cnt[c[pn[i]]]] = pn[i];

        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; ++i) {
            pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << h)) % n]};
            pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % n]};
            if (cur != prev) ++classes;
            cn[p[i]] = classes - 1;
        }
        swap(c, cn);
        if (classes == n) break;
    }
    p.erase(p.begin()); // remove sentinel suffix
    return p;
}

// lcp[i] = LCP(s[sa[i]..], s[sa[i+1]..]), size n - 1
vector<int> build_lcp(const string& s, const vector<int>& sa) {
    int n = static_cast<int>(s.size());
    if (n <= 1) return {};
    vector<int> rnk(n), lcp(n - 1, 0);
    for (int i = 0; i < n; ++i) rnk[sa[i]] = i;
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (rnk[i] == n - 1) { k = 0; continue; }
        int j = sa[rnk[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        lcp[rnk[i]] = k;
        if (k > 0) --k;
    }
    return lcp;
}

int main() {
    string s = "banana";
    auto sa = build_suffix_array(s);
    // Suffixes of "banana": 5:"a", 3:"ana", 1:"anana", 0:"banana", 4:"na", 2:"nana"
    assert((sa == vector<int>{5, 3, 1, 0, 4, 2}));
    auto lcp = build_lcp(s, sa);
    assert((lcp == vector<int>{1, 3, 0, 0, 2}));

    ll distinct = 1LL * s.size() * (s.size() + 1) / 2;
    for (int x : lcp) distinct -= x;
    assert(distinct == 15);

    cout << "suffix_array_and_lcp tests passed\n";
    return 0;
}
