/*
    Algorithm: Manacher's Algorithm (All Palindromic Substrings in O(N))

    Description:
    Computes `d1[i]` (number of odd-length palindromes centered at `i`) and `d2[i]`
    (number of even-length palindromes centered between `i - 1` and `i`) in O(N) time.

    When to Use:
    - Longest palindromic substring in O(N), counting palindromic substrings,
      checking if any substring `s[l..r]` is a palindrome in O(1).

    Time Complexity: O(N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Empty string returns longest length 0.
    - `d1[i] = k` means `s[i - k + 1 .. i + k - 1]` is a palindrome of length `2*k - 1`.
    - `d2[i] = k` means `s[i - k .. i + k - 1]` is a palindrome of length `2*k`.

    Related: 08_string_algorithms/string_hashing.cpp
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

struct Manacher {
    vector<int> d1, d2;

    explicit Manacher(const string& s) {
        int n = static_cast<int>(s.size());
        d1.assign(n, 0);
        d2.assign(n, 0);
        for (int i = 0, l = 0, r = -1; i < n; ++i) {
            int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
            while (0 <= i - k && i + k < n && s[i - k] == s[i + k]) ++k;
            d1[i] = k--;
            if (i + k > r) { l = i - k; r = i + k; }
        }
        for (int i = 0, l = 0, r = -1; i < n; ++i) {
            int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
            while (0 <= i - k - 1 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
            d2[i] = k--;
            if (i + k > r) { l = i - k - 1; r = i + k; }
        }
    }

    int longest_palindrome_len() const {
        int best = 0;
        for (int x : d1) best = max(best, 2 * x - 1);
        for (int x : d2) best = max(best, 2 * x);
        return best;
    }

    bool is_palindrome(int l, int r) const {
        int len = r - l + 1;
        int mid = (l + r + 1) / 2;
        if (len & 1) return 2 * d1[(l + r) / 2] - 1 >= len;
        return 2 * d2[mid] >= len;
    }
};

int main() {
    Manacher m("babad");
    assert(m.longest_palindrome_len() == 3);
    assert(m.is_palindrome(0, 2) && m.is_palindrome(1, 3) && !m.is_palindrome(0, 3));

    Manacher m2("cbbd");
    assert(m2.longest_palindrome_len() == 2);
    assert(m2.is_palindrome(1, 2));

    cout << "manacher tests passed\n";
    return 0;
}
