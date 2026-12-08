/*
    Algorithm: Basic DP & Fibonacci DP (Memoization vs Tabulation & Rolling Array)

    Description:
    Demonstrates top-down memoization, bottom-up tabulation, and O(1) space
    rolling-array optimization on Fibonacci / Climbing Stairs / House Robber.

    When to Use:
    - Linear 1D recurrence DP where state `i` depends only on `i-1, ..., i-k`.

    Time Complexity: O(N)
    Space Complexity: O(1) with rolling variables, O(N) with table.

    Edge Cases & Notes:
    - Handle N = 0 and N = 1 base cases explicitly.

    Related: 03_mathematics/fast_fibonacci.cpp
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

ll fib_dp(int n) {
    if (n <= 1) return n;
    ll prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        ll cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// Max sum of non-adjacent elements
ll house_robber(const vector<ll>& a) {
    ll take = 0, skip = 0;
    for (ll x : a) {
        ll ntake = skip + x;
        ll nskip = max(skip, take);
        take = ntake;
        skip = nskip;
    }
    return max(take, skip);
}

int main() {
    assert(fib_dp(0) == 0 && fib_dp(1) == 1 && fib_dp(10) == 55);
    assert(house_robber({2, 7, 9, 3, 1}) == 12); // 2 + 9 + 1

    cout << "basic_and_fibonacci_dp tests passed\n";
    return 0;
}
