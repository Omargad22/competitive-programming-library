/*
    Algorithm: Linear Sieve & Smallest Prime Factor (SPF)

    Description:
    Computes all primes up to N and the Smallest Prime Factor (spf[x]) for every
    integer x in [2, N] in strictly O(N) time by visiting each composite once via
    its smallest prime factor.

    When to Use:
    - Fast O(log N) prime factorization of many numbers up to N <= 10^7.
    - Computing multiplicative functions (phi, mu, sigma, tau) in O(N).

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - spf[0] = spf[1] = 0.
    - Break condition `i % p == 0` ensures each composite is marked only by its SPF.

    Related: 03_mathematics/prime_factorization.cpp, 03_mathematics/mobius_function.cpp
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

struct LinearSieve {
    int n;
    vector<int> spf;
    vector<int> primes;

    explicit LinearSieve(int max_n) : n(max_n), spf(max_n + 1, 0) {
        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || 1LL * i * p > n) break;
                spf[i * p] = p;
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && spf[x] == x; }

    vector<int> factorize_spf(int x) const {
        vector<int> factors;
        while (x > 1) {
            factors.push_back(spf[x]);
            x /= spf[x];
        }
        return factors;
    }
};

int main() {
    LinearSieve ls(100);
    assert(ls.primes.size() == 25);
    assert(ls.is_prime(97) && !ls.is_prime(1) && !ls.is_prime(91));
    assert((ls.factorize_spf(60) == vector<int>{2, 2, 3, 5}));

    cout << "linear_sieve tests passed\n";
    return 0;
}
