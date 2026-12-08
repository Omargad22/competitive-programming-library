/*
    Algorithm: Submask and Supermask Enumeration

    Description:
    1. Enumerating all submasks `s` of a given `mask` in descending order:
       `for (int s = mask; ; s = (s - 1) & mask)`
       Iterating over all masks and all their submasks takes O(3^n) total!
    2. Enumerating all supermasks `s` of `mask` within `n` bits:
       `for (int s = mask; s < (1 << n); s = (s + 1) | mask)`

    When to Use:
    - Subset DP transitions where we split `mask` into `sub` and `mask ^ sub` (n <= 15 => 3^15 = 1.4e7).

    Time Complexity: O(3^n) across all masks and submasks; O(2^popcount(mask)) for one mask.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Remember to break after processing `s == 0` in submask enumeration (otherwise `(0 - 1) & mask == mask` loops forever!).

    Related: 04_number_systems_and_bitmask/sos_dp.cpp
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
    int mask = 0b1011; // 3 bits set => 2^3 = 8 submasks
    vector<int> subs;
    for (int s = mask; ; s = (s - 1) & mask) {
        subs.push_back(s);
        if (s == 0) break;
    }
    assert(subs.size() == 8);
    assert(subs.front() == 0b1011 && subs.back() == 0);

    // Supermasks of 0b101 in 4 bits => 1 bit free => 2^1 = 2 supermasks
    int n = 4, base = 0b1010;
    vector<int> sups;
    for (int s = base; s < (1 << n); s = (s + 1) | base) {
        sups.push_back(s);
    }
    // 0b1010 has 2 zero bits => 2^2 = 4 supermasks
    assert(sups.size() == 4);
    assert((sups == vector<int>{0b1010, 0b1011, 0b1110, 0b1111}));

    cout << "submask_and_supermask_enumeration tests passed\n";
    return 0;
}
