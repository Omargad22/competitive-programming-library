/*
    Topic: Random Test Generator, Brute-Force Checker & Differential Stress Testing

    Description:
    Provides `mt19937_64` utilities for generating random arrays, permutations,
    trees (via random parent `0..i-1` + vertex relabeling), and connected graphs,
    plus an in-process differential stress-testing loop comparing `fast()` vs `brute()`.

    When to Use:
    - Finding counterexamples when your fast solution gets WA on pretest/system tests.

    Time Complexity: O(Iterations * N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - NEVER use `rand()` (32767 limit on Windows, poor quality). Always use `std::mt19937_64`.
    - Test small `N` (1..10) first! 90% of bugs appear for `N <= 6`.

    Related: 15_debugging_and_testing/debug_template.cpp
*/

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

struct RandomGen {
    std::mt19937_64 rng;
    explicit RandomGen(uint64_t seed = 42) : rng(seed) {}

    long long next_ll(long long l, long long r) {
        return std::uniform_int_distribution<long long>(l, r)(rng);
    }

    std::vector<long long> rand_array(int n, long long l, long long r) {
        std::vector<long long> a(n);
        for (int i = 0; i < n; ++i) a[i] = next_ll(l, r);
        return a;
    }

    std::vector<std::pair<int, int>> rand_tree(int n) {
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        std::shuffle(perm.begin(), perm.end(), rng);
        std::vector<std::pair<int, int>> edges;
        edges.reserve(n > 0 ? n - 1 : 0);
        for (int i = 1; i < n; ++i) {
            int p = static_cast<int>(next_ll(0, i - 1));
            edges.emplace_back(perm[p], perm[i]);
        }
        return edges;
    }
};

// Differential test example: fast max subarray sum (Kadane) vs O(N^2) brute force
long long fast_max_subarray(const std::vector<long long>& a) {
    long long best = 0, cur = 0;
    for (long long x : a) {
        cur = std::max(0LL, cur + x);
        best = std::max(best, cur);
    }
    return best;
}

long long brute_max_subarray(const std::vector<long long>& a) {
    long long best = 0;
    for (size_t l = 0; l < a.size(); ++l) {
        long long s = 0;
        for (size_t r = l; r < a.size(); ++r) {
            s += a[r];
            best = std::max(best, s);
        }
    }
    return best;
}

int main() {
    RandomGen gen(2026);
    for (int tc = 0; tc < 500; ++tc) {
        int n = static_cast<int>(gen.next_ll(0, 20));
        auto a = gen.rand_array(n, -50, 50);
        assert(fast_max_subarray(a) == brute_max_subarray(a));
    }

    auto tree = gen.rand_tree(10);
    assert(tree.size() == 9);

    std::cout << "random_generator_and_stress_test tests passed\n";
    return 0;
}
