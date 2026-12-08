/*
    Algorithm: String Hashing (Double Polynomial Rolling Hash)

    Description:
    Computes O(1) substring hashes over [l, r] using two independent prime moduli
    (10^9 + 7 and 10^9 + 9) and randomized bases to make hash collisions negligible.

    When to Use:
    - O(1) substring equality checks, palindrome checks (with reversed hash),
      binary search + hash for LCP / lexicographical comparison.

    Time Complexity: O(N) build, O(1) per substring hash query.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Always use double hashing (two moduli) in contests with anti-hash tests (like Codeforces)!
    - Randomize base at runtime using `steady_clock` so deterministic hacks fail.
    - Never use `0` as character value (use `s[i] - 'a' + 1` or `s[i] + 1`).

    Related: 08_string_algorithms/kmp_and_z_algorithm.cpp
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

struct DoubleHash {
    static constexpr uint64_t M1 = 1000000007ULL;
    static constexpr uint64_t M2 = 1000000009ULL;

    uint64_t B1, B2;
    vector<uint64_t> p1, p2, h1, h2;

    explicit DoubleHash(const string& s) {
        static mt19937_64 rng(
            static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count()));
        B1 = uniform_int_distribution<uint64_t>(257, 1000000000ULL)(rng);
        B2 = uniform_int_distribution<uint64_t>(257, 1000000000ULL)(rng);

        int n = static_cast<int>(s.size());
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            uint64_t c = static_cast<unsigned char>(s[i]) + 1;
            p1[i + 1] = p1[i] * B1 % M1;
            p2[i + 1] = p2[i] * B2 % M2;
            h1[i + 1] = (h1[i] * B1 + c) % M1;
            h2[i + 1] = (h2[i] * B2 + c) % M2;
        }
    }

    // 0-based inclusive [l, r]
    uint64_t get(int l, int r) const {
        assert(0 <= l && l <= r);
        uint64_t x1 = (h1[r + 1] + M1 - h1[l] * p1[r - l + 1] % M1) % M1;
        uint64_t x2 = (h2[r + 1] + M2 - h2[l] * p2[r - l + 1] % M2) % M2;
        return (x1 << 32) | x2;
    }
};

int main() {
    DoubleHash dh("abacaba");
    assert(dh.get(0, 2) == dh.get(4, 6)); // "aba" == "aba"
    assert(dh.get(0, 2) != dh.get(1, 3)); // "aba" != "bac"

    cout << "string_hashing tests passed\n";
    return 0;
}
