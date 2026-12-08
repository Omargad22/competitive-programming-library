/*
    Algorithm: Matrix Exponentiation

    Description:
    Computes A^k mod M for an N x N square matrix in O(N^3 log k) time.

    When to Use:
    - Linear recurrences with N <= 10^18 (Fibonacci, Tribonacci, DP transitions).
    - Counting paths of exact length K in a small graph (adjacency matrix^K).

    Time Complexity: O(N^3 log K)
    Space Complexity: O(N^2)

    Edge Cases & Notes:
    - A^0 = Identity matrix I.
    - Keep inner loop order (i, k, j) for cache locality and skip zero A[i][k].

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

struct Matrix {
    int n;
    ll mod;
    vector<vector<ll>> a;

    Matrix(int n_, ll mod_, bool ident = false)
        : n(n_), mod(mod_), a(n_, vector<ll>(n_, 0)) {
        if (ident) {
            for (int i = 0; i < n; ++i) a[i][i] = 1 % mod;
        }
    }

    Matrix operator*(const Matrix& o) const {
        assert(n == o.n && mod == o.mod);
        Matrix res(n, mod);
        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < n; ++k) {
                if (a[i][k] == 0) continue;
                for (int j = 0; j < n; ++j) {
                    res.a[i][j] = (res.a[i][j] + a[i][k] * o.a[k][j]) % mod;
                }
            }
        }
        return res;
    }

    Matrix pow(ll e) const {
        Matrix res(n, mod, true), base(*this);
        while (e > 0) {
            if (e & 1) res = res * base;
            base = base * base;
            e >>= 1;
        }
        return res;
    }
};

int main() {
    const ll MOD = 1000000007LL;
    Matrix T(2, MOD);
    T.a = {{1, 1}, {1, 0}};
    Matrix P = T.pow(10);
    // F(10) = 55, F(11) = 89
    assert(P.a[0][1] == 55);
    assert(P.a[0][0] == 89);

    cout << "matrix_exponentiation tests passed\n";
    return 0;
}
