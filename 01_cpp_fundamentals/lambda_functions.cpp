/*
    Topic: Lambda Functions

    Description:
    C++14/17 lambda expressions, capture modes ([&], [=], init-captures), generic
    lambdas (auto), and recursive lambdas (self-passing `auto&& self` or Y-combinator).

    When to Use:
    - Inline DFS/BFS/DP helpers inside main() without global state.
    - Custom comparators for std::sort and std::priority_queue.

    Time Complexity: Zero overhead (inlined by compiler).
    Space Complexity: O(size of captured variables).

    Edge Cases & Notes:
    - Avoid `std::function<void(int)>` for recursive DFS in tight loops due to
      heap/virtual-call overhead; prefer `auto dfs = [&](auto&& self, int u) -> void { ... }`.
    - Capturing `[&]` is convenient inside `solve()`, but beware dangling references
      if the lambda outlives the scope.

    Related: 01_cpp_fundamentals/custom_comparators.cpp
*/

#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

template <class F>
struct YCombinator {
    F f;
    template <class... Args>
    decltype(auto) operator()(Args&&... args) const {
        return f(*this, std::forward<Args>(args)...);
    }
};

template <class F>
YCombinator<std::decay_t<F>> make_y(F&& f) {
    return {std::forward<F>(f)};
}

int main() {
    // 1. Recursive lambda using C++14 generic auto&& self
    std::vector<std::vector<int>> adj = {{1, 2}, {0, 3}, {0}, {1}};
    std::vector<int> sub_size(4, 0);

    auto dfs = [&](auto&& self, int u, int p) -> int {
        int sz = 1;
        for (int v : adj[u]) {
            if (v != p) sz += self(self, v, u);
        }
        return sub_size[u] = sz;
    };

    assert(dfs(dfs, 0, -1) == 4);
    assert(sub_size[1] == 2 && sub_size[2] == 1 && sub_size[3] == 1);

    // 2. Y-combinator style (clean call syntax without passing self)
    auto fib = make_y([](auto& self, int n) -> long long {
        if (n <= 1) return n;
        return self(n - 1) + self(n - 2);
    });
    assert(fib(10) == 55);

    std::cout << "lambda_functions tests passed\n";
    return 0;
}
