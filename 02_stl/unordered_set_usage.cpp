/*
    Topic: std::unordered_set

    Description:
    Hash set with randomized splitmix64 hash (and pair hash) for fast O(1) expected
    membership queries without anti-hash blowup.

    When to Use:
    - Fast membership testing when sorted order is not required.

    Time Complexity: O(1) expected per insert/find/erase.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Use `reserve()` and `max_load_factor(0.25)` to reduce collisions.
    - Prefer sorting + `unique` + `binary_search` for static sets (much faster and less memory).

    Related: 02_stl/map_and_unordered_map.cpp
*/

#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <unordered_set>
#include <utility>

struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t R =
            static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
        return static_cast<size_t>(splitmix64(x + R));
    }
    size_t operator()(const std::pair<int, int>& p) const {
        uint64_t combined = (static_cast<uint64_t>(static_cast<uint32_t>(p.first)) << 32) |
                            static_cast<uint32_t>(p.second);
        return (*this)(combined);
    }
};

int main() {
    std::unordered_set<std::pair<int, int>, CustomHash> visited;
    visited.insert({3, -5});
    visited.insert({10, 20});
    assert(visited.count({3, -5}) == 1);
    assert(visited.count({5, -3}) == 0);

    std::cout << "unordered_set_usage tests passed\n";
    return 0;
}
