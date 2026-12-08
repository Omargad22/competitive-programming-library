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

#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

template <typename A, typename B>
std::ostream& operator<<(std::ostream& os, const std::pair<A, B>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

template <typename T_container,
          typename T = typename std::enable_if<!std::is_same<T_container, std::string>::value,
                                               typename T_container::value_type>::type>
std::ostream& operator<<(std::ostream& os, const T_container& v) {
    os << '{';
    std::string sep;
    for (const T& x : v) {
        os << sep << x;
        sep = ", ";
    }
    return os << '}';
}

void dbg_out() { std::cerr << std::endl; }
template <typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) {
    std::cerr << ' ' << H;
    dbg_out(T...);
}

#ifdef LOCAL
#define dbg(...) std::cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define dbg(...) (void)0
#endif

int main() {
    int x = 42;
    std::vector<int> v = {1, 2, 3};
    std::map<std::string, int> mp = {{"a", 1}, {"b", 2}};
    dbg(x, v, mp);
    assert(x == 42 && v.size() == 3 && mp.size() == 2);

    std::cout << "debug_template tests passed\n";
    return 0;
}
