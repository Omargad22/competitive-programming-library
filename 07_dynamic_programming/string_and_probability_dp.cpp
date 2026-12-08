/*
    Algorithm: DP on Strings & DP with Probability

    Description:
    1. DP on Strings: Longest Palindromic Subsequence (O(N^2)).
    2. DP with Probability: Expected number of coin flips to get K consecutive heads,
       and probability of getting >= K heads in N biased coin flips.

    When to Use:
    - Palindrome subsequence/partitioning, Markov chain DP without cycles.

    Time Complexity: O(N^2) for LPS and N-coin probability DP.
    Space Complexity: O(N^2) / O(N).

    Edge Cases & Notes:
    - For probability DP with cycles (e.g. random walk on graph), use Gaussian
      Elimination instead of simple topological DP.

    Related: 03_mathematics/probability_and_expected_value.cpp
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

int longest_palindromic_subseq(const string& s) {
    int n = static_cast<int>(s.size());
    if (n == 0) return 0;
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = n - 1; i >= 0; --i) {
        dp[i][i] = 1;
        for (int j = i + 1; j < n; ++j) {
            if (s[i] == s[j]) dp[i][j] = dp[i + 1][j - 1] + 2;
            else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    return dp[0][n - 1];
}

// Probability of getting >= k heads in n independent flips with head prob p
double prob_at_least_k_heads(int n, int k, double p) {
    vector<double> dp(n + 1, 0.0);
    dp[0] = 1.0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j >= 0; --j) {
            dp[j] = dp[j] * (1.0 - p) + (j > 0 ? dp[j - 1] * p : 0.0);
        }
    }
    double ans = 0.0;
    for (int j = k; j <= n; ++j) ans += dp[j];
    return ans;
}

int main() {
    assert(longest_palindromic_subseq("bbbab") == 4); // "bbbb"
    assert(abs(prob_at_least_k_heads(2, 1, 0.5) - 0.75) < 1e-9);

    cout << "string_and_probability_dp tests passed\n";
    return 0;
}
