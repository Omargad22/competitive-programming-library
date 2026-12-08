/*
    Algorithm: Divisor Generation, Number of Divisors (tau), Sum of Divisors (sigma)

    Description:
    1. Enumerating all divisors of n in O(sqrt(n)) (sorted).
    2. Computing number of divisors tau(n) and sum of divisors sigma(n).
    3. Sieve for divisor counts/sums for all 1..N in O(N log N).

    When to Use:
    - Iterating over divisors of n (note: max divisors for n <= 10^9 is 1344,
      for n <= 10^18 is ~103680).

    Time Complexity: O(sqrt(N)) single, O(N log N) sieve.
    Space Complexity: O(d(N)) single, O(N) sieve.

    Edge Cases & Notes:
    - Avoid pushing `d` twice when `d * d == n`.

    Related: 03_mathematics/prime_factorization.cpp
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

vector<ll> get_divisors(ll n) {
    vector<ll> small, large;
    for (ll d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            small.push_back(d);
            if (d * d != n) large.push_back(n / d);
        }
    }
    reverse(all(large));
    small.insert(small.end(), all(large));
    return small;
}

ll count_divisors(ll n) {
    ll ans = 1;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; ++e; }
            ans *= (e + 1);
        }
    }
    if (n > 1) ans *= 2;
    return ans;
}

ll sum_divisors(ll n) {
    ll ans = 1;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            ll term = 1, cur = 1;
            while (n % p == 0) {
                n /= p;
                cur *= p;
                term += cur;
            }
            ans *= term;
        }
    }
    if (n > 1) ans *= (1 + n);
    return ans;
}

int main() {
    auto d12 = get_divisors(12);
    assert((d12 == vector<ll>{1, 2, 3, 4, 6, 12}));
    assert(count_divisors(36) == 9);
    assert(sum_divisors(12) == 28);
    assert(get_divisors(1) == vector<ll>{1});

    cout << "divisors tests passed\n";
    return 0;
}
