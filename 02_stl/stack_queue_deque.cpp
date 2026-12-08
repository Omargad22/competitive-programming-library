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

#include <bits/stdc++.h>
using namespace std;

// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

#define ll long long
#define ld long double

#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()

#define ON(n, k) ((n) | (1LL << (k)))
#define OFF(n, k) ((n) & ~(1LL << (k)))
#define Flip(n, k) ((n) ^ (1 << (k)))
#define Gray(n) ((n) ^ (n >> 1))
#define isON(n, k) (((n) >> (k)) & 1)

#define fx(s) fixed << setprecision(s)
#define dpp(arr, val) memset(arr, val, sizeof(arr))

#define lcm(a, b) (a / __gcd(a, b)) * b
#define is_power_of_two(n) (n && ((n & n - 1) == 0))

#define endl "\n"

const ll N = 4e5 + 10;
const ll M = 1e2 + 1;
const ll mod = 1e9 + 7;
const ll OO = 0x3f3f3f3f;
const ll Log = 20;
const ll SQ = 317;

int dx[] = {0, 0, 1, -1, 1, 1, -1, -1};
int dy[] = {1, -1, 0, 0, 1, -1, 1, -1};

const double PI = acos(-1);

using cd = complex<double>;
#include <cassert>

int main() {
    stack<int, vector<int>> st;
    st.push(1);
    st.push(2);
    assert(st.top() == 2);
    st.pop();
    assert(st.top() == 1);

    queue<int> q;
    q.push(10);
    q.push(20);
    assert(q.front() == 10 && q.back() == 20);
    q.pop();
    assert(q.front() == 20);

    deque<int> dq;
    dq.push_back(5);
    dq.push_front(2);
    dq.push_back(9);
    assert(dq.front() == 2 && dq[1] == 5 && dq.back() == 9);

    cout << "stack_queue_deque tests passed\n";
    return 0;
}
