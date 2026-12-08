/*
    Topic: References and Pointers

    Description:
    Passing large containers by const reference vs mutable reference, pointer
    indirection for optional/nullable targets (e.g., BST/Trie nodes), and std::swap.

    When to Use:
    - Always pass std::vector, std::string, etc. by `const T&` unless mutating or moving.
    - Use raw pointers or array indices (pool allocation) for dynamic tree nodes.

    Time Complexity: O(1) for reference/pointer binding (avoids O(N) copy).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Never return a reference or pointer to a local variable (dangling reference).
    - In CP, index-based node pools (`vector<Node>`) are often safer and faster than `new/delete`.

    Related: 05_data_structures/treap.cpp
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

ll sum_const_ref(const vector<int>& arr) {
    ll s = 0;
    for (int x : arr) s += x;
    return s;
}

void scale_in_place(vector<int>& arr, int factor) {
    for (int& x : arr) x *= factor;
}

int* find_first(vector<int>& arr, int target) {
    for (int& x : arr) {
        if (x == target) return &x;
    }
    return nullptr;
}

int main() {
    vector<int> v = {1, 2, 3, 4, 5};
    assert(sum_const_ref(v) == 15);

    scale_in_place(v, 3);
    assert(sum_const_ref(v) == 45);

    int* p = find_first(v, 9);
    assert(p != nullptr && *p == 9);
    *p = 99;
    assert(v[2] == 99);

    assert(find_first(v, 1000) == nullptr);

    cout << "references_and_pointers tests passed\n";
    return 0;
}
