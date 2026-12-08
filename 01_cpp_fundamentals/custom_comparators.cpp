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
    // 1. Lambda comparator for sort
    vector<Task> tasks = {{3, 10}, {1, 5}, {3, 50}, {2, 20}};
    sort(all(tasks), [](const Task& a, const Task& b) {
        if (a.deadline != b.deadline) return a.deadline < b.deadline;
        return a.penalty > b.penalty;
    });
    assert(tasks[0].deadline == 1);
    assert(tasks[2].deadline == 3 && tasks[2].penalty == 50);

    // 2. Indirect index sorting
    vector<int> vals = {40, 10, 30, 20};
    vector<int> idx = {0, 1, 2, 3};
    sort(all(idx), [&](int i, int j) { return vals[i] < vals[j]; });
    assert((idx == vector<int>{1, 3, 2, 0}));

    // 3. Functor comparator for set and priority_queue
    set<Task, SetCmp> task_set(all(tasks));
    assert(task_set.begin()->deadline == 1);

    auto pq_cmp = [](const Task& a, const Task& b) {
        return a.penalty > b.penalty; // min-heap by penalty
    };
    priority_queue<Task, vector<Task>, decltype(pq_cmp)> pq(pq_cmp);
    for (const auto& t : tasks) pq.push(t);
    assert(pq.top().penalty == 5);

    cout << "custom_comparators tests passed\n";
    return 0;
}
