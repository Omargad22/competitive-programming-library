/*
    Algorithm: Huffman Coding & Exchange Argument Scheduling

    Description:
    1. Huffman Coding (Minimum Weighted External Path Length / Optimal File Merge):
       Repeatedly merge the two smallest weights using a min-heap.
    2. Exchange Argument: Scheduling jobs with `(duration, deadline)` or `(a_i, b_i)`
       by deriving the pairwise swap comparator.

    When to Use:
    - Optimal prefix-free codes, minimum merge cost, greedy ordering problems.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - If `n <= 1`, Huffman merge cost is 0.
    - Use `long long` for total merge cost.

    Related: 02_stl/priority_queue_usage.cpp
*/

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

long long huffman_min_cost(const std::vector<long long>& freq) {
    if (freq.size() <= 1) return 0;
    std::priority_queue<long long, std::vector<long long>, std::greater<long long>> pq(
        freq.begin(), freq.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}

// Minimize sum of completion times: Smith's rule (shortest duration first)
// Or weighted completion times: sort by duration[i] / weight[i] ascending.
struct Job {
    long long dur, weight;
};

long long min_weighted_completion_time(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), [](const Job& x, const Job& y) {
        return x.dur * y.weight < y.dur * x.weight; // avoids floating point!
    });
    long long t = 0, total = 0;
    for (const auto& j : jobs) {
        t += j.dur;
        total += t * j.weight;
    }
    return total;
}

int main() {
    assert(huffman_min_cost({1, 2, 3, 4}) == 19); // (1+2)=3, (3+3)=6, (6+4)=10 -> 19
    assert(min_weighted_completion_time({{3, 1}, {1, 2}}) == 1 * 2 + 4 * 1);

    std::cout << "huffman_and_exchange_arguments tests passed\n";
    return 0;
}
