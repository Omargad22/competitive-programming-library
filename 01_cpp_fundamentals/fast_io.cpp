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

#include <cassert>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>

void setup_fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

// Fast integer parser from any std::istream or custom buffer
struct FastScanner {
    std::string buf;
    size_t idx = 0;

    explicit FastScanner(std::string data) : buf(std::move(data)) {}

    template <typename T>
    bool read_int(T& out) {
        while (idx < buf.size() && std::isspace(static_cast<unsigned char>(buf[idx]))) {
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

        if (idx >= buf.size() || !std::isdigit(static_cast<unsigned char>(buf[idx]))) {
            return false;
        }

        // Use unsigned accumulation to avoid signed overflow on INT64_MIN
        unsigned long long val = 0;
        while (idx < buf.size() && std::isdigit(static_cast<unsigned char>(buf[idx]))) {
            val = val * 10 + static_cast<unsigned long long>(buf[idx] - '0');
            ++idx;
        }

        out = neg ? -static_cast<T>(val) : static_cast<T>(val);
        return true;
    }
};

int main() {
    setup_fast_io();

    FastScanner scanner("  42  -1000000000000   0  +7\n");
    long long a = 0, b = 0, c = -1, d = 0;
    assert(scanner.read_int(a) && a == 42);
    assert(scanner.read_int(b) && b == -1000000000000LL);
    assert(scanner.read_int(c) && c == 0);
    assert(scanner.read_int(d) && d == 7);
    assert(!scanner.read_int(d));

    std::cout << "fast_io tests passed\n";
    return 0;
}
