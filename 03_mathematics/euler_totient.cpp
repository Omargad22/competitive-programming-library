/*
    Algorithm: Euler's Totient Function (Phi)

    Description:
    Computes phi(n), the count of integers in [1, n] coprime to n:
    1. Single phi(n) in O(sqrt(n)).
    2. Sieve phi[1..N] in O(N log log N) or O(N).

    When to Use:
    - Euler's theorem: a^phi(m) == 1 (mod m) when gcd(a, m) == 1.
    - Counting coprime pairs, power tower reductions (a^b mod m).

    Time Complexity: O(sqrt(N)) single, O(N log log N) sieve.
    Space Complexity: O(1) single, O(N) sieve.

    Edge Cases & Notes:
    - phi(1) = 1.
    - Divisor sum property: sum_{d | n} phi(d) = n.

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

ll phi_single(ll n) {
    ll res = n;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            res -= res / p;
        }
    }
    if (n > 1) res -= res / n;
    return res;
}

vector<int> phi_sieve(int n) {
    vector<int> phi(n + 1);
    iota(all(phi), 0);
    for (int i = 2; i <= n; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
    return phi;
}

int main() {
    assert(phi_single(1) == 1);
    assert(phi_single(9) == 6);
    assert(phi_single(12) == 4);

    auto phi = phi_sieve(50);
    for (int i = 1; i <= 50; ++i) {
        assert(phi[i] == phi_single(i));
    }

    cout << "euler_totient tests passed\n";
    return 0;
}
