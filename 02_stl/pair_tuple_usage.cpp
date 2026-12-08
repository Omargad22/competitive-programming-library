/*
    Topic: Pair and Tuple in STL

    Description:
    Using std::pair and std::tuple inside STL containers (vectors, priority queues,
    sets) and algorithms (minmax, lexicographical sorting).

    When to Use:
    - Storing `(dist, vertex)` in Dijkstra or `(l, r, id)` in offline queries.

    Time Complexity: O(1) construction/access.
    Space Complexity: O(1) per element.

    Edge Cases & Notes:
    - `std::minmax({a, b, c})` returns `pair<T, T>` in O(N).
    - Prefer `emplace_back(x, y)` over `push_back(make_pair(x, y))`.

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

int main() {
    vector<tuple<int, int, int>> queries;
    queries.emplace_back(2, 5, 0);
    queries.emplace_back(1, 10, 1);
    queries.emplace_back(1, 3, 2);

    sort(all(queries));
    auto [l0, r0, id0] = queries[0];
    assert(l0 == 1 && r0 == 3 && id0 == 2);

    auto [mn, mx] = minmax({5, 1, 9, 3});
    assert(mn == 1 && mx == 9);

    cout << "pair_tuple_usage tests passed\n";
    return 0;
}
