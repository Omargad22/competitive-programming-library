/*
    Algorithm: Sum Over Subsets (SOS) DP

    Description:
    Given an array F[0 .. 2^N - 1], computes:
      1. Subsets sum:  G[mask] = sum_{sub subseteq mask} F[sub]
      2. Supersets sum: H[mask] = sum_{mask subseteq sup} F[sup]
    in O(N * 2^N) time instead of O(3^N).

    When to Use:
    - Bitwise AND / OR convolution, counting pairs with (a[i] & a[j]) == 0,
      or DP over subsets for N <= 22.

    Time Complexity: O(N * 2^N)
    Space Complexity: O(2^N)

    Edge Cases & Notes:
    - Outer loop over bit `i` from 0 to N - 1, inner loop over `mask` from 0 to (1<<N)-1.
    - Note that SOS DP is just the Zeta transform on the subset lattice; reversing the
      sign (`-=`) gives the Mobius transform (inverse SOS DP).

    Related: 04_number_systems_and_bitmask/submask_and_supermask_enumeration.cpp
*/

#include <cassert>
#include <iostream>
#include <vector>

std::vector<long long> sos_subsets(int n, std::vector<long long> f) {
    int lim = 1 << n;
    for (int i = 0; i < n; ++i) {
        for (int mask = 0; mask < lim; ++mask) {
            if (mask & (1 << i)) {
                f[mask] += f[mask ^ (1 << i)];
            }
        }
    }
    return f;
}

std::vector<long long> sos_supersets(int n, std::vector<long long> f) {
    int lim = 1 << n;
    for (int i = 0; i < n; ++i) {
        for (int mask = 0; mask < lim; ++mask) {
            if (!(mask & (1 << i))) {
                f[mask] += f[mask | (1 << i)];
            }
        }
    }
    return f;
}

int main() {
    int n = 4;
    std::vector<long long> f(1 << n);
    for (int i = 0; i < (1 << n); ++i) f[i] = i + 1;

    auto sub_sum = sos_subsets(n, f);
    auto sup_sum = sos_supersets(n, f);

    for (int mask = 0; mask < (1 << n); ++mask) {
        long long b_sub = 0, b_sup = 0;
        for (int x = 0; x < (1 << n); ++x) {
            if ((x & mask) == x) b_sub += f[x];
            if ((x & mask) == mask) b_sup += f[x];
        }
        assert(sub_sum[mask] == b_sub);
        assert(sup_sum[mask] == b_sup);
    }

    std::cout << "sos_dp tests passed\n";
    return 0;
}
