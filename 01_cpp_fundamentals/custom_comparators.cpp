/*
    Topic: Custom Comparators

    Description:
    Defining custom orderings for std::sort, std::set, std::map, and
    std::priority_queue using lambdas and functor structs.

    When to Use:
    - Multi-key sorting, descending order, or sorting indices indirectly.

    Time Complexity: O(1) per comparison.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - MUST satisfy Strict Weak Ordering:
      1. Irreflexive: comp(x, x) == false (NEVER use <= or >=).
      2. Asymmetric: comp(x, y) => !comp(y, x).
      3. Transitive.
      Violating this causes segfaults / UB in std::sort!
    - Note that std::priority_queue puts the "largest" element at top(),
      so `a > b` gives a MIN-heap.

    Related: 02_stl/sorting_algorithms.cpp, 02_stl/priority_queue_usage.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <set>
#include <vector>

struct Task {
    int deadline;
    int penalty;
};

struct SetCmp {
    bool operator()(const Task& a, const Task& b) const {
        if (a.deadline != b.deadline) return a.deadline < b.deadline;
        return a.penalty > b.penalty; // higher penalty first on tie
    }
};

int main() {
    // 1. Lambda comparator for std::sort
    std::vector<Task> tasks = {{3, 10}, {1, 5}, {3, 50}, {2, 20}};
    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
        if (a.deadline != b.deadline) return a.deadline < b.deadline;
        return a.penalty > b.penalty;
    });
    assert(tasks[0].deadline == 1);
    assert(tasks[2].deadline == 3 && tasks[2].penalty == 50);

    // 2. Indirect index sorting
    std::vector<int> vals = {40, 10, 30, 20};
    std::vector<int> idx = {0, 1, 2, 3};
    std::sort(idx.begin(), idx.end(), [&](int i, int j) { return vals[i] < vals[j]; });
    assert((idx == std::vector<int>{1, 3, 2, 0}));

    // 3. Functor comparator for std::set and std::priority_queue
    std::set<Task, SetCmp> task_set(tasks.begin(), tasks.end());
    assert(task_set.begin()->deadline == 1);

    auto pq_cmp = [](const Task& a, const Task& b) {
        return a.penalty > b.penalty; // min-heap by penalty
    };
    std::priority_queue<Task, std::vector<Task>, decltype(pq_cmp)> pq(pq_cmp);
    for (const auto& t : tasks) pq.push(t);
    assert(pq.top().penalty == 5);

    std::cout << "custom_comparators tests passed\n";
    return 0;
}
