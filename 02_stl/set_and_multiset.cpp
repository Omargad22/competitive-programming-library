/*
    Topic: std::set and std::multiset

    Description:
    Balanced binary search trees (Red-Black Trees) maintaining sorted unique elements
    (set) or sorted elements with duplicates (multiset).

    When to Use:
    - Dynamic predecessor/successor queries (`lower_bound`, `upper_bound`).
    - Maintaining dynamic min/max with arbitrary deletions.

    Time Complexity: O(log N) per insert, erase, find, lower_bound.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - CRITICAL: NEVER use `std::lower_bound(s.begin(), s.end(), x)` on a set/multiset!
      That takes O(N) because set iterators are bidirectional, not random-access.
      ALWAYS use the member function `s.lower_bound(x)` which is O(log N).
    - CRITICAL: In `std::multiset`, `ms.erase(val)` erases ALL occurrences of `val`!
      To erase ONE occurrence: `auto it = ms.find(val); if (it != ms.end()) ms.erase(it);`.
    - `ms.count(val)` is O(log N + occurrences), not O(log N).

    Related: 02_stl/pbds_ordered_set.cpp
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
    set<int> s = {10, 20, 30, 40};
    auto it = s.lower_bound(25);
    assert(it != s.end() && *it == 30);

    // Predecessor of 25 (< 25)
    assert(it != s.begin() && *prev(it) == 20);

    // Multiset single-element erase
    multiset<int> ms = {5, 5, 5, 10};
    auto mit = ms.find(5);
    if (mit != ms.end()) ms.erase(mit);
    assert(ms.count(5) == 2);

    // Erase all 5s
    ms.erase(5);
    assert(ms.size() == 1 && *ms.begin() == 10);

    cout << "set_and_multiset tests passed\n";
    return 0;
}
