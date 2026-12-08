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

template <class F>
struct YCombinator {
    F f;
    template <class... Args>
    decltype(auto) operator()(Args&&... args) const {
        return f(*this, forward<Args>(args)...);
    }
};

template <class F>
YCombinator<decay_t<F>> make_y(F&& f) {
    return {forward<F>(f)};
}

int main() {
    // 1. Recursive lambda using C++14 generic auto&& self
    vector<vector<int>> adj = {{1, 2}, {0, 3}, {0}, {1}};
    vector<int> sub_size(4, 0);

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
    auto fib = make_y([](auto& self, int n) -> ll {
        if (n <= 1) return n;
        return self(n - 1) + self(n - 2);
    });
    assert(fib(10) == 55);

    cout << "lambda_functions tests passed\n";
    return 0;
}
