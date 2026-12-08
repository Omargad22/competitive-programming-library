/*
    Topic: std::list and std::array

    Description:
    - std::list: Doubly-linked list with O(1) splice and O(1) iterator-based erase.
    - std::array: Fixed-size stack-allocated array with zero overhead over C arrays.

    When to Use:
    - std::list: LRU cache, O(1) middle insertion/deletion with stored iterators,
      O(1) list concatenation (`splice`).
    - std::array: Fixed small dimensions (e.g., `array<int, 3>`, `array<long long, 26>`),
      usable as `std::map` keys or in `std::vector<std::array<int, 3>>`.

    Time Complexity:
    - std::list: O(1) insert/erase/splice with iterator, O(N) random access.
    - std::array: O(1) random access.

    Space Complexity: O(N).

    Edge Cases & Notes:
    - Prefer `std::array<int, 3>` over `std::tuple<int, int, int>` when elements share
      the same type (cleaner indexing `a[0], a[1], a[2]`).

    Related: 02_stl/vector_usage.cpp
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
    list<int> l1 = {1, 2, 3};
    list<int> l2 = {10, 20};
    auto it = next(l1.begin()); // points to 2
    // Splice l2 into l1 before `it` in O(1)
    l1.splice(it, l2);
    assert(l2.empty());
    assert((vector<int>(all(l1)) == vector<int>{1, 10, 20, 2, 3}));

    array<int, 3> pt = {4, 5, 6};
    assert(pt.size() == 3 && pt[2] == 6);

    cout << "list_and_array tests passed\n";
    return 0;
}
