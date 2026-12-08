/*
    Topic: XOR Tricks

    Description:
    Useful XOR properties in competitive programming:
    - xor_1_to_n(n): computes 1 ^ 2 ^ ... ^ n in O(1).
    - Range XOR [L, R]: xor_1_to_n(R) ^ xor_1_to_n(L - 1).
    - Finding the two unique elements when every other element appears twice.

    When to Use:
    - Bitwise parity problems, Nim game, O(1) space duplicate/missing element problems.

    Time Complexity: O(1) for xor_1_to_n, O(N) for two_uniques.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - xor_1_to_n(0) = 0; pattern repeats every 4: n, 1, n+1, 0.

    Related: 04_number_systems_and_bitmask/xor_basis.cpp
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

ll xor_1_to_n(ll n) {
    if (n < 0) return 0;
    switch (n & 3) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

pair<int, int> find_two_unique(const vector<int>& a) {
    int xr = 0;
    for (int x : a) xr ^= x;
    int low_bit = xr & -xr;
    int u = 0, v = 0;
    for (int x : a) {
        if (x & low_bit) u ^= x;
        else v ^= x;
    }
    if (u > v) swap(u, v);
    return {u, v};
}

int main() {
    ll acc = 0;
    for (int i = 0; i <= 50; ++i) {
        acc ^= i;
        assert(xor_1_to_n(i) == acc);
    }

    auto [u, v] = find_two_unique({4, 1, 2, 1, 2, 9});
    assert(u == 4 && v == 9);

    cout << "xor_tricks tests passed\n";
    return 0;
}
