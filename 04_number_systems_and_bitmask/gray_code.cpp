/*
    Algorithm: Gray Code & Inverse Gray Code

    Description:
    Gray code orders 0 .. 2^n - 1 such that any two consecutive numbers (and wraparound)
    differ by exactly 1 bit:
      gray(i) = i ^ (i >> 1)
    Inverse Gray code recovers i from gray(i) in O(log(bits)) via prefix XOR.

    When to Use:
    - Generating all subsets while flipping only 1 element per step (O(1) incremental update).
    - Towers of Hanoi / Hamiltonian cycle on hypercube Q_n.

    Time Complexity: O(1) for gray(i), O(log W) for inverse.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Use `uint64_t` for n > 30.

    Related: 04_number_systems_and_bitmask/bitmask_basics.cpp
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

uint64_t to_gray(uint64_t n) {
    return Gray(n);
}

uint64_t from_gray(uint64_t g) {
    uint64_t n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}

int main() {
    int bits = 4;
    int lim = 1 << bits;
    for (int i = 0; i < lim; ++i) {
        uint64_t g1 = to_gray(i);
        uint64_t g2 = to_gray((i + 1) % lim);
        assert(__builtin_popcountll(g1 ^ g2) == 1);
        assert(from_gray(g1) == static_cast<uint64_t>(i));
    }

    cout << "gray_code tests passed\n";
    return 0;
}
