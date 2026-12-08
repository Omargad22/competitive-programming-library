/*
    Algorithm: Modular Arithmetic (ModInt)

    Description:
    A clean, zero-overhead ModInt<MOD> wrapper for arithmetic modulo a prime
    (typically 10^9 + 7 or 998244353), supporting +, -, *, /, pow, and inv.

    When to Use:
    - Any counting, combinatorics, or DP problem requiring answers modulo MOD.

    Time Complexity:
    - +, -, *: O(1)
    - pow, inv, /: O(log MOD)

    Space Complexity: O(1)

    Edge Cases & Notes:
    - `inv()` and `/` assume MOD is prime (uses Fermat's Little Theorem).
    - Constructor safely normalizes negative values: `v % MOD` then `+ MOD` if `< 0`.
    - Multiplication casts to `uint64_t` to avoid 32-bit overflow.

    Related: 03_mathematics/combinatorics_ncr_npr.cpp
*/

#include <cassert>
#include <cstdint>
#include <iostream>

template <uint32_t MOD>
struct ModInt {
    uint32_t v;

    ModInt(long long x = 0) {
        long long m = x % static_cast<long long>(MOD);
        if (m < 0) m += MOD;
        v = static_cast<uint32_t>(m);
    }

    ModInt& operator+=(const ModInt& o) {
        v += o.v;
        if (v >= MOD) v -= MOD;
        return *this;
    }
    ModInt& operator-=(const ModInt& o) {
        v = (v >= o.v) ? (v - o.v) : (v + MOD - o.v);
        return *this;
    }
    ModInt& operator*=(const ModInt& o) {
        v = static_cast<uint32_t>(static_cast<uint64_t>(v) * o.v % MOD);
        return *this;
    }
    ModInt pow(long long e) const {
        ModInt res(1), base(*this);
        while (e > 0) {
            if (e & 1) res *= base;
            base *= base;
            e >>= 1;
        }
        return res;
    }
    ModInt inv() const {
        assert(v != 0);
        return pow(MOD - 2);
    }
    ModInt& operator/=(const ModInt& o) { return *this *= o.inv(); }

    friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
    friend bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
    friend bool operator!=(const ModInt& a, const ModInt& b) { return a.v != b.v; }
};

using mint = ModInt<1000000007>;

int main() {
    mint a = 1000000000;
    mint b = 1000000000;
    assert((a + b).v == 999999993);
    assert((mint(3) - mint(10)).v == 1000000000);
    assert((mint(6) / mint(2)).v == 3);
    assert((mint(1) / mint(2) * mint(2)).v == 1);
    assert(mint(2).pow(10).v == 1024);

    std::cout << "modular_arithmetic tests passed\n";
    return 0;
}
