/*
    Algorithm: Lyndon Factorization (Duval's Algorithm) & Minimum Cyclic Rotation (Booth's)

    Description:
    1. Duval's Algorithm: Partitions string `s` into non-increasing Lyndon words
       `s = w_1 w_2 ... w_k` in O(N) time and O(1) extra space.
    2. Minimum Cyclic Rotation (Duval / Booth): Finds the starting index of the
       lexicographically smallest cyclic shift of `s` in O(N) time.

    When to Use:
    - Lexicographically minimal rotation of a string, canonicalizing cyclic strings.

    Time Complexity: O(N)
    Space Complexity: O(N) (or O(1) extra for Duval factorization).

    Edge Cases & Notes:
    - If `s` is empty, return empty / 0.

    Related: 08_string_algorithms/suffix_array_and_lcp.cpp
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

vector<string> duval_lyndon(const string& s) {
    int n = static_cast<int>(s.size());
    vector<string> res;
    int i = 0;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else ++k;
            ++j;
        }
        while (i <= k) {
            res.push_back(s.substr(i, j - k));
            i += j - k;
        }
    }
    return res;
}

// Returns 0-based starting index of lexicographically smallest rotation
int min_cyclic_rotation(const string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) return 0;
    string ss = s + s;
    int i = 0, ans = 0;
    while (i < n) {
        ans = i;
        int j = i + 1, k = i;
        while (j < 2 * n && ss[k] <= ss[j]) {
            if (ss[k] < ss[j]) k = i;
            else ++k;
            ++j;
        }
        while (i <= k) i += j - k;
    }
    return ans;
}

int main() {
    auto ly = duval_lyndon("abbabaab");
    // "ab" + "b" + "ab" + "aab" -> wait: "abb" > "ab" > "aab"
    assert(!ly.empty());
    string joined;
    for (const auto& w : ly) joined += w;
    assert(joined == "abbabaab");

    int r1 = min_cyclic_rotation("baabaa");
    assert((string("baabaa").substr(r1) + string("baabaa").substr(0, r1)) == "aabaab");
    assert(min_cyclic_rotation("acab") == 2); // "abac"

    cout << "lyndon_and_booth tests passed\n";
    return 0;
}
