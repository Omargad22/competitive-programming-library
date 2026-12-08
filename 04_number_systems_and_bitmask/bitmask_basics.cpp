/*
    Topic: Bitmask Basics

    Description:
    Representing subsets of {0, ..., n-1} as integers in [0, 2^n - 1],
    set operations (union, intersection, complement, difference), and iterating
    over set bits in O(popcount).

    When to Use:
    - Subset brute force for n <= 20.
    - Bitmask DP for n <= 20.

    Time Complexity: O(2^n) to iterate all masks, O(popcount(mask)) to iterate set bits.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Use `1ULL << n` when `n >= 31` to avoid 32-bit signed overflow.
    - `for (int m = mask; m > 0; m &= m - 1)` iterates only set bits via `__builtin_ctz(m)`.

    Related: 01_cpp_fundamentals/bit_manipulation.cpp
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
    int n = 4;
    int all = (1 << n) - 1;
    int A = (1 << 0) | (1 << 2); // {0, 2}
    int B = (1 << 1) | (1 << 2); // {1, 2}

    assert((A | B) == ((1 << 0) | (1 << 1) | (1 << 2))); // union
    assert((A & B) == (1 << 2));                         // intersection
    assert((A & ~B) == (1 << 0));                        // difference A \ B
    assert((all ^ A) == ((1 << 1) | (1 << 3)));          // complement

    // Iterate set bits of A in O(popcount(A))
    vector<int> elems;
    for (int m = A; m > 0; m &= (m - 1)) {
        elems.push_back(__builtin_ctz(m));
    }
    assert((elems == vector<int>{0, 2}));

    cout << "bitmask_basics tests passed\n";
    return 0;
}
