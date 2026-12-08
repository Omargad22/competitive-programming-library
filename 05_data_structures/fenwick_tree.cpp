/*
    Algorithm: Fenwick Tree (Binary Indexed Tree / BIT)

    Description:
    1-indexed internally (0-indexed public API) array supporting:
    - add(idx, delta): point update in O(log N).
    - prefix_sum(idx) / range_sum(l, r): prefix/range sum in O(log N).
    - lower_bound(target): smallest index i with prefix_sum(i) >= target in O(log N)
      (assuming all values >= 0).

    When to Use:
    - Point update + prefix/range sum, inversion count, order statistics over [0, N).
    - Much faster and smaller memory than Segment Tree when only invertible ops (+, ^) are needed.

    Time Complexity: O(log N) per query/update, O(N) build.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Range queries [l, r] are 0-based inclusive. If l > r, returns 0.
    - `lower_bound(target)` requires non-negative elements.

    Related: 05_data_structures/fenwick_tree_2d.cpp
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

template <typename T = ll>
struct Fenwick {
    int n;
    vector<T> bit;

    explicit Fenwick(int n_) : n(n_), bit(n_ + 1, T{}) {}

    explicit Fenwick(const vector<T>& a) : Fenwick(static_cast<int>(a.size())) {
        for (int i = 1; i <= n; ++i) {
            bit[i] += a[i - 1];
            int j = i + (i & -i);
            if (j <= n) bit[j] += bit[i];
        }
    }

    void add(int idx, T delta) {
        for (int i = idx + 1; i <= n; i += i & -i) {
            bit[i] += delta;
        }
    }

    // Sum of [0..idx]
    T prefix(int idx) const {
        T s = T{};
        for (int i = idx + 1; i > 0; i -= i & -i) {
            s += bit[i];
        }
        return s;
    }

    // Sum of [l..r] inclusive
    T query(int l, int r) const {
        if (l > r) return T{};
        return prefix(r) - (l > 0 ? prefix(l - 1) : T{});
    }

    // Smallest 0-based idx such that prefix(idx) >= target (returns n if total < target)
    int lower_bound(T target) const {
        if (target <= T{}) return 0;
        int pos = 0;
        T acc = T{};
        int max_pw = 1;
        while ((max_pw << 1) <= n) max_pw <<= 1;
        for (int pw = max_pw; pw > 0; pw >>= 1) {
            if (pos + pw <= n && acc + bit[pos + pw] < target) {
                pos += pw;
                acc += bit[pos];
            }
        }
        return pos; // 0-based index (pos == n means not found)
    }
};

int main() {
    vector<ll> a = {1, 3, 2, 5, 4};
    Fenwick<ll> fw(a);
    assert(fw.query(1, 3) == 10); // 3 + 2 + 5
    fw.add(2, 3);                 // a[2] becomes 5
    assert(fw.query(0, 4) == 18);
    assert(fw.lower_bound(9) == 2);  // prefix(1)=4, prefix(2)=9
    assert(fw.lower_bound(19) == 5); // out of bounds

    cout << "fenwick_tree tests passed\n";
    return 0;
}
