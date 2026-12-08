/*
    Algorithm: Cartesian Tree

    Description:
    Builds a Min-Heap Cartesian Tree on an array `a[0..n-1]` in O(N) time using
    a monotonic stack:
    - In-order traversal yields the original array `a`.
    - Parent is strictly smaller (or <= on ties) than both children.

    When to Use:
    - Subarray min/max problems, tree-based DP over subarray splits, RMQ <-> LCA reduction.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Empty array returns root = -1.
    - Break ties consistently (e.g., `>` vs `>=`) so the tree is uniquely defined.

    Related: 05_data_structures/monotonic_stack_and_queue.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

struct CartesianTree {
    int n, root = -1;
    std::vector<int> left, right, parent;

    explicit CartesianTree(const std::vector<int>& a)
        : n(static_cast<int>(a.size())), left(n, -1), right(n, -1), parent(n, -1) {
        if (n == 0) return;
        std::vector<int> st;
        for (int i = 0; i < n; ++i) {
            int last = -1;
            while (!st.empty() && a[st.back()] > a[i]) {
                last = st.back();
                st.pop_back();
            }
            if (!st.empty()) {
                parent[i] = st.back();
                right[st.back()] = i;
            } else {
                root = i;
            }
            if (last != -1) {
                left[i] = last;
                parent[last] = i;
            }
            st.push_back(i);
        }
    }
};

int main() {
    std::vector<int> a = {3, 2, 6, 1, 9, 4};
    CartesianTree ct(a);
    assert(ct.root == 3); // a[3] = 1 is minimum
    assert(ct.left[3] == 1 && ct.right[3] == 5);
    assert(ct.left[1] == 0 && ct.right[1] == 2);
    assert(ct.left[5] == 4 && ct.right[5] == -1);

    std::cout << "cartesian_tree tests passed\n";
    return 0;
}
