/*
    Algorithm: Inclusion-Exclusion Principle (PIE)

    Description:
    Computes the size of the union of sets by alternating signs over intersections:
    |A_1 U ... U A_k| = sum |A_i| - sum |A_i \cap A_j| + ...
    Demonstrated with:
    1. Counting integers in [1, N] coprime to X (using prime factors of X).
    2. Derangements D(n): permutations with no fixed points.

    When to Use:
    - Counting elements avoiding a set of forbidden properties (k <= 20).

    Time Complexity: O(2^k) for k prime factors/properties; O(N) for derangements.
    Space Complexity: O(k) or O(N).

    Edge Cases & Notes:
    - Number of distinct prime factors of X <= 10^9 is at most 9 (2^9 = 512).
    - D(0) = 1, D(1) = 0, D(2) = 1, D(3) = 2, D(4) = 9.

    Related: 03_mathematics/mobius_function.cpp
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

// Count integers in [1, n] coprime to x
ll count_coprime_upto(ll n, ll x) {
    vector<ll> primes;
    for (ll p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            primes.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) primes.push_back(x);

    int k = static_cast<int>(primes.size());
    ll ans = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
        ll prod = 1;
        int bits = 0;
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                prod *= primes[i];
                ++bits;
            }
        }
        if (bits % 2 == 0) ans += n / prod;
        else ans -= n / prod;
    }
    return ans;
}

vector<ll> derangements(int n, ll mod) {
    vector<ll> D(n + 1, 0);
    D[0] = 1 % mod;
    if (n >= 1) D[1] = 0;
    for (int i = 2; i <= n; ++i) {
        D[i] = (i - 1) * ((D[i - 1] + D[i - 2]) % mod) % mod;
    }
    return D;
}

int main() {
    ll brute = 0;
    for (int i = 1; i <= 100; ++i) {
        if (__gcd(i, 30) == 1) ++brute;
    }
    assert(count_coprime_upto(100, 30) == brute);

    auto D = derangements(5, 1000000007LL);
    assert((D == vector<ll>{1, 0, 1, 2, 9, 44}));

    cout << "inclusion_exclusion tests passed\n";
    return 0;
}
