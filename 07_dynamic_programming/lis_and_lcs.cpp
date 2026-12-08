/*
    Algorithm: LIS (O(N log N) with Reconstruction), LCS, Edit Distance, Longest Common Substring

    Description:
    1. Longest Increasing Subsequence (LIS) in O(N log N) using patience sorting +
       parent pointers to reconstruct the actual subsequence.
    2. Longest Common Subsequence (LCS) in O(N * M).
    3. Levenshtein Edit Distance in O(N * M).
    4. Longest Common Substring in O(N * M).

    When to Use:
    - Sequence alignment, diffing, order-preserving subsequences.

    Time Complexity: O(N log N) for LIS; O(N * M) for LCS / Edit Distance / LCSubstring.
    Space Complexity: O(N) for LIS; O(M) or O(N * M) for 2-string DPs.

    Edge Cases & Notes:
    - For strictly increasing LIS, use `std::lower_bound`.
    - For non-decreasing (weakly increasing) LNDS, use `std::upper_bound`.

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

vector<int> lis_reconstruct(const vector<int>& a) {
    int n = static_cast<int>(a.size());
    if (n == 0) return {};
    vector<int> tails_val, tails_idx, parent(n, -1);
    for (int i = 0; i < n; ++i) {
        auto it = lower_bound(all(tails_val), a[i]);
        int pos = static_cast<int>(it - tails_val.begin());
        if (it == tails_val.end()) {
            tails_val.push_back(a[i]);
            tails_idx.push_back(i);
        } else {
            *it = a[i];
            tails_idx[pos] = i;
        }
        if (pos > 0) parent[i] = tails_idx[pos - 1];
    }
    vector<int> res;
    for (int cur = tails_idx.back(); cur != -1; cur = parent[cur]) {
        res.push_back(a[cur]);
    }
    reverse(all(res));
    return res;
}

int lcs_length(const string& a, const string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    vector<int> dp(m + 1, 0), ndp(m + 1, 0);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) ndp[j] = dp[j - 1] + 1;
            else ndp[j] = max(dp[j], ndp[j - 1]);
        }
        swap(dp, ndp);
    }
    return dp[m];
}

int edit_distance(const string& a, const string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    vector<int> dp(m + 1), ndp(m + 1);
    for (int j = 0; j <= m; ++j) dp[j] = j;
    for (int i = 1; i <= n; ++i) {
        ndp[0] = i;
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) ndp[j] = dp[j - 1];
            else ndp[j] = 1 + min({dp[j], ndp[j - 1], dp[j - 1]});
        }
        swap(dp, ndp);
    }
    return dp[m];
}

int longest_common_substring(const string& a, const string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    vector<int> dp(m + 1, 0);
    int best = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = m; j >= 1; --j) {
            if (a[i - 1] == b[j - 1]) {
                dp[j] = dp[j - 1] + 1;
                best = max(best, dp[j]);
            } else {
                dp[j] = 0;
            }
        }
    }
    return best;
}

int main() {
    auto seq = lis_reconstruct({10, 9, 2, 5, 3, 7, 101, 18});
    assert(seq.size() == 4);
    for (size_t i = 1; i < seq.size(); ++i) assert(seq[i - 1] < seq[i]);

    assert(lcs_length("abcde", "ace") == 3);
    assert(edit_distance("kitten", "sitting") == 3);
    assert(longest_common_substring("abcdef", "zcdemf") == 3); // "cde"

    cout << "lis_and_lcs tests passed\n";
    return 0;
}
