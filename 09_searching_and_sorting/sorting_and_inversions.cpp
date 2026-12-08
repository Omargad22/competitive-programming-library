/*
    Algorithm: Merge Sort (Inversion Count), Quick Sort, Counting Sort, Radix Sort

    Description:
    1. Merge Sort + Inversion Count in O(N log N).
    2. Counting Sort in O(N + K).
    3. LSD Radix Sort (base 2^16) for 32-bit/64-bit unsigned integers in O(N).

    When to Use:
    - Inversion count -> Merge Sort (or Fenwick Tree).
    - Sorting millions of integers fast -> Radix Sort.

    Time Complexity:
    - Merge Sort: O(N log N)
    - Counting / Radix Sort: O(N + K) / O(N)

    Space Complexity: O(N).

    Edge Cases & Notes:
    - Inversion count can be up to N*(N-1)/2, which overflows 32-bit int for N >= 10^5!
      Always use `long long`.

    Related: 05_data_structures/fenwick_tree.cpp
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

ll merge_sort_inversions(vector<int>& a, int l, int r, vector<int>& tmp) {
    if (r - l <= 1) return 0;
    int mid = l + (r - l) / 2;
    ll inv = merge_sort_inversions(a, l, mid, tmp) +
                    merge_sort_inversions(a, mid, r, tmp);
    int i = l, j = mid, k = l;
    while (i < mid && j < r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            inv += (mid - i);
            tmp[k++] = a[j++];
        }
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];
    for (int p = l; p < r; ++p) a[p] = tmp[p];
    return inv;
}

ll count_inversions(vector<int> a) {
    vector<int> tmp(a.size());
    return merge_sort_inversions(a, 0, static_cast<int>(a.size()), tmp);
}

void radix_sort_u32(vector<uint32_t>& a) {
    if (a.size() <= 1) return;
    constexpr int BASE = 1 << 16;
    constexpr int MASK = BASE - 1;
    vector<uint32_t> tmp(a.size());
    vector<int> cnt(BASE);
    for (int shift = 0; shift < 32; shift += 16) {
        fill(all(cnt), 0);
        for (uint32_t x : a) ++cnt[(x >> shift) & MASK];
        for (int i = 1; i < BASE; ++i) cnt[i] += cnt[i - 1];
        for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
            tmp[--cnt[(a[i] >> shift) & MASK]] = a[i];
        }
        a.swap(tmp);
    }
}

int main() {
    assert(count_inversions({2, 4, 1, 3, 5}) == 3); // (2,1), (4,1), (4,3)
    assert(count_inversions({5, 4, 3, 2, 1}) == 10);

    vector<uint32_t> v = {1000000, 5, 42, 999999999, 0, 42};
    radix_sort_u32(v);
    assert(is_sorted(all(v)));

    cout << "sorting_and_inversions tests passed\n";
    return 0;
}
