/*
    Topic: std::string and std::string_view

    Description:
    Common std::string operations (substr, find, rfind, stoi/stoll, to_string,
    split by delimiter) and zero-copy std::string_view (C++17).

    When to Use:
    - String parsing, building output strings, and passing read-only substrings
      via std::string_view without O(N) allocation.

    Time Complexity:
    - substr / find: O(N)
    - push_back / += char: O(1) amortized (CAUTION: `s = s + c` is O(N)!)

    Space Complexity: O(N) for string, O(1) for string_view.

    Edge Cases & Notes:
    - ALWAYS use `s += c` or `s.push_back(c)`, NEVER `s = s + c` in a loop (O(N^2)!).
    - `std::string::npos` indicates not found.
    - `s.size()` is unsigned (`size_t`): `s.size() - 1` underflows if `s` is empty!

    Related: 08_string_algorithms/kmp_and_z_algorithm.cpp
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

vector<string_view> split_sv(string_view sv, char delim) {
    vector<string_view> res;
    size_t pos = 0;
    while (pos <= sv.size()) {
        size_t next = sv.find(delim, pos);
        if (next == string_view::npos) {
            res.push_back(sv.substr(pos));
            break;
        }
        res.push_back(sv.substr(pos, next - pos));
        pos = next + 1;
    }
    return res;
}

int main() {
    string s = "hello";
    s += " world";
    assert(s.find("world") == 6);
    assert(s.substr(0, 5) == "hello");

    ll num = stoll("1234567890123");
    assert(num == 1234567890123LL);
    assert(to_string(42) == "42");

    auto parts = split_sv("a,bb,,ccc", ',');
    assert(parts.size() == 4);
    assert(parts[0] == "a" && parts[1] == "bb" && parts[2].empty() && parts[3] == "ccc");

    cout << "string_usage tests passed\n";
    return 0;
}
