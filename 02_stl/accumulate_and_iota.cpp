/*
    Topic: std::accumulate, std::partial_sum, std::iota

    Description:
    Numeric STL helpers from <numeric>:
    - std::iota: fills range with sequentially increasing values.
    - std::accumulate: folds range with sum or custom binary op.
    - std::partial_sum: computes prefix sums in O(N).

    When to Use:
    - Initializing permutation indices `0..N-1` (`iota`).
    - Computing array sums or prefix sums cleanly.

    Time Complexity: O(N).
    Space Complexity: O(1) auxiliary (O(N) for output of partial_sum).

    Edge Cases & Notes:
    - CRITICAL: `std::accumulate(v.begin(), v.end(), 0)` uses `int` as the accumulator!
      If the sum exceeds 2e9, it OVERFLOWS even if assigned to `long long`!
      ALWAYS pass `0LL` as the third argument: `std::accumulate(v.begin(), v.end(), 0LL)`.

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
    vector<int> idx(5);
    iota(all(idx), 0);
    assert((idx == vector<int>{0, 1, 2, 3, 4}));

    vector<int> big = {1000000000, 1000000000, 1000000000};
    ll total = accumulate(all(big), 0LL);
    assert(total == 3000000000LL);

    vector<int> a = {2, 3, 5, 7};
    vector<ll> pref(a.size());
    partial_sum(all(a), pref.begin(), plus<ll>());
    assert((pref == vector<ll>{2, 5, 10, 17}));

    cout << "accumulate_and_iota tests passed\n";
    return 0;
}
