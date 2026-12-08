/*
    Topic: Interactive Problems (Protocol, Query Handling, Flushing, Local Testing)

    Description:
    Template and best practices for interactive competitive programming problems
    (e.g., Codeforces Interactive / ICPC interactive tasks):
    - Flush output after EVERY query using `std::endl` or `std::cout.flush()`.
    - Wrap `ask(...)` in a helper that tracks query budget and handles `-1` (judge error).
    - Separate judge/interactor interface so you can test locally against a mock interactor.

    When to Use:
    - Any interactive problem where the judge responds dynamically to your queries.

    Time Complexity: Depends on problem (typically O(Q) queries).
    Space Complexity: O(1) extra.

    Edge Cases & Notes:
    - NEVER use `std::ios::sync_with_stdio(false)` combined with `printf`/`scanf` in interactive problems.
    - `std::cout << "? " << x << std::endl;` both prints `'\n'` and flushes stdout.
    - If the judge returns `-1` (or invalid verdict), exit immediately (`return 0;` or `exit(0);`)
      so you get Wrong Answer instead of Idleness Limit Exceeded (ILE).

    Related: 01_cpp_fundamentals/fast_io.cpp, 09_searching_and_sorting/binary_and_ternary_search.cpp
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

// Generic binary search interactive solver decoupled from stdin/stdout for unit testing
int solve_guess_number(int lo, int hi, const function<int(int)>& ask) {
    int ans = lo;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int resp = ask(mid); // e.g., -1 if mid < secret, 0 if ==, +1 if >
        if (resp == 0) return mid;
        if (resp < 0) {
            lo = mid + 1;
        } else {
            ans = mid;
            hi = mid - 1;
        }
    }
    return ans;
}

// Example real judge interaction wrapper (note: endl is "\n" in template, so flush explicitly!):
// int ask_judge(int x) {
//     cout << "? " << x << endl;
//     cout.flush();
//     int res;
//     if (!(cin >> res) || res == -2) exit(0);
//     return res;
// }

int main() {
    int secret = 73;
    int queries = 0;
    auto mock_judge = [&](int guess) -> int {
        ++queries;
        if (guess < secret) return -1;
        if (guess > secret) return 1;
        return 0;
    };

    int found = solve_guess_number(1, 100, mock_judge);
    assert(found == secret && queries <= 7);

    cout << "interactive_protocol tests passed\n";
    return 0;
}
