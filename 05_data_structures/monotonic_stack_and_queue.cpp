/*
    Algorithm: Monotonic Stack and Monotonic Queue

    Description:
    1. Monotonic Stack: Finds the Nearest Greater/Smaller Element to the left/right
       for every element in O(N) total time.
    2. Monotonic Queue (Deque): Computes the sliding window minimum/maximum over
       all windows of size K in O(N) total time.

    When to Use:
    - Largest rectangle in histogram, next greater element, all-subarray min/max sums.
    - Sliding window RMQ, DP optimization with fixed window transitions.

    Time Complexity: O(N) amortized (each element pushed & popped at most once).
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Store INDICES (not values) in the stack/deque so you can check window bounds
      `dq.front() <= i - k` and compute distances.

    Related: 07_dynamic_programming/monotonic_queue_dp.cpp
*/

#include <cassert>
#include <deque>
#include <iostream>
#include <stack>
#include <vector>

// Returns index of nearest strictly greater element to the right, or -1 if none
std::vector<int> next_greater(const std::vector<int>& a) {
    int n = static_cast<int>(a.size());
    std::vector<int> res(n, -1);
    std::vector<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.back()] < a[i]) {
            res[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }
    return res;
}

// Returns minimum of each window of size k: [0..k-1], [1..k], ...
std::vector<int> sliding_window_min(const std::vector<int>& a, int k) {
    int n = static_cast<int>(a.size());
    if (k <= 0 || k > n) return {};
    std::vector<int> res;
    res.reserve(n - k + 1);
    std::deque<int> dq;
    for (int i = 0; i < n; ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {
    assert((next_greater({2, 1, 5, 3, 6}) == std::vector<int>{2, 2, 4, 4, -1}));
    assert((sliding_window_min({1, 3, -1, -3, 5, 3, 6, 7}, 3) ==
            std::vector<int>{-1, -3, -3, -3, 3, 3}));

    std::cout << "monotonic_stack_and_queue tests passed\n";
    return 0;
}
