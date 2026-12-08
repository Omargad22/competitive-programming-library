/*
    Algorithm: Closest Pair of Points & Rotating Calipers (Convex Polygon Diameter)

    Description:
    1. Closest Pair of Points: Divide & Conquer in O(N log N) finding the minimum
       squared Euclidean distance between any two points.
    2. Rotating Calipers: Finds the maximum squared Euclidean distance (diameter)
       between any two vertices of a CCW convex polygon in O(N) time.

    When to Use:
    - Closest pair of N <= 10^5 points -> D&C.
    - Farthest pair of N <= 10^5 points -> Convex Hull + Rotating Calipers.

    Time Complexity: O(N log N) for Closest Pair, O(N) for Rotating Calipers (after hull).
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Closest pair requires at least 2 points.
    - Rotating Calipers requires strictly convex CCW hull (for n == 1 returns 0, n == 2 returns dist2(0, 1)).

    Related: 11_computational_geometry/convex_hull.cpp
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

struct Pt {
    ll x, y;
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    ll cross(const Pt& o) const { return x * o.y - y * o.x; }
    ll norm2() const { return x * x + y * y; }
};

ll dist2(const Pt& a, const Pt& b) { return (a - b).norm2(); }

ll closest_pair_dist2(vector<Pt> pts) {
    assert(pts.size() >= 2);
    sort(all(pts), [](const Pt& a, const Pt& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    ll best = numeric_limits<ll>::max();
    vector<Pt> strip;

    auto solve = [&](auto&& self, int l, int r) -> void {
        if (r - l <= 3) {
            for (int i = l; i < r; ++i)
                for (int j = i + 1; j < r; ++j)
                    best = min(best, dist2(pts[i], pts[j]));
            sort(pts.begin() + l, pts.begin() + r,
                      [](const Pt& a, const Pt& b) { return a.y < b.y; });
            return;
        }
        int mid = (l + r) / 2;
        ll mid_x = pts[mid].x;
        self(self, l, mid);
        self(self, mid, r);

        inplace_merge(pts.begin() + l, pts.begin() + mid, pts.begin() + r,
                           [](const Pt& a, const Pt& b) { return a.y < b.y; });
        strip.clear();
        for (int i = l; i < r; ++i) {
            ll dx = pts[i].x - mid_x;
            if (dx * dx < best) strip.push_back(pts[i]);
        }
        for (size_t i = 0; i < strip.size(); ++i) {
            for (size_t j = i + 1; j < strip.size(); ++j) {
                ll dy = strip[j].y - strip[i].y;
                if (dy * dy >= best) break;
                best = min(best, dist2(strip[i], strip[j]));
            }
        }
    };

    solve(solve, 0, static_cast<int>(pts.size()));
    return best;
}

// Rotating Calipers on strictly convex CCW hull
ll convex_diameter2(const vector<Pt>& hull) {
    int n = static_cast<int>(hull.size());
    if (n <= 1) return 0;
    if (n == 2) return dist2(hull[0], hull[1]);
    ll best = 0;
    int j = 1;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        while (abs((hull[ni] - hull[i]).cross(hull[(j + 1) % n] - hull[i])) >
               abs((hull[ni] - hull[i]).cross(hull[j] - hull[i]))) {
            j = (j + 1) % n;
        }
        best = max(best, dist2(hull[i], hull[j]));
        best = max(best, dist2(hull[ni], hull[j]));
    }
    return best;
}

int main() {
    vector<Pt> pts = {{0, 0}, {3, 4}, {1, 1}, {10, 10}};
    assert(closest_pair_dist2(pts) == 2); // (0,0) and (1,1)

    vector<Pt> sq = {{0, 0}, {4, 0}, {4, 3}, {0, 3}};
    assert(convex_diameter2(sq) == 25); // 4^2 + 3^2

    cout << "closest_pair_and_rotating_calipers tests passed\n";
    return 0;
}
