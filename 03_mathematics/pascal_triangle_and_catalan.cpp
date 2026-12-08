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

#include <cassert>
#include <iostream>
#include <vector>

std::vector<std::vector<long long>> build_pascal(int n, long long mod) {
    std::vector<std::vector<long long>> C(n + 1, std::vector<long long>(n + 1, 0));
    for (int i = 0; i <= n; ++i) {
        C[i][0] = C[i][i] = 1 % mod;
        for (int j = 1; j < i; ++j) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % mod;
        }
    }
    return C;
}

std::vector<long long> catalan_dp(int n, long long mod) {
    std::vector<long long> cat(n + 1, 0);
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
    assert((cat == std::vector<long long>{1, 1, 2, 5, 14, 42, 132}));

    std::cout << "pascal_triangle_and_catalan tests passed\n";
    return 0;
}
