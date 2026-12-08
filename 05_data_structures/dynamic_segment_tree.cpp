/*
    Algorithm: Dynamic (Sparse) Segment Tree

    Description:
    Segment Tree over a huge coordinate range (e.g., [0, 10^9]) that allocates
    nodes lazily only along accessed paths, using O(Q log MAX_COORD) memory.

    When to Use:
    - Online point updates + range queries over coordinates up to 10^9 or 10^18
      when offline coordinate compression is not possible.

    Time Complexity: O(log MAX_COORD) per update/query.
    Space Complexity: O(Q log MAX_COORD).

    Edge Cases & Notes:
    - Use `tl + (tr - tl) / 2` to avoid overflow when `tl, tr` are large.
    - Querying unallocated subtrees immediately returns identity (0).

    Related: 05_data_structures/segment_tree.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct DynamicSegTree {
    struct Node {
        int l = -1, r = -1;
        long long sum = 0;
    };

    long long L, R;
    std::vector<Node> nodes;

    DynamicSegTree(long long min_x, long long max_x, int reserve_nodes = 100000)
        : L(min_x), R(max_x) {
        nodes.reserve(reserve_nodes);
        nodes.push_back(Node{}); // root = 0
    }

    void add(long long pos, long long delta) { add(0, L, R, pos, delta); }

    void add(int u, long long tl, long long tr, long long pos, long long delta) {
        nodes[u].sum += delta;
        if (tl == tr) return;
        long long tm = tl + (tr - tl) / 2;
        if (pos <= tm) {
            if (nodes[u].l == -1) {
                nodes[u].l = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add(nodes[u].l, tl, tm, pos, delta);
        } else {
            if (nodes[u].r == -1) {
                nodes[u].r = static_cast<int>(nodes.size());
                nodes.push_back(Node{});
            }
            add(nodes[u].r, tm + 1, tr, pos, delta);
        }
    }

    long long query(long long l, long long r) const {
        if (l > r) return 0;
        return query(0, L, R, l, r);
    }

    long long query(int u, long long tl, long long tr, long long l, long long r) const {
        if (u == -1 || r < tl || tr < l) return 0;
        if (l <= tl && tr <= r) return nodes[u].sum;
        long long tm = tl + (tr - tl) / 2;
        return query(nodes[u].l, tl, tm, l, r) + query(nodes[u].r, tm + 1, tr, l, r);
    }
};

int main() {
    DynamicSegTree st(0, 1000000000LL, 64);
    st.add(1000000000LL, 7);
    st.add(500000000LL, 3);
    st.add(10, 5);
    assert(st.query(0, 1000000000LL) == 15);
    assert(st.query(11, 500000000LL) == 3);
    assert(st.query(100, 200) == 0);

    std::cout << "dynamic_segment_tree tests passed\n";
    return 0;
}
