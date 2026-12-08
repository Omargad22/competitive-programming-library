/*
    Topic: Structs and Classes

    Description:
    Lightweight POD-like structs for competitive programming: aggregate initialization,
    member initializers, and methods without unnecessary OOP boilerplate.

    When to Use:
    - Representing edges, events, intervals, 2D points, or Segment Tree nodes.

    Time Complexity: O(1) construction/access.
    Space Complexity: Sum of member sizes (+ alignment padding).

    Edge Cases & Notes:
    - Order members from largest alignment to smallest (e.g., long long before int/bool)
      to minimize struct padding when storing millions of elements.

    Related: 01_cpp_fundamentals/operator_overloading.cpp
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
    ll w;
    int u;
    int v;

    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

struct Interval {
    int l = 0;
    int r = 0;
    int id = -1;

    int length() const { return r - l + 1; }
    bool contains(int x) const { return l <= x && x <= r; }
};

int main() {
    vector<Edge> edges = {{10, 0, 1}, {3, 1, 2}, {7, 0, 2}};
    sort(all(edges));
    assert(edges[0].w == 3 && edges[1].w == 7 && edges[2].w == 10);

    Interval iv{2, 8, 0};
    assert(iv.length() == 7);
    assert(iv.contains(5) && !iv.contains(9));

    cout << "structs_and_classes tests passed\n";
    return 0;
}
