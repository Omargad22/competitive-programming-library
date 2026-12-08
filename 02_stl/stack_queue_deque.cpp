/*
    Topic: Stack, Queue, and Deque

    Description:
    Standard LIFO (stack), FIFO (queue), and double-ended queue (deque) adapters
    and their common competitive programming patterns.

    When to Use:
    - stack: DFS (iterative), bracket matching, monotonic stack.
    - queue: BFS, Kahn's topological sort.
    - deque: 0-1 BFS, sliding window min/max (monotonic deque).

    Time Complexity: O(1) for push/pop/front/back.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Calling top()/front()/back()/pop() on an empty container is Undefined Behavior.
    - `std::stack` and `std::queue` default to `std::deque` underlying storage;
      for `std::stack`, `std::stack<int, std::vector<int>>` can be faster.

    Related: 05_data_structures/monotonic_stack_and_queue.cpp
*/

#include <cassert>
#include <deque>
#include <iostream>
#include <queue>
#include <stack>
#include <vector>

int main() {
    std::stack<int, std::vector<int>> st;
    st.push(1);
    st.push(2);
    assert(st.top() == 2);
    st.pop();
    assert(st.top() == 1);

    std::queue<int> q;
    q.push(10);
    q.push(20);
    assert(q.front() == 10 && q.back() == 20);
    q.pop();
    assert(q.front() == 20);

    std::deque<int> dq;
    dq.push_back(5);
    dq.push_front(2);
    dq.push_back(9);
    assert(dq.front() == 2 && dq[1] == 5 && dq.back() == 9);

    std::cout << "stack_queue_deque tests passed\n";
    return 0;
}
