/*
    Algorithm: Prime Factorization (Trial Division + Miller-Rabin & Pollard's Rho)

    Description:
    1. Trial division in O(sqrt(N)) for N <= 10^14.
    2. Deterministic 64-bit Miller-Rabin primality test + Pollard's Rho factorization
       for arbitrary 64-bit integers N <= 10^18.

    When to Use:
    - Single N <= 10^14 -> Trial division.
    - Single or multiple N up to 10^18 -> Miller-Rabin + Pollard's Rho.

    Time Complexity:
    - Trial division: O(sqrt(N))
    - Pollard's Rho: O(N^(1/4)) expected

    Space Complexity: O(log N) recursion / factor list.

    Edge Cases & Notes:
    - Handle n <= 1 and even numbers explicitly.
    - Uses `__int128` for overflow-free 64-bit modular multiplication.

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

using u64 = uint64_t;
using u128 = __uint128_t;

u64 mul_mod(u64 a, u64 b, u64 m) {
    return static_cast<u64>(static_cast<u128>(a) * b % m);
}

u64 pow_mod(u64 a, u64 e, u64 m) {
    u64 r = 1;
    a %= m;
    while (e) {
        if (e & 1) r = mul_mod(r, a, m);
        a = mul_mod(a, a, m);
        e >>= 1;
    }
    return r;
}

bool is_prime_64(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = __builtin_ctzll(d);
    d >>= s;
    // Deterministic bases for all 64-bit integers
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

u64 pollard_rho(u64 n) {
    if ((n & 1ULL) == 0) return 2;
    for (u64 c = 1; ; ++c) {
        auto f = [&](u64 x) { return (mul_mod(x, x, n) + c) % n; };
        u64 x = 2, y = 2, d = 1;
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = __gcd(diff, n);
        }
        if (d < n) return d;
    }
}

void factorize_64_rec(u64 n, vector<u64>& out) {
    if (n <= 1) return;
    if (is_prime_64(n)) {
        out.push_back(n);
        return;
    }
    u64 d = pollard_rho(n);
    factorize_64_rec(d, out);
    factorize_64_rec(n / d, out);
}

vector<pair<u64, int>> factorize_64(u64 n) {
    vector<u64> primes;
    factorize_64_rec(n, primes);
    sort(all(primes));
    vector<pair<u64, int>> res;
    for (u64 p : primes) {
        if (res.empty() || res.back().first != p) res.emplace_back(p, 1);
        else ++res.back().second;
    }
    return res;
}

vector<pair<ll, int>> factorize_trial(ll n) {
    vector<pair<ll, int>> res;
    for (ll d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            int cnt = 0;
            while (n % d == 0) {
                n /= d;
                ++cnt;
            }
            res.emplace_back(d, cnt);
        }
    }
    if (n > 1) res.emplace_back(n, 1);
    return res;
}

int main() {
    assert(is_prime_64(1000000007ULL));
    assert(is_prime_64(1000000000000000003ULL));
    assert(!is_prime_64(561ULL)); // Carmichael number

    auto f1 = factorize_trial(360);
    assert((f1 == vector<pair<ll, int>>{{2, 3}, {3, 2}, {5, 1}}));

    u64 big = 1000000007ULL * 1000000009ULL;
    auto f2 = factorize_64(big);
    assert((f2 == vector<pair<u64, int>>{{1000000007ULL, 1}, {1000000009ULL, 1}}));

    cout << "prime_factorization tests passed\n";
    return 0;
}
