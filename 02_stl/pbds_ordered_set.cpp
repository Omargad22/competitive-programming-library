/*
    Algorithm: Policy Based Data Structures (GNU PBDS Ordered Set)

    Description:
    GNU C++ Policy-Based Data Structure (`__gnu_pbds::tree`) providing an
    order-statistic Red-Black Tree with O(log N):
    - `order_of_key(k)`: number of elements strictly less than k.
    - `find_by_order(k)`: iterator to k-th smallest element (0-indexed).

    When to Use:
    - Dynamic order statistics, inversion counting, sliding window median.

    Time Complexity: O(log N) per operation.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Requires GCC (`__gnu_pbds`); not available in MSVC.
    - `ordered_set` stores unique keys. To allow duplicates (ordered_multiset),
      store `pair<T, int>` with a unique tie-breaker ID, or use `less_equal<T>`
      (note: with `less_equal<T>`, `find(x)` returns `end()`, and `lower_bound`/`upper_bound` swap!).
      Storing `pair<T, int>` is safer and cleaner.

    Related: 02_stl/set_and_multiset.cpp
*/

#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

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
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
    ordered_set<int> os;
    os.insert(10);
    os.insert(30);
    os.insert(20);
    os.insert(20); // ignored (unique)

    assert(os.size() == 3);
    assert(*os.find_by_order(0) == 10);
    assert(*os.find_by_order(1) == 20);
    assert(*os.find_by_order(2) == 30);
    assert(os.find_by_order(3) == os.end());

    assert(os.order_of_key(10) == 0);
    assert(os.order_of_key(25) == 2);
    assert(os.order_of_key(100) == 3);

    // Ordered multiset via pair<int, int>
    ordered_set<pair<int, int>> oms;
    int uid = 0;
    oms.insert({5, uid++});
    oms.insert({5, uid++});
    oms.insert({10, uid++});
    assert(oms.order_of_key({6, 0}) == 2);
    assert(oms.find_by_order(1)->first == 5);

    cout << "pbds_ordered_set tests passed\n";
    return 0;
}
