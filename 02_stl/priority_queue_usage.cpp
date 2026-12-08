/*
    Topic: std::priority_queue

    Description:
    Binary heap adapter supporting max-heap, min-heap (std::greater<>),
    custom comparator heaps, and O(N) heapify construction.

    When to Use:
    - Dijkstra's algorithm, Prim's MST, Huffman coding, greedy scheduling.

    Time Complexity:
    - push / pop: O(log N)
    - top: O(1)
    - Construction from range: O(N)

    Space Complexity: O(N).

    Edge Cases & Notes:
    - `std::priority_queue<int>` is a MAX-heap.
    - For MIN-heap: `std::priority_queue<T, std::vector<T>, std::greater<T>>`.
    - Supports lazy deletion (pushing updated values and skipping stale top() entries).

    Related: 06_graph_theory/dijkstra.cpp
*/

#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    // 1. Max-heap
    std::priority_queue<int> max_pq;
    for (int x : {3, 1, 4, 1, 5}) max_pq.push(x);
    assert(max_pq.top() == 5);

    // 2. Min-heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_pq;
    for (int x : {3, 1, 4, 1, 5}) min_pq.push(x);
    assert(min_pq.top() == 1);
    min_pq.pop();
    assert(min_pq.top() == 1);
    min_pq.pop();
    assert(min_pq.top() == 3);

    // 3. O(N) heapify from vector
    std::vector<int> init = {7, 2, 9, 4};
    std::priority_queue<int> heapified(init.begin(), init.end());
    assert(heapified.top() == 9);

    std::cout << "priority_queue_usage tests passed\n";
    return 0;
}
