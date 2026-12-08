/*
    Topic: Custom Debug Template (Pretty-Printer & Sanitizers)

    Description:
    Zero-overhead debug macro `dbg(...)` that prints variable names and values
    (scalars, pairs, tuples, vectors, sets, maps) to `std::cerr` when compiled
    with `-DLOCAL`, and compiles away completely on online judges.

    When to Use:
    - Local debugging (`g++ -std=c++17 -DLOCAL -fsanitize=address,undefined sol.cpp`).

    Time Complexity: O(size of printed containers) locally, O(1) (no-op) on judge.
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Compile locally with AddressSanitizer + UndefinedBehaviorSanitizer:
      `g++ -std=c++17 -O2 -DLOCAL -fsanitize=address,undefined -Wall -Wextra sol.cpp`
    - Never leave `dbg(...)` printing to `std::cout` (always `std::cerr`).

    Related: 15_debugging_and_testing/random_generator_and_stress_test.cpp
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

template <typename A, typename B>
ostream& operator<<(ostream& os, const pair<A, B>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

template <typename T_container,
          typename T = typename enable_if<!is_same<T_container, string>::value,
                                               typename T_container::value_type>::type>
ostream& operator<<(ostream& os, const T_container& v) {
    os << '{';
    string sep;
    for (const T& x : v) {
        os << sep << x;
        sep = ", ";
    }
    return os << '}';
}

void dbg_out() { cerr << endl; }
template <typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) {
    cerr << ' ' << H;
    dbg_out(T...);
}

#ifdef LOCAL
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define dbg(...) (void)0
#endif

int main() {
    int x = 42;
    vector<int> v = {1, 2, 3};
    map<string, int> mp = {{"a", 1}, {"b", 2}};
    dbg(x, v, mp);
    assert(x == 42 && v.size() == 3 && mp.size() == 2);

    cout << "debug_template tests passed\n";
    return 0;
}
