/*
    Topic: Pair and Tuple

    Description:
    Using std::pair and std::tuple for multi-value returns, lexicographical sorting,
    std::tie unpacking, and std::make_tuple / CTAD in C++17.

    When to Use:
    - Returning multiple values from functions (e.g. Extended GCD, Dijkstra states).
    - Quick lexicographical sorting without defining a custom struct.

    Time Complexity: O(K) for K-element tuple comparison/copy.
    Space Complexity: Sum of element sizes.

    Edge Cases & Notes:
    - std::tie(a, b) = p; creates a tuple of lvalue references; std::ignore skips fields.
    - Note that std::pair and std::tuple have no built-in std::hash in C++17;
      for unordered_map, use a custom hash or encode into uint64_t.

    Related: 01_cpp_fundamentals/structured_bindings.cpp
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

tuple<int, int, ll> min_max_sum(const vector<int>& a) {
    int mn = a[0], mx = a[0];
    ll s = 0;
    for (int x : a) {
        mn = min(mn, x);
        mx = max(mx, x);
        s += x;
    }
    return {mn, mx, s};
}

int main() {
    pair<int, int> p1 = {2, 5};
    pair<int, int> p2 = {2, 3};
    assert(p2 < p1); // Lexicographical

    int mn, mx;
    ll total;
    tie(mn, mx, total) = min_max_sum({5, 1, 9, 3});
    assert(mn == 1 && mx == 9 && total == 18);

    // tie for multi-key comparison
    int a1 = 1, b1 = 5, c1 = 2;
    int a2 = 1, b2 = 5, c2 = 3;
    assert(tie(a1, b1, c1) < tie(a2, b2, c2));

    cout << "pair_and_tuple tests passed\n";
    return 0;
}
