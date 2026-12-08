/*
    Algorithm: Convex Hull (Andrew's Monotonic Chain)

    Description:
    Computes the 2D Convex Hull of N points in O(N log N) time using Andrew's
    Monotonic Chain (sort by x, then y; build lower and upper hulls).

    When to Use:
    - Convex hull, diameter of point set (with Rotating Calipers), minimum enclosing rectangle.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Deduplicate identical points first.
    - Use `<= 0` in cross-product check to exclude collinear boundary points
      (change to `< 0` if collinear points on edges should be kept).
    - Handle `n <= 1` cleanly.

    Related: 11_computational_geometry/closest_pair_and_rotating_calipers.cpp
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

struct Point {
    ll x, y;
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    ll cross(const Point& o) const { return x * o.y - y * o.x; }
    bool operator<(const Point& o) const { return x != o.x ? x < o.x : y < o.y; }
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

vector<Point> convex_hull(vector<Point> pts) {
    sort(all(pts));
    pts.erase(unique(all(pts)), pts.end());
    int n = static_cast<int>(pts.size());
    if (n <= 2) return pts;

    vector<Point> hull;
    for (int i = 0; i < n; ++i) {
        while (hull.size() >= 2 &&
               (hull.back() - hull[hull.size() - 2]).cross(pts[i] - hull.back()) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    size_t lower_sz = hull.size();
    for (int i = n - 2; i >= 0; --i) {
        while (hull.size() > lower_sz &&
               (hull.back() - hull[hull.size() - 2]).cross(pts[i] - hull.back()) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    hull.pop_back(); // remove duplicate start point
    return hull;
}

int main() {
    vector<Point> pts = {{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0}, {0, 0}};
    auto h = convex_hull(pts);
    assert(h.size() == 4);
    assert((h == vector<Point>{{0, 0}, {2, 0}, {2, 2}, {0, 2}}));

    cout << "convex_hull tests passed\n";
    return 0;
}
