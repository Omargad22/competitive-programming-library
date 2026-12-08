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

#include <cassert>
#include <iostream>
#include <vector>

struct Matrix {
    int n;
    long long mod;
    std::vector<std::vector<long long>> a;

    Matrix(int n_, long long mod_, bool ident = false)
        : n(n_), mod(mod_), a(n_, std::vector<long long>(n_, 0)) {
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

    Matrix pow(long long e) const {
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
    const long long MOD = 1000000007LL;
    Matrix T(2, MOD);
    T.a = {{1, 1}, {1, 0}};
    Matrix P = T.pow(10);
    // F(10) = 55, F(11) = 89
    assert(P.a[0][1] == 55);
    assert(P.a[0][0] == 89);

    std::cout << "matrix_exponentiation tests passed\n";
    return 0;
}
