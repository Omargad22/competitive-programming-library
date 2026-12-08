/*
    Topic: Useful C++ Tricks

    Description:
    Practical C++17 idioms for competitive programming: std::clamp, std::exchange,
    ceil_div for positive/negative integers, chmin/chmax helpers, and std::all_of/any_of.

    When to Use:
    - Clean DP transitions (`chmin`, `chmax`).
    - Exact integer ceiling division without floating-point precision errors.

    Time Complexity: O(1) for scalar helpers; O(N) for range predicates.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - `(a + b - 1) / b` ONLY works for `a >= 0, b > 0` and can overflow `a + b`.
      Safer positive ceil_div: `a / b + (a % b != 0)` (or handle signs explicitly).
    - Never use `std::pow` for integer powers (precision issues); use binary exponentiation.

    Related: 03_mathematics/integer_sqrt.cpp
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

template <class T>
bool chmin(T& a, const T& b) {
    return b < a ? (a = b, true) : false;
}

template <class T>
bool chmax(T& a, const T& b) {
    return a < b ? (a = b, true) : false;
}

ll ceil_div(ll a, ll b) {
    assert(b != 0);
    ll q = a / b;
    ll r = a % b;
    if (r != 0 && ((r > 0) == (b > 0))) ++q;
    return q;
}

ll floor_div(ll a, ll b) {
    assert(b != 0);
    ll q = a / b;
    ll r = a % b;
    if (r != 0 && ((r > 0) != (b > 0))) --q;
    return q;
}

int main() {
    int x = 10;
    assert(chmin(x, 7) && x == 7);
    assert(!chmin(x, 9) && x == 7);
    assert(chmax(x, 12) && x == 12);

    assert(ceil_div(7, 3) == 3);
    assert(ceil_div(-7, 3) == -2);
    assert(floor_div(-7, 3) == -3);
    assert(floor_div(7, -3) == -3);

    assert(clamp(15, 0, 10) == 10);

    int prev = exchange(x, 99);
    assert(prev == 12 && x == 99);

    vector<int> v = {2, 4, 6};
    assert(all_of(all(v), [](int e) { return e % 2 == 0; }));

    cout << "useful_cpp_tricks tests passed\n";
    return 0;
}
