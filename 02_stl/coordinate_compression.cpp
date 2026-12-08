/*
    Algorithm: Coordinate Compression

    Description:
    Maps arbitrary large or negative values into dense 0-based indices [0, U - 1]
    while preserving relative order.

    When to Use:
    - Fenwick Tree / Segment Tree / Mo's Algorithm over values up to 10^9 or negative values.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Empty input returns empty compressed array and empty unique table.
    - Keep the `vals` vector to map compressed index `id` back to original value `vals[id]`.

    Related: 02_stl/unique_and_erase.cpp, 05_data_structures/fenwick_tree.cpp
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

template <typename T>
struct CoordinateCompressor {
    vector<T> vals;

    explicit CoordinateCompressor(vector<T> input) : vals(move(input)) {
        sort(all(vals));
        vals.erase(unique(all(vals)), vals.end());
    }

    int get(const T& x) const {
        return static_cast<int>(lower_bound(all(vals), x) - vals.begin());
    }

    int size() const { return static_cast<int>(vals.size()); }
};

int main() {
    vector<ll> a = {1000000000LL, -50, 42, -50, 1000000000LL, 0};
    CoordinateCompressor<ll> cc(a);

    assert(cc.size() == 4);
    assert(cc.get(-50) == 0);
    assert(cc.get(0) == 1);
    assert(cc.get(42) == 2);
    assert(cc.get(1000000000LL) == 3);
    assert(cc.vals[cc.get(42)] == 42);

    cout << "coordinate_compression tests passed\n";
    return 0;
}
