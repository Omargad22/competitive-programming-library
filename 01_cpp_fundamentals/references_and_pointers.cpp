/*
    Topic: References and Pointers

    Description:
    Passing large containers by const reference vs mutable reference, pointer
    indirection for optional/nullable targets (e.g., BST/Trie nodes), and std::swap.

    When to Use:
    - Always pass std::vector, std::string, etc. by `const T&` unless mutating or moving.
    - Use raw pointers or array indices (pool allocation) for dynamic tree nodes.

    Time Complexity: O(1) for reference/pointer binding (avoids O(N) copy).
    Space Complexity: O(1).

    Edge Cases & Notes:
    - Never return a reference or pointer to a local variable (dangling reference).
    - In CP, index-based node pools (`vector<Node>`) are often safer and faster than `new/delete`.

    Related: 05_data_structures/treap.cpp
*/

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

long long sum_const_ref(const std::vector<int>& arr) {
    long long s = 0;
    for (int x : arr) s += x;
    return s;
}

void scale_in_place(std::vector<int>& arr, int factor) {
    for (int& x : arr) x *= factor;
}

int* find_first(std::vector<int>& arr, int target) {
    for (int& x : arr) {
        if (x == target) return &x;
    }
    return nullptr;
}

int main() {
    std::vector<int> v = {1, 2, 3, 4, 5};
    assert(sum_const_ref(v) == 15);

    scale_in_place(v, 3);
    assert(sum_const_ref(v) == 45);

    int* p = find_first(v, 9);
    assert(p != nullptr && *p == 9);
    *p = 99;
    assert(v[2] == 99);

    assert(find_first(v, 1000) == nullptr);

    std::cout << "references_and_pointers tests passed\n";
    return 0;
}
