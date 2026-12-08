/*
    Algorithm: Pigeonhole Principle (Zero-Sum Subarray Modulo N)

    Description:
    Given N integers, there ALWAYS exists a non-empty contiguous subarray whose
    sum is divisible by N (by Pigeonhole Principle on the N+1 prefix sums mod N).

    When to Use:
    - Existence proofs, guaranteed subarray mod N, birthday-paradox style bounds.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Normalize negative prefix sums modulo N: `((sum % N) + N) % N`.
    - Prefix sum 0 at index 0 handles subarrays starting at index 0.

    Related: 03_mathematics/inclusion_exclusion.cpp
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

// Returns 0-based inclusive range [l, r] whose sum is divisible by n
pair<int, int> find_divisible_subarray(const vector<ll>& a) {
    int n = static_cast<int>(a.size());
    assert(n > 0);
    vector<int> first_seen(n, -1);
    first_seen[0] = 0; // prefix length 0
    ll pref = 0;
    for (int i = 0; i < n; ++i) {
        pref = ((pref + a[i]) % n + n) % n;
        if (first_seen[pref] != -1) {
            return {first_seen[pref], i};
        }
        first_seen[pref] = i + 1;
    }
    return {-1, -1}; // unreachable by Pigeonhole Principle
}

int main() {
    vector<ll> a = {4, 7, -2, 9, 1};
    auto [l, r] = find_divisible_subarray(a);
    assert(l >= 0 && l <= r);
    ll s = 0;
    for (int i = l; i <= r; ++i) s += a[i];
    assert(s % static_cast<ll>(a.size()) == 0);

    cout << "pigeonhole_principle tests passed\n";
    return 0;
}
