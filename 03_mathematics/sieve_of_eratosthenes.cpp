/*
    Algorithm: Sieve of Eratosthenes & Segmented Sieve

    Description:
    Classic Sieve of Eratosthenes for primes up to N, plus Segmented Sieve
    for finding all primes in an interval [L, R] where R <= 10^12 and R - L <= 10^6.

    When to Use:
    - Classic sieve: N <= 10^7.
    - Segmented sieve: Primes in [L, R] with large R.

    Time Complexity:
    - Classic: O(N log log N)
    - Segmented: O((R - L + 1) log log R + sqrt(R) log log sqrt(R))

    Space Complexity: O(N) classic, O(R - L + sqrt(R)) segmented.

    Edge Cases & Notes:
    - Handle L <= 1 carefully in segmented sieve (1 is not prime!).
    - Start marking multiples of prime p at `max(p * p, ceil(L / p) * p)`.

    Related: 03_mathematics/linear_sieve.cpp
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

vector<int> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    if (n >= 0) is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;
    for (int i = 2; 1LL * i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) primes.push_back(i);
    }
    return primes;
}

vector<ll> segmented_sieve(ll L, ll R) {
    if (R < 2 || L > R) return {};
    L = max(L, 2LL);
    ll lim = static_cast<ll>(sqrt(static_cast<double>(R))) + 1;
    vector<int> base_primes = sieve(static_cast<int>(lim));

    int len = static_cast<int>(R - L + 1);
    vector<bool> is_prime(len, true);

    for (ll p : base_primes) {
        ll start = max(p * p, ((L + p - 1) / p) * p);
        for (ll j = start; j <= R; j += p) {
            is_prime[static_cast<size_t>(j - L)] = false;
        }
    }

    vector<ll> res;
    for (int i = 0; i < len; ++i) {
        if (is_prime[i]) res.push_back(L + i);
    }
    return res;
}

int main() {
    auto p100 = sieve(100);
    assert(p100.size() == 25 && p100.back() == 97);

    auto seg = segmented_sieve(10, 30);
    assert((seg == vector<ll>{11, 13, 17, 19, 23, 29}));
    assert((segmented_sieve(1, 5) == vector<ll>{2, 3, 5}));

    cout << "sieve_of_eratosthenes tests passed\n";
    return 0;
}
