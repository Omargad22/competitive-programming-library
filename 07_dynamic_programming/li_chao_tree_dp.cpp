/*
    Algorithm: Li Chao Tree DP Optimization (Frog 3 / Quadratic Cost DP)

    Description:
    Demonstrates optimizing DP of the form:
      dp[i] = min_{j < i} (dp[j] + (h[i] - h[j])^2 + C)
    by rewriting `(h[i] - h[j])^2 = -2*h[j]*h[i] + (dp[j] + h[j]^2) + h[i]^2 + C`
    and maintaining lines `m = -2*h[j]`, `c = dp[j] + h[j]^2` in a Li Chao Tree.

    When to Use:
    - Quadratic / linear-cost DP transitions where Li Chao Tree is cleaner than CHT.

    Time Complexity: O(N log MAX_H)
    Space Complexity: O(N log MAX_H)

    Edge Cases & Notes:
    - Set [L, R] to cover `[min(h), max(h)]`.

    Related: 05_data_structures/li_chao_tree.cpp, 07_dynamic_programming/convex_hull_trick.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

struct LiChaoMin {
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
    LiChaoMin(long long l, long long r) : L(l), R(r) { nodes.push_back(Node{}); }

    void add(long long m, long long c) { add(0, L, R, {m, c}); }
    void add(int u, long long tl, long long tr, Line nw) {
        long long tm = tl + (tr - tl) / 2;
        bool left = nw.eval(tl) < nodes[u].line.eval(tl);
        bool mid = nw.eval(tm) < nodes[u].line.eval(tm);
        if (mid) std::swap(nodes[u].line, nw);
        if (tl == tr) return;
        if (left != mid) {
            if (nodes[u].l == -1) { nodes[u].l = static_cast<int>(nodes.size()); nodes.push_back(Node{}); }
            add(nodes[u].l, tl, tm, nw);
        } else {
            if (nodes[u].r == -1) { nodes[u].r = static_cast<int>(nodes.size()); nodes.push_back(Node{}); }
            add(nodes[u].r, tm + 1, tr, nw);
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

long long frog3_min_cost(const std::vector<long long>& h, long long C) {
    int n = static_cast<int>(h.size());
    if (n <= 1) return 0;
    long long max_h = *std::max_element(h.begin(), h.end());
    LiChaoMin lct(0, max_h);
    std::vector<long long> dp(n, 0);
    lct.add(-2 * h[0], dp[0] + h[0] * h[0]);
    for (int i = 1; i < n; ++i) {
        dp[i] = lct.query(h[i]) + h[i] * h[i] + C;
        lct.add(-2 * h[i], dp[i] + h[i] * h[i]);
    }
    return dp[n - 1];
}

int main() {
    // AtCoder Frog 3 sample: h = {1, 3, 4, 5, 7}, C = 6 -> 30
    std::vector<long long> h = {1, 3, 4, 5, 7};
    long long C = 6;
    assert(frog3_min_cost(h, C) == 30);

    // Also verify against O(N^2) brute force on non-monotonic heights
    std::vector<long long> h2 = {1, 3, 4, 5, 2};
    std::vector<long long> dp_brute(h2.size(), 4e18);
    dp_brute[0] = 0;
    for (size_t i = 1; i < h2.size(); ++i) {
        for (size_t j = 0; j < i; ++j) {
            long long d = h2[i] - h2[j];
            dp_brute[i] = std::min(dp_brute[i], dp_brute[j] + d * d + C);
        }
    }
    assert(frog3_min_cost(h2, C) == dp_brute.back());

    std::cout << "li_chao_tree_dp tests passed\n";
    return 0;
}
