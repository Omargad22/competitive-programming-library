/*
    Algorithm: Coordinate Compression

    Description:
    Maps arbitrary large or negative values into dense 0-based indices [0, U - 1]
    while preserving relative order.

    When to Use:
    - Fenwick Tree / Segment Tree / Mo's Algorithm over values up to 10^9 or negative values.

    Time Complexity: O(N log N)
    Space Complexity: O(N)

    Edge Cases & Notes:
    - Empty input returns empty compressed array and empty unique table.
    - Keep the `vals` vector to map compressed index `id` back to original value `vals[id]`.

    Related: 02_stl/unique_and_erase.cpp, 05_data_structures/fenwick_tree.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

template <typename T>
struct CoordinateCompressor {
    std::vector<T> vals;

    explicit CoordinateCompressor(std::vector<T> input) : vals(std::move(input)) {
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    }

    int get(const T& x) const {
        return static_cast<int>(std::lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    }

    int size() const { return static_cast<int>(vals.size()); }
};

int main() {
    std::vector<long long> a = {1000000000LL, -50, 42, -50, 1000000000LL, 0};
    CoordinateCompressor<long long> cc(a);

    assert(cc.size() == 4);
    assert(cc.get(-50) == 0);
    assert(cc.get(0) == 1);
    assert(cc.get(42) == 2);
    assert(cc.get(1000000000LL) == 3);
    assert(cc.vals[cc.get(42)] == 42);

    std::cout << "coordinate_compression tests passed\n";
    return 0;
}
