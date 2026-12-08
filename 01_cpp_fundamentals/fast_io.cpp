/*
    Topic: Fast I/O

    Description:
    Techniques to accelerate standard input and output in C++ competitive programming,
    including untying C/C++ streams and a buffered fast integer reader.

    When to Use:
    - Problems with large input/output (N >= 10^5 integers or strings).
    - Always use ios::sync_with_stdio(false) and cin.tie(nullptr) as baseline.

    Time Complexity: O(N) total for N characters/integers.
    Space Complexity: O(1) (or O(BUF_SIZE) for custom fread buffer).

    Edge Cases & Notes:
    - Never mix scanf/printf with cin/cout after sync_with_stdio(false).
    - Never use std::endl in tight loops (use '\n' instead, except in interactive problems).
    - Custom fread reader does not handle interactive stdin well; use cin/cout there.

    Related: 14_interactive_problems/interactive_protocol.cpp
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

void setup_fast_io() {
    IOS
}

// Fast integer parser from any istream or custom buffer
struct FastScanner {
    string buf;
    size_t idx = 0;

    explicit FastScanner(string data) : buf(move(data)) {}

    template <typename T>
    bool read_int(T& out) {
        while (idx < buf.size() && isspace(static_cast<unsigned char>(buf[idx]))) {
            ++idx;
        }
        if (idx >= buf.size()) return false;

        bool neg = false;
        if (buf[idx] == '-') {
            neg = true;
            ++idx;
        } else if (buf[idx] == '+') {
            ++idx;
        }

        if (idx >= buf.size() || !isdigit(static_cast<unsigned char>(buf[idx]))) {
            return false;
        }

        // Use unsigned accumulation to avoid signed overflow on INT64_MIN
        unsigned ll val = 0;
        while (idx < buf.size() && isdigit(static_cast<unsigned char>(buf[idx]))) {
            val = val * 10 + static_cast<unsigned ll>(buf[idx] - '0');
            ++idx;
        }

        out = neg ? -static_cast<T>(val) : static_cast<T>(val);
        return true;
    }
};

int main() {
    setup_fast_io();

    FastScanner scanner("  42  -1000000000000   0  +7\n");
    ll a = 0, b = 0, c = -1, d = 0;
    assert(scanner.read_int(a) && a == 42);
    assert(scanner.read_int(b) && b == -1000000000000LL);
    assert(scanner.read_int(c) && c == 0);
    assert(scanner.read_int(d) && d == 7);
    assert(!scanner.read_int(d));

    cout << "fast_io tests passed\n";
    return 0;
}
