/*
    Algorithm: Li Chao Tree (Dynamic Convex Hull Trick for Arbitrary X)

    Description:
    A Segment Tree over x-coordinates [L, R] that stores linear functions y = m*x + c,
    maintaining the minimum (or maximum) envelope at every integer x.
    Unlike monotonic CHT, lines can be inserted in ANY slope order and queried at ANY x!

    When to Use:
    - Convex Hull Trick DP when slopes are not monotonic.
    - Dynamic line insertion + min/max f(x) query.

    Time Complexity: O(log(R - L)) per add_line and query.
    Space Complexity: O(Q log(R - L)) (sparse) or O(R - L) (array-based).

    Edge Cases & Notes:
    - Uses sparse node allocation so [L, R] can be [-10^9, 10^9].
    - Careful with `m * x + c` overflow if `|m| * |x|` > 9e18 (use `__int128` if needed).

    Related: 07_dynamic_programming/convex_hull_trick.cpp, 07_dynamic_programming/li_chao_tree_dp.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

struct LiChaoTree {
    struct Line {
        long long m, c;
        long long eval(long long x) const { return m * x + c; }
    };

    static constexpr long long INF = std::numeric_limits<long long>::max() / 4;

    struct Node {
        Line line{0, INF};
        int l = -1, r = -1;
    };

    long long L, R;
    std::vector<Node> nodes;

    LiChaoTree(long long min_x, long long max_x) : L(min_x), R(max_x) {
        nodes.push_back(Node{});
    }

    void add_line(long long m, long long c) { add_line(0, L, R, {m, c}); }

    void add_line(int u, long long tl, long long tr, Line nw) {
        long long tm = tl + (tr - tl) / 2;
        bool left = nw.eval(tl) < nodes[u].line.eval(tl);
        bool mid = nw.eval(tm) < nodes[u].line.eval(tm);
        if (mid) std::swap(nodes[u].line, nw);
        if (tl == tr) return;
        if (left != mid) {
            if (nodes[u].l == -1) {
                nodes[u].l = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add_line(nodes[u].l, tl, tm, nw);
        } else {
            if (nodes[u].r == -1) {
                nodes[u].r = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add_line(nodes[u].r, tm + 1, tr, nw);
        }
    }

    long long query(long long x) const { return query(0, L, R, x); }

    long long query(int u, long long tl, long long tr, long long x) const {
        if (u == -1) return INF;
        long long res = nodes[u].line.eval(x);
        if (tl == tr) return res;
        long long tm = tl + (tr - tl) / 2;
        if (x <= tm) return std::min(res, query(nodes[u].l, tl, tm, x));
        return std::min(res, query(nodes[u].r, tm + 1, tr, x));
    }
};

int main() {
    LiChaoTree lct(-1000000, 1000000);
    lct.add_line(2, 3);   // 2x + 3
    lct.add_line(-1, 10); // -x + 10
    lct.add_line(0, 6);   // 6

    // At x = 0: min(3, 10, 6) = 3
    assert(lct.query(0) == 3);
    // At x = 3: min(9, 7, 6) = 6
    assert(lct.query(3) == 6);
    // At x = 5: min(13, 5, 6) = 5
    assert(lct.query(5) == 5);

    std::cout << "li_chao_tree tests passed\n";
    return 0;
}
