/*
    Algorithm: Policy Based Data Structures (GNU PBDS Ordered Set)

    Description:
    GNU C++ Policy-Based Data Structure (`__gnu_pbds::tree`) providing an
    order-statistic Red-Black Tree with O(log N):
    - `order_of_key(k)`: number of elements strictly less than k.
    - `find_by_order(k)`: iterator to k-th smallest element (0-indexed).

    When to Use:
    - Dynamic order statistics, inversion counting, sliding window median.

    Time Complexity: O(log N) per operation.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Requires GCC (`__gnu_pbds`); not available in MSVC.
    - `ordered_set` stores unique keys. To allow duplicates (ordered_multiset),
      store `pair<T, int>` with a unique tie-breaker ID, or use `less_equal<T>`
      (note: with `less_equal<T>`, `find(x)` returns `end()`, and `lower_bound`/`upper_bound` swap!).
      Storing `pair<T, int>` is safer and cleaner.

    Related: 02_stl/set_and_multiset.cpp
*/

#include <cassert>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <functional>
#include <iostream>
#include <utility>

using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, std::less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
    ordered_set<int> os;
    os.insert(10);
    os.insert(30);
    os.insert(20);
    os.insert(20); // ignored (unique)

    assert(os.size() == 3);
    assert(*os.find_by_order(0) == 10);
    assert(*os.find_by_order(1) == 20);
    assert(*os.find_by_order(2) == 30);
    assert(os.find_by_order(3) == os.end());

    assert(os.order_of_key(10) == 0);
    assert(os.order_of_key(25) == 2);
    assert(os.order_of_key(100) == 3);

    // Ordered multiset via pair<int, int>
    ordered_set<std::pair<int, int>> oms;
    int uid = 0;
    oms.insert({5, uid++});
    oms.insert({5, uid++});
    oms.insert({10, uid++});
    assert(oms.order_of_key({6, 0}) == 2);
    assert(oms.find_by_order(1)->first == 5);

    std::cout << "pbds_ordered_set tests passed\n";
    return 0;
}
