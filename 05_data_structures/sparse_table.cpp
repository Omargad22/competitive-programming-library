/*
    Algorithm: Sparse Table (RMQ)

    Description:
    Precomputes answers for all power-of-2 intervals [i, i + 2^k - 1] in O(N log N)
    to answer idempotent range queries (min, max, gcd, bitwise AND/OR) in O(1).

    When to Use:
    - Static array with many O(1) RMQ queries (e.g., Euler Tour LCA!).

    Time Complexity: O(N log N) build, O(1) query.
    Space Complexity: O(N log N).

    Edge Cases & Notes:
    - Only works for IDEMPOTENT operations: op(x, x) == x (min, max, gcd, &, |).
      Does NOT work for sum/xor (use prefix sums or Disjoint Sparse Table).
    - Requires l <= r.

    Related: 05_data_structures/disjoint_sparse_table.cpp, 06_graph_theory/lca_binary_lifting.cpp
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

template <typename T, typename Op>
struct SparseTable {
    int n;
    Op op;
    vector<int> lg;
    vector<vector<T>> st;

    SparseTable(const vector<T>& a, Op oper) : n(static_cast<int>(a.size())), op(oper) {
        if (n == 0) return;
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;
        int K = lg[n] + 1;
        st.assign(K, vector<T>(n));
        st[0] = a;
        for (int k = 1; k < K; ++k) {
            for (int i = 0; i + (1 << k) <= n; ++i) {
                st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    T query(int l, int r) const {
        assert(0 <= l && l <= r && r < n);
        int k = lg[r - l + 1];
        return op(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

int main() {
    vector<int> a = {5, 2, 4, 7, 1, 3, 6};
    auto mn = [](int x, int y) { return min(x, y); };
    SparseTable<int, decltype(mn)> st(a, mn);

    assert(st.query(0, 6) == 1);
    assert(st.query(0, 3) == 2);
    assert(st.query(2, 2) == 4);
    assert(st.query(5, 6) == 3);

    cout << "sparse_table tests passed\n";
    return 0;
}
