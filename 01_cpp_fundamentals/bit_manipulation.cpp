/*
    Topic: Bit Manipulation

    Description:
    Core bitwise operations, GCC/Clang compiler builtins (__builtin_popcountll,
    __builtin_clzll, __builtin_ctzll), and common bit-twiddling idioms.

    When to Use:
    - Checking/setting/toggling bits, parity checks, power-of-two checks.
    - Bitmask DP, Fenwick trees (x & -x), fast log2 floor/ceil.

    Time Complexity: O(1) per bitwise operation.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - __builtin_clz(0) and __builtin_ctz(0) are UNDEFINED BEHAVIOR! Always guard x == 0.
    - Always use 1ULL << k when k >= 31 (1 << k overflows 32-bit signed int).
    - In C++20, <bit> provides std::popcount, std::countl_zero, std::countr_zero, std::bit_width.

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

inline bool has_bit(uint64_t mask, int i) { return isON(mask, i); }
inline uint64_t set_bit(uint64_t mask, int i) { return ON(mask, i); }
inline uint64_t clear_bit(uint64_t mask, int i) { return OFF(mask, i); }
inline uint64_t toggle_bit(uint64_t mask, int i) { return mask ^ (1ULL << i); }

inline uint64_t lowest_set_bit(uint64_t x) { return x & (~x + 1); } // x & -x
inline uint64_t clear_lowest_set_bit(uint64_t x) { return x & (x - 1); }

inline int popcount64(uint64_t x) { return __builtin_popcountll(x); }

inline int floor_log2(uint64_t x) {
    assert(x > 0);
    return 63 - __builtin_clzll(x);
}

inline int ctz64(uint64_t x) {
    assert(x > 0);
    return __builtin_ctzll(x);
}

int main() {
    uint64_t m = 0;
    m = set_bit(m, 3);
    m = set_bit(m, 40);
    assert(has_bit(m, 3) && has_bit(m, 40) && !has_bit(m, 2));
    assert(popcount64(m) == 2);
    assert(ctz64(m) == 3);
    assert(floor_log2(m) == 40);

    m = toggle_bit(m, 3);
    assert(!has_bit(m, 3));
    assert(is_power_of_two(m));

    m = clear_bit(m, 40);
    assert(m == 0);
    assert(!is_power_of_two(0));

    assert(lowest_set_bit(12) == 4);
    assert(clear_lowest_set_bit(12) == 8);

    cout << "bit_manipulation tests passed\n";
    return 0;
}
