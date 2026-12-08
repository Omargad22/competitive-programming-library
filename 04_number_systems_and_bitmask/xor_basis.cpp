/*
    Algorithm: Linear XOR Basis (Gaussian Elimination over GF(2))

    Description:
    Maintains a basis of at most B <= 62 vectors over GF(2) supporting:
    - insert(x): adds x to the span in O(B).
    - can_form(x): checks if x is a subset XOR of inserted numbers.
    - max_xor(initial): maximum value of (initial ^ subset_xor).
    - kth_xor(k): k-th smallest distinct XOR value (0-indexed, including 0).

    When to Use:
    - Subset XOR maximization, counting distinct subset XORs (2^rank),
      checking if target XOR is achievable, k-th smallest XOR.

    Time Complexity: O(B) per operation (B = 30 or 60).
    Space Complexity: O(B).

    Edge Cases & Notes:
    - For `kth_xor`, reduce the basis to Row Reduced Echelon Form (RREF) or normalize
      so that higher basis vectors don't have bits at lower pivot positions.
    - `k` is 0-indexed: `k = 0` returns `0` (empty subset). Max `k` is `(1ULL << rank) - 1`.

    Related: 03_mathematics/gaussian_elimination.cpp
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

template <int B = 60>
struct XorBasis {
    uint64_t basis[B] = {};
    int rank = 0;

    bool insert(uint64_t x) {
        for (int i = B - 1; i >= 0; --i) {
            if (!((x >> i) & 1ULL)) continue;
            if (!basis[i]) {
                basis[i] = x;
                ++rank;
                return true;
            }
            x ^= basis[i];
        }
        return false;
    }

    bool can_form(uint64_t x) const {
        for (int i = B - 1; i >= 0; --i) {
            if ((x >> i) & 1ULL) {
                if (!basis[i]) return false;
                x ^= basis[i];
            }
        }
        return true;
    }

    uint64_t max_xor(uint64_t res = 0) const {
        for (int i = B - 1; i >= 0; --i) {
            if ((res ^ basis[i]) > res) res ^= basis[i];
        }
        return res;
    }

    // 0-indexed k-th smallest distinct XOR (0 <= k < (1ULL << rank))
    uint64_t kth_xor(uint64_t k) const {
        assert(k < (1ULL << rank));
        // Build reduced echelon basis
        uint64_t rref[B];
        for (int i = 0; i < B; ++i) rref[i] = basis[i];
        for (int i = 0; i < B; ++i) {
            if (!rref[i]) continue;
            for (int j = i + 1; j < B; ++j) {
                if ((rref[j] >> i) & 1ULL) rref[j] ^= rref[i];
            }
        }
        uint64_t ans = 0;
        int bit = 0;
        for (int i = 0; i < B; ++i) {
            if (rref[i]) {
                if ((k >> bit) & 1ULL) ans ^= rref[i];
                ++bit;
            }
        }
        return ans;
    }
};

int main() {
    XorBasis<30> xb;
    xb.insert(3); // 011
    xb.insert(5); // 101
    xb.insert(6); // 110 (= 3 ^ 5)
    assert(xb.rank == 2);
    assert(xb.can_form(6));
    assert(!xb.can_form(4));
    assert(xb.max_xor() == 6);

    // Distinct XORs: {0, 3, 5, 6}
    assert(xb.kth_xor(0) == 0);
    assert(xb.kth_xor(1) == 3);
    assert(xb.kth_xor(2) == 5);
    assert(xb.kth_xor(3) == 6);

    cout << "xor_basis tests passed\n";
    return 0;
}
