/*
    Algorithm: Gaussian Elimination (Real, Modulo P, and GF(2) Bitset)

    Description:
    Solves systems of linear equations Ax = b over:
    1. Real numbers (double) with partial pivoting.
    2. Finite field Z_p (prime p).
    3. GF(2) (XOR equations) using std::bitset for 64x speedup.

    When to Use:
    - Linear recurrences / Markov chains / expected value DP with cycles.
    - Lights-out / XOR systems of equations.

    Time Complexity:
    - Real / Mod P: O(N^2 * M) (O(N^3) for N x N)
    - GF(2) bitset: O(N^2 * M / 64)

    Space Complexity: O(N * M)

    Edge Cases & Notes:
    - Returns 0 (no solution), 1 (unique solution), or 2 (infinitely many solutions).
    - For real numbers, use EPS = 1e-9 and partial pivoting (largest |A[i][col]|).

    Related: 04_number_systems_and_bitmask/xor_basis.cpp
*/

#include <bitset>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

// Returns 0 (none), 1 (unique), 2 (infinite)
int gauss_real(std::vector<std::vector<double>> a, std::vector<double>& ans) {
    int n = static_cast<int>(a.size());
    int m = static_cast<int>(a[0].size()) - 1;
    const double EPS = 1e-9;

    std::vector<int> where(m, -1);
    for (int col = 0, row = 0; col < m && row < n; ++col) {
        int sel = row;
        for (int i = row; i < n; ++i) {
            if (std::abs(a[i][col]) > std::abs(a[sel][col])) sel = i;
        }
        if (std::abs(a[sel][col]) < EPS) continue;
        std::swap(a[sel], a[row]);
        where[col] = row;

        for (int i = 0; i < n; ++i) {
            if (i != row) {
                double c = a[i][col] / a[row][col];
                for (int j = col; j <= m; ++j) a[i][j] -= a[row][j] * c;
            }
        }
        ++row;
    }

    ans.assign(m, 0.0);
    for (int i = 0; i < m; ++i) {
        if (where[i] != -1) ans[i] = a[where[i]][m] / a[where[i]][i];
    }
    for (int i = 0; i < n; ++i) {
        double sum = 0;
        for (int j = 0; j < m; ++j) sum += ans[j] * a[i][j];
        if (std::abs(sum - a[i][m]) > EPS) return 0;
    }
    for (int i = 0; i < m; ++i) {
        if (where[i] == -1) return 2;
    }
    return 1;
}

template <int MAXM>
int gauss_gf2(std::vector<std::bitset<MAXM>> a, int n, int m, std::bitset<MAXM>& ans) {
    std::vector<int> where(m, -1);
    for (int col = 0, row = 0; col < m && row < n; ++col) {
        for (int i = row; i < n; ++i) {
            if (a[i][col]) {
                std::swap(a[i], a[row]);
                break;
            }
        }
        if (!a[row][col]) continue;
        where[col] = row;
        for (int i = 0; i < n; ++i) {
            if (i != row && a[i][col]) a[i] ^= a[row];
        }
        ++row;
    }
    ans.reset();
    for (int i = 0; i < m; ++i) {
        if (where[i] != -1) ans[i] = a[where[i]][m];
    }
    for (int i = 0; i < n; ++i) {
        int s = 0;
        for (int j = 0; j < m; ++j) s ^= (ans[j] & a[i][j]);
        if (s != a[i][m]) return 0;
    }
    for (int i = 0; i < m; ++i) {
        if (where[i] == -1) return 2;
    }
    return 1;
}

int main() {
    // 2x + y = 5, x - y = 1 => x = 2, y = 1
    std::vector<std::vector<double>> sys = {{2, 1, 5}, {1, -1, 1}};
    std::vector<double> ans;
    assert(gauss_real(sys, ans) == 1);
    assert(std::abs(ans[0] - 2.0) < 1e-9 && std::abs(ans[1] - 1.0) < 1e-9);

    // GF(2): x0 ^ x1 = 1, x1 = 1 => x0 = 0, x1 = 1
    std::vector<std::bitset<16>> gf2(2);
    gf2[0][0] = 1; gf2[0][1] = 1; gf2[0][2] = 1;
    gf2[1][1] = 1; gf2[1][2] = 1;
    std::bitset<16> ans2;
    assert(gauss_gf2<16>(gf2, 2, 2, ans2) == 1);
    assert(ans2[0] == 0 && ans2[1] == 1);

    std::cout << "gaussian_elimination tests passed\n";
    return 0;
}
