/*
    Topic: STL Sorting Algorithms

    Description:
    std::sort (Introsort), std::stable_sort (Merge Sort), std::partial_sort,
    and std::is_sorted.

    When to Use:
    - std::sort: Default O(N log N) worst-case sort.
    - std::stable_sort: When relative order of equal elements must be preserved.
    - std::partial_sort: When only the top K smallest elements are needed in sorted order.

    Time Complexity:
    - sort / stable_sort: O(N log N)
    - partial_sort(begin, begin + K, end): O(N log K)

    Space Complexity: O(log N) for sort; O(N) for stable_sort.

    Edge Cases & Notes:
    - Never violate strict weak ordering in custom comparators.
    - std::sort is NOT stable; use std::stable_sort if tie-breaking by original index matters.

    Related: 01_cpp_fundamentals/custom_comparators.cpp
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
    vector<int> a = {5, 2, 9, 1, 5, 6};
    sort(all(a));
    assert(is_sorted(all(a)));
    assert((a == vector<int>{1, 2, 5, 5, 6, 9}));

    // stable_sort preserves relative order of ties
    vector<pair<int, int>> b = {{2, 1}, {1, 1}, {2, 2}, {1, 2}};
    stable_sort(all(b), [](const auto& x, const auto& y) {
        return x.first < y.first;
    });
    assert(b[0].second == 1 && b[1].second == 2);
    assert(b[2].second == 1 && b[3].second == 2);

    // partial_sort: smallest 3 elements in sorted order
    vector<int> c = {9, 4, 7, 1, 3, 8, 2};
    partial_sort(c.begin(), c.begin() + 3, c.end());
    assert(c[0] == 1 && c[1] == 2 && c[2] == 3);

    cout << "sorting_algorithms tests passed\n";
    return 0;
}
