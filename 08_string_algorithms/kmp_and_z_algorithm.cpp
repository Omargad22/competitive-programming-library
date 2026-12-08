/*
    Algorithm: Prefix Function (KMP) & Z-Algorithm

    Description:
    1. Prefix Function `pi[i]`: length of the longest proper prefix of `s[0..i]`
       that is also a suffix of `s[0..i]`.
    2. Z-Algorithm `z[i]`: length of the longest common prefix between `s` and `s[i..]`.
    Both run in O(N) and solve exact pattern matching (`pattern + "#" + text`).

    When to Use:
    - Exact string matching, finding string periods (`n - pi[n-1]` if `n % (n - pi[n-1]) == 0`),
      prefix/suffix border analysis.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Choose separator `#` not appearing in pattern or text (or use `pi` automaton).
    - `z[0]` is 0 by convention here (sometimes N).

    Related: 08_string_algorithms/aho_corasick.cpp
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

vector<int> prefix_function(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

vector<int> z_algorithm(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

vector<int> kmp_find_all(const string& text, const string& pat) {
    if (pat.empty()) return {};
    auto pi = prefix_function(pat);
    vector<int> occ;
    int j = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) ++j;
        if (j == static_cast<int>(pat.size())) {
            occ.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return occ;
}

int main() {
    assert((prefix_function("aabaaab") == vector<int>{0, 1, 0, 1, 2, 2, 3}));
    assert((z_algorithm("abacaba") == vector<int>{0, 0, 1, 0, 3, 0, 1}));
    assert((kmp_find_all("ababcabcabababd", "ababd") == vector<int>{10}));
    assert((kmp_find_all("aaaaa", "aa") == vector<int>{0, 1, 2, 3}));

    cout << "kmp_and_z_algorithm tests passed\n";
    return 0;
}
