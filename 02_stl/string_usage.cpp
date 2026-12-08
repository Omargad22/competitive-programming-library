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

#include <cassert>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

std::vector<std::string_view> split_sv(std::string_view sv, char delim) {
    std::vector<std::string_view> res;
    size_t pos = 0;
    while (pos <= sv.size()) {
        size_t next = sv.find(delim, pos);
        if (next == std::string_view::npos) {
            res.push_back(sv.substr(pos));
            break;
        }
        res.push_back(sv.substr(pos, next - pos));
        pos = next + 1;
    }
    return res;
}

int main() {
    std::string s = "hello";
    s += " world";
    assert(s.find("world") == 6);
    assert(s.substr(0, 5) == "hello");

    long long num = std::stoll("1234567890123");
    assert(num == 1234567890123LL);
    assert(std::to_string(42) == "42");

    auto parts = split_sv("a,bb,,ccc", ',');
    assert(parts.size() == 4);
    assert(parts[0] == "a" && parts[1] == "bb" && parts[2].empty() && parts[3] == "ccc");

    std::cout << "string_usage tests passed\n";
    return 0;
}
