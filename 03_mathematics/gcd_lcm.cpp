/*
    Algorithm: GCD and LCM (Euclidean Algorithm)

    Description:
    Computes the Greatest Common Divisor (GCD) and Least Common Multiple (LCM)
    of two integers using the Euclidean algorithm.

    When to Use:
    - Simplifying fractions, checking coprimality, Diophantine equations, LCM queries.

    Time Complexity: O(log(min(a, b)))
    Space Complexity: O(1)

    Edge Cases & Notes:
    - gcd(0, 0) = 0, gcd(a, 0) = |a|.
    - Always compute lcm(a, b) as `(a / gcd(a, b)) * b` to avoid intermediate overflow!
    - C++17 provides `std::gcd` and `std::lcm` in `<numeric>`.

    Related: 03_mathematics/extended_euclidean.cpp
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

ll gcd_ll(ll a, ll b) {
    a = llabs(a);
    b = llabs(b);
    while (b != 0) {
        a %= b;
        swap(a, b);
    }
    return a;
}

ll lcm_ll(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    return (llabs(a) / gcd_ll(a, b)) * llabs(b);
}

int main() {
    assert(gcd_ll(48, 18) == 6);
    assert(gcd_ll(-48, 18) == 6);
    assert(gcd_ll(0, 7) == 7);
    assert(gcd_ll(0, 0) == 0);

    assert(lcm_ll(12, 18) == 36);
    assert(lcm_ll(0, 5) == 0);
    assert(__gcd(48LL, 18LL) == 6);
    assert(lcm(12LL, 18LL) == 36);

    cout << "gcd_lcm tests passed\n";
    return 0;
}
