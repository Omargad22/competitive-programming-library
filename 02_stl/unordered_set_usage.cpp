/*
    Topic: std::unordered_set

    Description:
    Hash set with randomized splitmix64 hash (and pair hash) for fast O(1) expected
    membership queries without anti-hash blowup.

    When to Use:
    - Fast membership testing when sorted order is not required.

    Time Complexity: O(1) expected per insert/find/erase.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Use `reserve()` and `max_load_factor(0.25)` to reduce collisions.
    - Prefer sorting + `unique` + `binary_search` for static sets (much faster and less memory).

    Related: 02_stl/map_and_unordered_map.cpp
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
        static const uint64_t R =
            static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count());
        return static_cast<size_t>(splitmix64(x + R));
    }
    size_t operator()(const pair<int, int>& p) const {
        uint64_t combined = (static_cast<uint64_t>(static_cast<uint32_t>(p.first)) << 32) |
                            static_cast<uint32_t>(p.second);
        return (*this)(combined);
    }
};

int main() {
    unordered_set<pair<int, int>, CustomHash> visited;
    visited.insert({3, -5});
    visited.insert({10, 20});
    assert(visited.count({3, -5}) == 1);
    assert(visited.count({5, -3}) == 0);

    cout << "unordered_set_usage tests passed\n";
    return 0;
}
