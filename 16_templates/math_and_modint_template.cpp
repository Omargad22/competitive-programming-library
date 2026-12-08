/*
    Template: Math & ModInt Template

    Description:
    Compact ModInt + precomputed factorials/nCr starter for combinatorics and
    number theory problems.

    When to Use:
    - Counting / combinatorics / modular arithmetic problems.

    Time Complexity: O(N) precomputation, O(1) nCr query.
    Space Complexity: O(N).
*/

#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

template <uint32_t MOD>
struct Mint {
    uint32_t v;
    Mint(long long x = 0) {
        long long m = x % static_cast<long long>(MOD);
        if (m < 0) m += MOD;
        v = static_cast<uint32_t>(m);
    }
    Mint& operator+=(const Mint& o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    Mint& operator-=(const Mint& o) { v = v >= o.v ? v - o.v : v + MOD - o.v; return *this; }
    Mint& operator*=(const Mint& o) { v = static_cast<uint32_t>(1ULL * v * o.v % MOD); return *this; }
    Mint pow(long long e) const {
        Mint r(1), b(*this);
        while (e) { if (e & 1) r *= b; b *= b; e >>= 1; }
        return r;
    }
    Mint inv() const { return pow(MOD - 2); }
    Mint& operator/=(const Mint& o) { return *this *= o.inv(); }
    friend Mint operator+(Mint a, const Mint& b) { return a += b; }
    friend Mint operator-(Mint a, const Mint& b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint& b) { return a *= b; }
    friend Mint operator/(Mint a, const Mint& b) { return a /= b; }
};

using mint = Mint<998244353>;

int main() {
    mint x = 5;
    assert((x / 5).v == 1);
    std::cout << "math_and_modint_template tests passed\n";
    return 0;
}
