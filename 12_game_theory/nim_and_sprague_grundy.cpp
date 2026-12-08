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

bool nim_first_wins(const vector<int>& piles) {
    int xr = 0;
    for (int p : piles) xr ^= p;
    return xr != 0;
}

int mex(const vector<int>& vals) {
    vector<bool> seen(vals.size() + 1, false);
    for (int v : vals) {
        if (0 <= v && v <= static_cast<int>(vals.size())) seen[v] = true;
    }
    int m = 0;
    while (seen[m]) ++m;
    return m;
}

// Example: Subtraction game where you can remove any amount in `moves` from a pile
vector<int> compute_grundy(int max_n, const vector<int>& moves) {
    vector<int> g(max_n + 1, 0);
    for (int i = 1; i <= max_n; ++i) {
        vector<int> nxt;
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

    cout << "nim_and_sprague_grundy tests passed\n";
    return 0;
}
