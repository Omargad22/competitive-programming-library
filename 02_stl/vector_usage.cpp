/*
    Topic: std::vector

    Description:
    Dynamic contiguous array in C++ STL: initialization, reserve(), emplace_back(),
    2D vectors, and memory management.

    When to Use:
    - Default sequence container in 95% of CP problems (cache-friendly, O(1) random access).

    Time Complexity:
    - Access: O(1)
    - push_back / emplace_back: O(1) amortized
    - insert / erase in middle: O(N)

    Space Complexity: O(N)

    Edge Cases & Notes:
    - Avoid `vector<vector<int>>` of size 10^6 x 1 if memory/cache matters; flatten or
      use CSR/array of vectors when possible.
    - `vector<bool>` is a bit-packed specialization (not a real container of bool&);
      prefer `vector<uint8_t>` or `std::bitset` when speed or references are needed.
    - Resizing/pushing invalidates iterators and pointers to elements.

    Related: 02_stl/unique_and_erase.cpp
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
    vector<int> v;
    v.reserve(100);
    for (int i = 0; i < 10; ++i) v.push_back(i * i);
    assert(v.size() == 10 && v.capacity() >= 100);

    // 2D grid initialization: R x C filled with -1
    int R = 3, C = 4;
    vector<vector<int>> grid(R, vector<int>(C, -1));
    grid[1][2] = 42;
    assert(grid[1][2] == 42 && grid[0][0] == -1);

    // O(1) unordered erase by swapping with back
    vector<int> a = {10, 20, 30, 40};
    swap(a[1], a.back());
    a.pop_back();
    assert(a.size() == 3 && a[1] == 40);

    cout << "vector_usage tests passed\n";
    return 0;
}
