/*
    Algorithm: Pascal's Triangle & Catalan Numbers

    Description:
    1. Pascal's Triangle: Computes C(n, r) % M for ANY modulus M (even composite)
       in O(N^2) time without modular inverses.
    2. Catalan Numbers: C_n = C(2n, n) / (n + 1), counting valid bracket sequences,
       binary trees, and triangulations.

    When to Use:
    - N <= 5000 and modulus M is not prime (or small N).
    - Balanced parentheses, Dyck paths, BST structures -> Catalan numbers.

    Time Complexity: O(N^2) for Pascal's triangle, O(N) for Catalan (with Comb).
    Space Complexity: O(N^2) for Pascal's triangle, O(N) for Catalan.

    Edge Cases & Notes:
    - C_0 = 1, C_1 = 1, C_2 = 2, C_3 = 5, C_4 = 14, C_5 = 42.

    Related: 03_mathematics/combinatorics_ncr_npr.cpp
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

vector<vector<ll>> build_pascal(int n, ll mod) {
    vector<vector<ll>> C(n + 1, vector<ll>(n + 1, 0));
    for (int i = 0; i <= n; ++i) {
        C[i][0] = C[i][i] = 1 % mod;
        for (int j = 1; j < i; ++j) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % mod;
        }
    }
    return C;
}

vector<ll> catalan_dp(int n, ll mod) {
    vector<ll> cat(n + 1, 0);
    cat[0] = 1 % mod;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            cat[i] = (cat[i] + cat[j] * cat[i - 1 - j]) % mod;
        }
    }
    return cat;
}

int main() {
    auto C = build_pascal(10, 12); // composite mod 12
    assert(C[10][3] == (120 % 12));
    assert(C[6][2] == (15 % 12));

    auto cat = catalan_dp(6, 1000000007LL);
    assert((cat == vector<ll>{1, 1, 2, 5, 14, 42, 132}));

    cout << "pascal_triangle_and_catalan tests passed\n";
    return 0;
}
