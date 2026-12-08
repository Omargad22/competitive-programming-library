/*
    Algorithm: Randomized Algorithms (Freivalds' Matrix Check) & Sqrt Tricks (Heavy/Light)

    Description:
    1. Freivalds' Algorithm: Verifies whether A * B == C for N x N matrices in
       O(k * N^2) time with error probability <= 2^(-k) (no O(N^3) needed!).
    2. Heavy-Light Sqrt Trick (Triangle Counting / Degree Splitting): Splits vertices
       into Light (deg <= B) and Heavy (deg > B) so total work is O(E sqrt(E)).

    When to Use:
    - Checking matrix product A * B == C -> Freivalds' algorithm.
    - Graph queries with degree-based work -> Heavy-Light Sqrt splitting.

    Time Complexity: O(k * N^2) for Freivalds; O(E * sqrt(E)) for triangle counting.
    Space Complexity: O(N) / O(V + E).

    Edge Cases & Notes:
    - Orient undirected edges from lower degree to higher degree (break ties by id)
      so EVERY vertex has out-degree <= sqrt(2 * E), giving O(E sqrt(E)) triangles!

    Related: 03_mathematics/matrix_exponentiation.cpp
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

bool freivalds_check(const vector<vector<ll>>& A,
                     const vector<vector<ll>>& B,
                     const vector<vector<ll>>& C,
                     ll mod, int rounds = 20) {
    int n = static_cast<int>(A.size());
    mt19937 rng(12345);
    uniform_int_distribution<int> bit(0, 1);

    auto mul_vec = [&](const vector<vector<ll>>& M,
                       const vector<ll>& v) {
        vector<ll> res(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                res[i] = (res[i] + M[i][j] * v[j]) % mod;
            }
        }
        return res;
    };

    for (int r = 0; r < rounds; ++r) {
        vector<ll> x(n);
        for (int i = 0; i < n; ++i) x[i] = bit(rng);
        auto abx = mul_vec(A, mul_vec(B, x));
        auto cx = mul_vec(C, x);
        if (abx != cx) return false;
    }
    return true;
}

ll count_triangles(int n, const vector<pair<int, int>>& edges) {
    vector<int> deg(n, 0);
    for (auto [u, v] : edges) { ++deg[u]; ++deg[v]; }
    vector<vector<int>> dag(n);
    for (auto [u, v] : edges) {
        if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) dag[u].push_back(v);
        else dag[v].push_back(u);
    }
    vector<int> mark(n, -1);
    ll triangles = 0;
    for (int u = 0; u < n; ++u) {
        for (int v : dag[u]) mark[v] = u;
        for (int v : dag[u]) {
            for (int w : dag[v]) {
                if (mark[w] == u) ++triangles;
            }
        }
    }
    return triangles;
}

int main() {
    const ll MOD = 1000000007LL;
    vector<vector<ll>> A = {{1, 2}, {3, 4}};
    vector<vector<ll>> B = {{5, 6}, {7, 8}};
    vector<vector<ll>> C = {{19, 22}, {43, 50}};
    assert(freivalds_check(A, B, C, MOD));
    C[0][0] = 20;
    assert(!freivalds_check(A, B, C, MOD));

    // K4 has 4 triangles
    vector<pair<int, int>> k4 = {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};
    assert(count_triangles(4, k4) == 4);

    cout << "randomized_and_sqrt_tricks tests passed\n";
    return 0;
}
