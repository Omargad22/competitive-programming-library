/*
    Topic: std::map and std::unordered_map (with Anti-Hash Custom Hash)

    Description:
    Ordered map (O(log N) RB-Tree) vs Hash map (O(1) average, O(N) worst-case),
    and how to use a randomized splitmix64 hash to defeat Codeforces anti-hash tests.

    When to Use:
    - std::map: when sorted key order or lower_bound is needed.
    - std::unordered_map with CustomHash: when O(1) lookup is needed on Codeforces.

    Time Complexity:
    - std::map: O(log N) per operation.
    - std::unordered_map: O(1) expected, O(N) worst-case without custom hash.

    Space Complexity: O(N).

    Edge Cases & Notes:
    - `mp[key]` INSERTS a default-constructed value if `key` is absent! Use `mp.find(key)`
      or `mp.count(key)` when querying without mutating.
    - Default `std::hash<long long>` in GCC is identity `x -> x`, which is trivially
      hackable to O(N^2) on Codeforces! Always use `CustomHash` (splitmix64 + steady_clock).

    Related: 02_stl/unordered_set_usage.cpp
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

struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count());
        return static_cast<size_t>(splitmix64(x + FIXED_RANDOM));
    }
};

int main() {
    map<int, int> ordered;
    ordered[10] = 1;
    ordered[5] = 2;
    assert(ordered.begin()->first == 5);
    assert(ordered.find(99) == ordered.end());
    assert(ordered.size() == 2);

    unordered_map<ll, int, CustomHash> safe_mp;
    safe_mp.reserve(1 << 10);
    safe_mp.max_load_factor(0.25f);
    safe_mp[1000000007LL] = 42;
    assert(safe_mp[1000000007LL] == 42);

    cout << "map_and_unordered_map tests passed\n";
    return 0;
}
