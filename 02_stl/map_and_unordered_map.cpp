/*
    Topic: std::map and std::unordered_map (with Anti-Hash Custom Hash)

    Description:
    Ordered map (O(log N) RB-Tree) vs Hash map (O(1) average, O(N) worst-case),
    and how to use a randomized splitmix64 hash to defeat Codeforces anti-hash tests.

    When to Use:
    - std::map: when sorted key order or lower_bound is needed.
    - std::unordered_map with CustomHash: when O(1) lookup is needed on Codeforces.

    Time Complexity:
    - std::map: O(log N) per operation.
    - std::unordered_map: O(1) expected, O(N) worst-case without custom hash.

    Space Complexity: O(N).

    Edge Cases & Notes:
    - `mp[key]` INSERTS a default-constructed value if `key` is absent! Use `mp.find(key)`
      or `mp.count(key)` when querying without mutating.
    - Default `std::hash<long long>` in GCC is identity `x -> x`, which is trivially
      hackable to O(N^2) on Codeforces! Always use `CustomHash` (splitmix64 + steady_clock).

    Related: 02_stl/unordered_set_usage.cpp
*/

#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <map>
#include <unordered_map>

struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
        return static_cast<size_t>(splitmix64(x + FIXED_RANDOM));
    }
};

int main() {
    std::map<int, int> ordered;
    ordered[10] = 1;
    ordered[5] = 2;
    assert(ordered.begin()->first == 5);
    assert(ordered.find(99) == ordered.end());
    assert(ordered.size() == 2);

    std::unordered_map<long long, int, CustomHash> safe_mp;
    safe_mp.reserve(1 << 10);
    safe_mp.max_load_factor(0.25f);
    safe_mp[1000000007LL] = 42;
    assert(safe_mp[1000000007LL] == 42);

    std::cout << "map_and_unordered_map tests passed\n";
    return 0;
}
