/*
    Topic: STL Binary Search (binary_search, lower_bound, upper_bound, equal_range)

    Description:
    Standard binary search functions on sorted random-access ranges:
    - binary_search: existence check (bool)
    - lower_bound: first element >= x
    - upper_bound: first element > x
    - equal_range: pair {lower_bound, upper_bound}

    When to Use:
    - Counting occurrences of x in sorted array: `upper_bound - lower_bound`.
    - Counting elements in [L, R]: `upper_bound(R) - lower_bound(L)`.

    Time Complexity: O(log N) on random-access iterators (vector, array, deque).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Range MUST be sorted according to the same comparator!
    - For std::set / std::map, ALWAYS use member `s.lower_bound(x)`, NOT `std::lower_bound`.

    Related: 09_searching_and_sorting/binary_and_ternary_search.cpp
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
    vector<int> a = {1, 2, 4, 4, 4, 7, 9};

    assert(binary_search(all(a), 4));
    assert(!binary_search(all(a), 5));

    auto lb = lower_bound(all(a), 4);
    auto ub = upper_bound(all(a), 4);
    assert(lb - a.begin() == 2);
    assert(ub - a.begin() == 5);
    assert(ub - lb == 3); // frequency of 4

    // Count elements in [2, 7]
    auto cnt_range = upper_bound(all(a), 7) -
                     lower_bound(all(a), 2);
    assert(cnt_range == 5);

    cout << "binary_search_stl tests passed\n";
    return 0;
}
