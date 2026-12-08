/*
    Topic: next_permutation, prev_permutation, and nth_element

    Description:
    - std::next_permutation: Generates the next lexicographical permutation in-place.
    - std::nth_element: Quickselect algorithm placing the k-th smallest element at
      position k with all smaller elements before it and larger after it.

    When to Use:
    - Brute-forcing all N! permutations (N <= 10).
    - Finding median or k-th order statistic in O(N) average time without full sorting.

    Time Complexity:
    - next_permutation: O(N) worst-case, O(1) amortized across all N! permutations.
    - nth_element: O(N) average.

    Space Complexity: O(1).

    Edge Cases & Notes:
    - Always `std::sort` before iterating all permutations with `do { ... } while (std::next_permutation(...))`.
    - `nth_element` mutates the array; elements before `nth` are NOT sorted relative to each other.

    Related: 02_stl/sorting_algorithms.cpp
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
    vector<int> p = {1, 2, 3};
    int count = 0;
    do {
        ++count;
    } while (next_permutation(all(p)));
    assert(count == 6);
    assert((p == vector<int>{1, 2, 3})); // wraps back to sorted

    vector<int> a = {9, 1, 7, 3, 5, 2, 8};
    int k = 3; // 0-indexed 3rd smallest (value 5)
    nth_element(a.begin(), a.begin() + k, a.end());
    assert(a[k] == 5);
    for (int i = 0; i < k; ++i) assert(a[i] <= a[k]);
    for (size_t i = k + 1; i < a.size(); ++i) assert(a[i] >= a[k]);

    cout << "permutations_and_nth_element tests passed\n";
    return 0;
}
