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

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

struct Pt {
    long long x, y;
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    long long cross(const Pt& o) const { return x * o.y - y * o.x; }
    long long norm2() const { return x * x + y * y; }
};

long long dist2(const Pt& a, const Pt& b) { return (a - b).norm2(); }

long long closest_pair_dist2(std::vector<Pt> pts) {
    assert(pts.size() >= 2);
    std::sort(pts.begin(), pts.end(), [](const Pt& a, const Pt& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    long long best = std::numeric_limits<long long>::max();
    std::vector<Pt> strip;

    auto solve = [&](auto&& self, int l, int r) -> void {
        if (r - l <= 3) {
            for (int i = l; i < r; ++i)
                for (int j = i + 1; j < r; ++j)
                    best = std::min(best, dist2(pts[i], pts[j]));
            std::sort(pts.begin() + l, pts.begin() + r,
                      [](const Pt& a, const Pt& b) { return a.y < b.y; });
            return;
        }
        int mid = (l + r) / 2;
        long long mid_x = pts[mid].x;
        self(self, l, mid);
        self(self, mid, r);

        std::inplace_merge(pts.begin() + l, pts.begin() + mid, pts.begin() + r,
                           [](const Pt& a, const Pt& b) { return a.y < b.y; });
        strip.clear();
        for (int i = l; i < r; ++i) {
            long long dx = pts[i].x - mid_x;
            if (dx * dx < best) strip.push_back(pts[i]);
        }
        for (size_t i = 0; i < strip.size(); ++i) {
            for (size_t j = i + 1; j < strip.size(); ++j) {
                long long dy = strip[j].y - strip[i].y;
                if (dy * dy >= best) break;
                best = std::min(best, dist2(strip[i], strip[j]));
            }
        }
    };

    solve(solve, 0, static_cast<int>(pts.size()));
    return best;
}

// Rotating Calipers on strictly convex CCW hull
long long convex_diameter2(const std::vector<Pt>& hull) {
    int n = static_cast<int>(hull.size());
    if (n <= 1) return 0;
    if (n == 2) return dist2(hull[0], hull[1]);
    long long best = 0;
    int j = 1;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        while (std::abs((hull[ni] - hull[i]).cross(hull[(j + 1) % n] - hull[i])) >
               std::abs((hull[ni] - hull[i]).cross(hull[j] - hull[i]))) {
            j = (j + 1) % n;
        }
        best = std::max(best, dist2(hull[i], hull[j]));
        best = std::max(best, dist2(hull[ni], hull[j]));
    }
    return best;
}

int main() {
    std::vector<Pt> pts = {{0, 0}, {3, 4}, {1, 1}, {10, 10}};
    assert(closest_pair_dist2(pts) == 2); // (0,0) and (1,1)

    std::vector<Pt> sq = {{0, 0}, {4, 0}, {4, 3}, {0, 3}};
    assert(convex_diameter2(sq) == 25); // 4^2 + 3^2

    std::cout << "closest_pair_and_rotating_calipers tests passed\n";
    return 0;
}
