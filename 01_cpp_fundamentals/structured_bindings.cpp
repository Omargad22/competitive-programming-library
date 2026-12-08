/*
    Topic: Structured Bindings

    Description:
    C++17 structured bindings (`auto [a, b] = ...`) for unpacking pairs, tuples,
    arrays, and simple structs, especially in range-based for loops over maps/edges.

    When to Use:
    - Iterating over `std::map` / `std::unordered_map` (`for (auto& [k, v] : mp)`).
    - Iterating over edge lists (`for (auto [u, v, w] : edges)`).
    - Unpacking `std::set::insert` result (`auto [it, inserted] = s.insert(x)`).

    Time Complexity: O(1) binding (zero copy with `auto&` or `const auto&`).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - In C++17, structured bindings cannot be captured directly in lambdas (`[&]` works
      in C++20, but in C++17 `[a = a]` is needed if capturing a bound variable).
    - Use `const auto& [k, v]` when reading large values to avoid copies.

    Related: 01_cpp_fundamentals/pair_and_tuple.cpp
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

struct Edge {
    int u, v;
    ll w;
};

int main() {
    map<string, int> freq = {{"apple", 3}, {"banana", 2}};
    int sum = 0;
    for (const auto& [key, val] : freq) {
        (void)key;
        sum += val;
    }
    assert(sum == 5);

    set<int> s;
    auto [it1, ok1] = s.insert(10);
    auto [it2, ok2] = s.insert(10);
    assert(ok1 && !ok2 && *it1 == 10);

    vector<Edge> edges = {{0, 1, 5}, {1, 2, 7}};
    ll total_w = 0;
    for (const auto& [u, v, w] : edges) {
        total_w += w + (u - u) + (v - v);
    }
    assert(total_w == 12);

    cout << "structured_bindings tests passed\n";
    return 0;
}
