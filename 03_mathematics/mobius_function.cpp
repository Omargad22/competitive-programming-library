/*
    Algorithm: Mobius Function (mu) & Mobius Inversion

    Description:
    Computes mu[1..N] via Linear Sieve in O(N):
      mu(1) = 1
      mu(n) = 0 if n has a squared prime factor
      mu(n) = (-1)^k if n is a product of k distinct primes.
    Identity: sum_{d | n} mu(d) = [n == 1].

    When to Use:
    - Counting coprime pairs/tuples: sum_{1<=i,j<=n} [gcd(i,j)==1] = sum_{d=1..n} mu(d) * floor(n/d)^2.
    - GCD convolution / Mobius inversion on multiplicative functions.

    Time Complexity: O(N) precomputation, O(sqrt(N)) query with harmonic lemma.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Combine with prefix sums of `mu` and harmonic lemma (floor(n/d) takes O(sqrt(n)) values)
      for O(sqrt(n)) queries.

    Related: 03_mathematics/linear_sieve.cpp, 03_mathematics/euler_totient.cpp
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

vector<int> mobius_sieve(int n) {
    vector<int> mu(n + 1, 0), primes;
    vector<bool> is_comp(n + 1, false);
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!is_comp[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if (1LL * i * p > n) break;
            is_comp[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            } else {
                mu[i * p] = -mu[i];
            }
        }
    }
    return mu;
}

// Count pairs (x, y) in [1, n] x [1, m] with __gcd(x, y) == 1 in O(min(n, m))
ll count_coprime_pairs(int n, int m, const vector<int>& mu) {
    int lim = min(n, m);
    ll ans = 0;
    for (int d = 1; d <= lim; ++d) {
        ans += 1LL * mu[d] * (n / d) * (m / d);
    }
    return ans;
}

int main() {
    auto mu = mobius_sieve(50);
    assert(mu[1] == 1 && mu[2] == -1 && mu[4] == 0 && mu[6] == 1 && mu[30] == -1);

    // Brute-force check for coprime pairs in [1..10] x [1..12]
    ll brute = 0;
    for (int i = 1; i <= 10; ++i)
        for (int j = 1; j <= 12; ++j)
            if (__gcd(i, j) == 1) ++brute;
    assert(count_coprime_pairs(10, 12, mu) == brute);

    cout << "mobius_function tests passed\n";
    return 0;
}
