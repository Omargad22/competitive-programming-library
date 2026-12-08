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
    // 1. Max-heap
    priority_queue<int> max_pq;
    for (int x : {3, 1, 4, 1, 5}) max_pq.push(x);
    assert(max_pq.top() == 5);

    // 2. Min-heap
    priority_queue<int, vector<int>, greater<int>> min_pq;
    for (int x : {3, 1, 4, 1, 5}) min_pq.push(x);
    assert(min_pq.top() == 1);
    min_pq.pop();
    assert(min_pq.top() == 1);
    min_pq.pop();
    assert(min_pq.top() == 3);

    // 3. O(N) heapify from vector
    vector<int> init = {7, 2, 9, 4};
    priority_queue<int> heapified(all(init));
    assert(heapified.top() == 9);

    cout << "priority_queue_usage tests passed\n";
    return 0;
}
