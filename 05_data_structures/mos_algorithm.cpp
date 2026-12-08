/*
    Algorithm: Mo's Algorithm (with Hilbert Curve Order)

    Description:
    Answers Q offline range queries [L, R] on a static array by reordering queries
    along a Hilbert space-filling curve (or sqrt blocks) so the two-pointer window
    [cur_l, cur_r] moves O((N + Q) sqrt(N)) times total.

    When to Use:
    - Offline range queries where adding/removing an element at either end is O(1)
      (e.g., distinct elements count, frequency^2 sum, mode frequency).

    Time Complexity: O((N + Q) sqrt(N) * T_update)
    Space Complexity: O(N + Q)

    Edge Cases & Notes:
    - Hilbert order significantly outperforms standard block-sorting in practice
      and avoids bad constant factors when Q != N.
    - Initialize `cur_l = 0, cur_r = -1` (empty window).

    Related: 05_data_structures/mos_with_updates.cpp
*/

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

inline uint64_t hilbert_order(int x, int y, int pow = 20, int rot = 0) {
    if (pow == 0) return 0;
    int hpow = 1 << (pow - 1);
    int seg = (x < hpow) ? ((y < hpow) ? 0 : 3) : ((y < hpow) ? 1 : 2);
    seg = (seg + rot) & 3;
    const int rotate_delta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
    int nrot = (rot + rotate_delta[seg]) & 3;
    uint64_t sub_square_size = 1ULL << (2 * pow - 2);
    uint64_t ans = static_cast<uint64_t>(seg) * sub_square_size;
    uint64_t add = hilbert_order(nx, ny, pow - 1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (sub_square_size - add - 1);
    return ans;
}

struct MoQuery {
    int l, r, id;
    uint64_t ord;
};

// Example: Count distinct elements in [l, r]
std::vector<int> mo_distinct(const std::vector<int>& a,
                             const std::vector<std::pair<int, int>>& qs) {
    int max_val = 0;
    for (int x : a) max_val = std::max(max_val, x);

    std::vector<MoQuery> queries;
    queries.reserve(qs.size());
    for (int i = 0; i < static_cast<int>(qs.size()); ++i) {
        queries.push_back({qs[i].first, qs[i].second, i,
                           hilbert_order(qs[i].first, qs[i].second)});
    }
    std::sort(queries.begin(), queries.end(),
              [](const MoQuery& x, const MoQuery& y) { return x.ord < y.ord; });

    std::vector<int> freq(max_val + 1, 0);
    int distinct = 0;
    auto add = [&](int idx) {
        if (++freq[a[idx]] == 1) ++distinct;
    };
    auto remove = [&](int idx) {
        if (--freq[a[idx]] == 0) --distinct;
    };

    std::vector<int> ans(qs.size());
    int cur_l = 0, cur_r = -1;
    for (const auto& q : queries) {
        while (cur_l > q.l) add(--cur_l);
        while (cur_r < q.r) add(++cur_r);
        while (cur_l < q.l) remove(cur_l++);
        while (cur_r > q.r) remove(cur_r--);
        ans[q.id] = distinct;
    }
    return ans;
}

int main() {
    std::vector<int> a = {1, 2, 1, 3, 2, 1, 4};
    std::vector<std::pair<int, int>> qs = {{0, 2}, {1, 4}, {0, 6}, {3, 6}};
    auto ans = mo_distinct(a, qs);
    assert((ans == std::vector<int>{2, 3, 4, 4}));

    std::cout << "mos_algorithm tests passed\n";
    return 0;
}
