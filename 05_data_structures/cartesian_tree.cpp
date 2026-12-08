/*
    Algorithm: Cartesian Tree

    Description:
    Builds a Min-Heap Cartesian Tree on an array `a[0..n-1]` in O(N) time using
    a monotonic stack:
    - In-order traversal yields the original array `a`.
    - Parent is strictly smaller (or <= on ties) than both children.

    When to Use:
    - Subarray min/max problems, tree-based DP over subarray splits, RMQ <-> LCA reduction.

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Empty array returns root = -1.
    - Break ties consistently (e.g., `>` vs `>=`) so the tree is uniquely defined.

    Related: 05_data_structures/monotonic_stack_and_queue.cpp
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

struct CartesianTree {
    int n, root = -1;
    vector<int> left, right, parent;

    explicit CartesianTree(const vector<int>& a)
        : n(static_cast<int>(a.size())), left(n, -1), right(n, -1), parent(n, -1) {
        if (n == 0) return;
        vector<int> st;
        for (int i = 0; i < n; ++i) {
            int last = -1;
            while (!st.empty() && a[st.back()] > a[i]) {
                last = st.back();
                st.pop_back();
            }
            if (!st.empty()) {
                parent[i] = st.back();
                right[st.back()] = i;
            } else {
                root = i;
            }
            if (last != -1) {
                left[i] = last;
                parent[last] = i;
            }
            st.push_back(i);
        }
    }
};

int main() {
    vector<int> a = {3, 2, 6, 1, 9, 4};
    CartesianTree ct(a);
    assert(ct.root == 3); // a[3] = 1 is minimum
    assert(ct.left[3] == 1 && ct.right[3] == 5);
    assert(ct.left[1] == 0 && ct.right[1] == 2);
    assert(ct.left[5] == 4 && ct.right[5] == -1);

    cout << "cartesian_tree tests passed\n";
    return 0;
}
