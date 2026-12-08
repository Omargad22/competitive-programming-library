/*
    Algorithm: Randomized Algorithms (Freivalds' Matrix Check) & Sqrt Tricks (Heavy/Light)

    Description:
    1. Freivalds' Algorithm: Verifies whether A * B == C for N x N matrices in
       O(k * N^2) time with error probability <= 2^(-k) (no O(N^3) needed!).
    2. Heavy-Light Sqrt Trick (Triangle Counting / Degree Splitting): Splits vertices
       into Light (deg <= B) and Heavy (deg > B) so total work is O(E sqrt(E)).

    When to Use:
    - Checking matrix product A * B == C -> Freivalds' algorithm.
    - Graph queries with degree-based work -> Heavy-Light Sqrt splitting.

    Time Complexity: O(k * N^2) for Freivalds; O(E * sqrt(E)) for triangle counting.
    Space Complexity: O(N) / O(V + E).

    Edge Cases & Notes:
    - Orient undirected edges from lower degree to higher degree (break ties by id)
      so EVERY vertex has out-degree <= sqrt(2 * E), giving O(E sqrt(E)) triangles!

    Related: 03_mathematics/matrix_exponentiation.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

bool freivalds_check(const std::vector<std::vector<long long>>& A,
                     const std::vector<std::vector<long long>>& B,
                     const std::vector<std::vector<long long>>& C,
                     long long mod, int rounds = 20) {
    int n = static_cast<int>(A.size());
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> bit(0, 1);

    auto mul_vec = [&](const std::vector<std::vector<long long>>& M,
                       const std::vector<long long>& v) {
        std::vector<long long> res(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                res[i] = (res[i] + M[i][j] * v[j]) % mod;
            }
        }
        return res;
    };

    for (int r = 0; r < rounds; ++r) {
        std::vector<long long> x(n);
        for (int i = 0; i < n; ++i) x[i] = bit(rng);
        auto abx = mul_vec(A, mul_vec(B, x));
        auto cx = mul_vec(C, x);
        if (abx != cx) return false;
    }
    return true;
}

long long count_triangles(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<int> deg(n, 0);
    for (auto [u, v] : edges) { ++deg[u]; ++deg[v]; }
    std::vector<std::vector<int>> dag(n);
    for (auto [u, v] : edges) {
        if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) dag[u].push_back(v);
        else dag[v].push_back(u);
    }
    std::vector<int> mark(n, -1);
    long long triangles = 0;
    for (int u = 0; u < n; ++u) {
        for (int v : dag[u]) mark[v] = u;
        for (int v : dag[u]) {
            for (int w : dag[v]) {
                if (mark[w] == u) ++triangles;
            }
        }
    }
    return triangles;
}

int main() {
    const long long MOD = 1000000007LL;
    std::vector<std::vector<long long>> A = {{1, 2}, {3, 4}};
    std::vector<std::vector<long long>> B = {{5, 6}, {7, 8}};
    std::vector<std::vector<long long>> C = {{19, 22}, {43, 50}};
    assert(freivalds_check(A, B, C, MOD));
    C[0][0] = 20;
    assert(!freivalds_check(A, B, C, MOD));

    // K4 has 4 triangles
    std::vector<std::pair<int, int>> k4 = {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};
    assert(count_triangles(4, k4) == 4);

    std::cout << "randomized_and_sqrt_tricks tests passed\n";
    return 0;
}
