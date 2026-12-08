/*
    Algorithm: Nim Game, Mex, Grundy Numbers, Sprague-Grundy Theorem, and Game DP

    Description:
    1. Nim Game: First player wins iff XOR of all pile sizes != 0.
    2. Mex & Grundy Numbers (Sprague-Grundy Theorem): Any impartial game state
       is equivalent to a Nim pile of size `G(state) = mex({G(next_state)})`.
       Sum of independent games has Grundy number `G_1 ^ G_2 ^ ... ^ G_k`.
    3. Winning/Losing States (Game DP): A state is Winning (W) iff at least one
       reachable next state is Losing (L).

    When to Use:
    - Impartial two-player games with normal play convention (last move wins).

    Time Complexity: O(States * Transitions) for Grundy DP; O(N) for Nim.
    Space Complexity: O(States).

    Edge Cases & Notes:
    - Terminal state (no moves) has Grundy number 0 (Losing).
    - Misere Nim (last player to move LOSES): if all piles <= 1, flip parity;
      otherwise identical to normal Nim!

    Related: 04_number_systems_and_bitmask/xor_tricks.cpp
*/

#include <cassert>
#include <iostream>
#include <unordered_set>
#include <vector>

bool nim_first_wins(const std::vector<int>& piles) {
    int xr = 0;
    for (int p : piles) xr ^= p;
    return xr != 0;
}

int mex(const std::vector<int>& vals) {
    std::vector<bool> seen(vals.size() + 1, false);
    for (int v : vals) {
        if (0 <= v && v <= static_cast<int>(vals.size())) seen[v] = true;
    }
    int m = 0;
    while (seen[m]) ++m;
    return m;
}

// Example: Subtraction game where you can remove any amount in `moves` from a pile
std::vector<int> compute_grundy(int max_n, const std::vector<int>& moves) {
    std::vector<int> g(max_n + 1, 0);
    for (int i = 1; i <= max_n; ++i) {
        std::vector<int> nxt;
        for (int m : moves) {
            if (i >= m) nxt.push_back(g[i - m]);
        }
        g[i] = mex(nxt);
    }
    return g;
}

int main() {
    assert(nim_first_wins({3, 4, 5}));
    assert(!nim_first_wins({1, 2, 3})); // 1 ^ 2 ^ 3 == 0

    // Subtraction game with moves {1, 2, 3}: g[n] = n % 4
    auto g = compute_grundy(20, {1, 2, 3});
    for (int i = 0; i <= 20; ++i) assert(g[i] == i % 4);

    // Combined game of piles {5, 6} with moves {1, 2, 3}: g[5]=1, g[6]=2 -> 1^2 != 0 (Win)
    assert((g[5] ^ g[6]) != 0);
    // Combined game of piles {5, 9}: g[5]=1, g[9]=1 -> 1^1 == 0 (Lose)
    assert((g[5] ^ g[9]) == 0);

    std::cout << "nim_and_sprague_grundy tests passed\n";
    return 0;
}
