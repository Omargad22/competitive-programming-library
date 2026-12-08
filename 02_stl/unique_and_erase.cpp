/*
    Topic: std::unique and Erase-Remove Idiom

    Description:
    Removing consecutive duplicates (`std::unique`) and removing elements matching
    a value/predicate (`std::remove` / `std::remove_if`) followed by `erase`.

    When to Use:
    - Deduplicating a sorted vector in O(N).
    - Filtering elements in-place without allocating a new vector.

    Time Complexity: O(N).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - `std::unique` only removes CONSECUTIVE duplicates; sort first to deduplicate globally.
    - `std::unique` and `std::remove` do NOT shrink the vector; you MUST call `v.erase(it, v.end())`.

    Related: 02_stl/coordinate_compression.cpp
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
    vector<int> v = {4, 2, 4, 1, 2, 3, 1};
    sort(all(v));
    v.erase(unique(all(v)), v.end());
    assert((v == vector<int>{1, 2, 3, 4}));

    // Erase-remove_if: remove even numbers
    v.erase(remove_if(all(v), [](int x) { return x % 2 == 0; }), v.end());
    assert((v == vector<int>{1, 3}));

    cout << "unique_and_erase tests passed\n";
    return 0;
}
