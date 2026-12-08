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

struct RandomGen {
    mt19937_64 rng;
    explicit RandomGen(uint64_t seed = 42) : rng(seed) {}

    ll next_ll(ll l, ll r) {
        return uniform_int_distribution<ll>(l, r)(rng);
    }

    vector<ll> rand_array(int n, ll l, ll r) {
        vector<ll> a(n);
        for (int i = 0; i < n; ++i) a[i] = next_ll(l, r);
        return a;
    }

    vector<pair<int, int>> rand_tree(int n) {
        vector<int> perm(n);
        iota(all(perm), 0);
        shuffle(all(perm), rng);
        vector<pair<int, int>> edges;
        edges.reserve(n > 0 ? n - 1 : 0);
        for (int i = 1; i < n; ++i) {
            int p = static_cast<int>(next_ll(0, i - 1));
            edges.emplace_back(perm[p], perm[i]);
        }
        return edges;
    }
};

// Differential test example: fast max subarray sum (Kadane) vs O(N^2) brute force
ll fast_max_subarray(const vector<ll>& a) {
    ll best = 0, cur = 0;
    for (ll x : a) {
        cur = max(0LL, cur + x);
        best = max(best, cur);
    }
    return best;
}

ll brute_max_subarray(const vector<ll>& a) {
    ll best = 0;
    for (size_t l = 0; l < a.size(); ++l) {
        ll s = 0;
        for (size_t r = l; r < a.size(); ++r) {
            s += a[r];
            best = max(best, s);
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

    cout << "random_generator_and_stress_test tests passed\n";
    return 0;
}
