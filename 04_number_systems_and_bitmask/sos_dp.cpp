/*
    Algorithm: Sum Over Subsets (SOS) DP

    Description:
    Given an array F[0 .. 2^N - 1], computes:
      1. Subsets sum:  G[mask] = sum_{sub subseteq mask} F[sub]
      2. Supersets sum: H[mask] = sum_{mask subseteq sup} F[sup]
    in O(N * 2^N) time instead of O(3^N).

    When to Use:
    - Bitwise AND / OR convolution, counting pairs with (a[i] & a[j]) == 0,
      or DP over subsets for N <= 22.

    Time Complexity: O(N * 2^N)
    Space Complexity: O(2^N)

    Edge Cases & Notes:
    - Outer loop over bit `i` from 0 to N - 1, inner loop over `mask` from 0 to (1<<N)-1.
    - Note that SOS DP is just the Zeta transform on the subset lattice; reversing the
      sign (`-=`) gives the Mobius transform (inverse SOS DP).

    Related: 04_number_systems_and_bitmask/submask_and_supermask_enumeration.cpp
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

vector<ll> sos_subsets(int n, vector<ll> f) {
    int lim = 1 << n;
    for (int i = 0; i < n; ++i) {
        for (int mask = 0; mask < lim; ++mask) {
            if (mask & (1 << i)) {
                f[mask] += f[mask ^ (1 << i)];
            }
        }
    }
    return f;
}

vector<ll> sos_supersets(int n, vector<ll> f) {
    int lim = 1 << n;
    for (int i = 0; i < n; ++i) {
        for (int mask = 0; mask < lim; ++mask) {
            if (!(mask & (1 << i))) {
                f[mask] += f[mask | (1 << i)];
            }
        }
    }
    return f;
}

int main() {
    int n = 4;
    vector<ll> f(1 << n);
    for (int i = 0; i < (1 << n); ++i) f[i] = i + 1;

    auto sub_sum = sos_subsets(n, f);
    auto sup_sum = sos_supersets(n, f);

    for (int mask = 0; mask < (1 << n); ++mask) {
        ll b_sub = 0, b_sup = 0;
        for (int x = 0; x < (1 << n); ++x) {
            if ((x & mask) == x) b_sub += f[x];
            if ((x & mask) == mask) b_sup += f[x];
        }
        assert(sub_sum[mask] == b_sub);
        assert(sup_sum[mask] == b_sup);
    }

    cout << "sos_dp tests passed\n";
    return 0;
}
