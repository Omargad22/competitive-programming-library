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

#include <cassert>
#include <functional>
#include <iostream>

// Generic binary search interactive solver decoupled from stdin/stdout for unit testing
int solve_guess_number(int lo, int hi, const std::function<int(int)>& ask) {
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

// Example real judge interaction wrapper:
// int ask_judge(int x) {
//     std::cout << "? " << x << std::endl; // flushes automatically
//     int res;
//     if (!(std::cin >> res) || res == -2) std::exit(0);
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

    std::cout << "interactive_protocol tests passed\n";
    return 0;
}
