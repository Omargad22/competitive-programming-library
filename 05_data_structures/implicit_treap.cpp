/*
    Algorithm: Implicit Treap (Rope / Dynamic Array with Reverse & Range Sum)

    Description:
    Uses subtree size as an implicit key (index 0..N-1), supporting O(log N):
    - Insert / erase at arbitrary position
    - Split / merge subarrays (cut-and-paste!)
    - Range reverse (lazy `rev` flag) and range sum.

    When to Use:
    - Problems requiring cutting a subarray [l, r] and moving/reversing it.

    Time Complexity: O(log N) expected per operation.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Always call `push(t)` BEFORE reading `t->l`, `t->r`, or `t->sum`!

    Related: 05_data_structures/treap.cpp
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

struct ImplicitTreap {
    struct Node {
        ll val, sum;
        int sz = 1;
        uint32_t prio;
        bool rev = false;
        Node *l = nullptr, *r = nullptr;
        Node(ll v, uint32_t p) : val(v), sum(v), prio(p) {}
    };

    Node* root = nullptr;
    mt19937 rng{1337};

    static int size(Node* t) { return t ? t->sz : 0; }
    static ll get_sum(Node* t) { return t ? t->sum : 0; }

    static void push(Node* t) {
        if (t && t->rev) {
            swap(t->l, t->r);
            if (t->l) t->l->rev ^= 1;
            if (t->r) t->r->rev ^= 1;
            t->rev = false;
        }
    }

    static void pull(Node* t) {
        if (t) {
            t->sz = 1 + size(t->l) + size(t->r);
            t->sum = t->val + get_sum(t->l) + get_sum(t->r);
        }
    }

    // First `cnt` elements go to `l`, rest to `r`
    static void split(Node* t, int cnt, Node*& l, Node*& r) {
        if (!t) { l = r = nullptr; return; }
        push(t);
        int lsz = size(t->l);
        if (cnt <= lsz) {
            split(t->l, cnt, l, t->l);
            r = t;
        } else {
            split(t->r, cnt - lsz - 1, t->r, r);
            l = t;
        }
        pull(t);
    }

    static Node* merge(Node* l, Node* r) {
        push(l);
        push(r);
        if (!l || !r) return l ? l : r;
        if (l->prio > r->prio) {
            l->r = merge(l->r, r);
            pull(l);
            return l;
        } else {
            r->l = merge(l, r->l);
            pull(r);
            return r;
        }
    }

    void push_back(ll v) {
        root = merge(root, new Node(v, rng()));
    }

    void reverse_range(int l, int r) {
        Node *t1, *t2, *t3;
        split(root, l, t1, t2);
        split(t2, r - l + 1, t2, t3);
        if (t2) t2->rev ^= 1;
        root = merge(merge(t1, t2), t3);
    }

    ll range_sum(int l, int r) {
        Node *t1, *t2, *t3;
        split(root, l, t1, t2);
        split(t2, r - l + 1, t2, t3);
        ll ans = get_sum(t2);
        root = merge(merge(t1, t2), t3);
        return ans;
    }

    void to_vector(Node* t, vector<ll>& out) const {
        if (!t) return;
        push(t);
        to_vector(t->l, out);
        out.push_back(t->val);
        to_vector(t->r, out);
    }
};

int main() {
    ImplicitTreap tr;
    for (int i = 1; i <= 5; ++i) tr.push_back(i); // [1, 2, 3, 4, 5]
    tr.reverse_range(1, 3);                        // [1, 4, 3, 2, 5]
    assert(tr.range_sum(0, 2) == 8);               // 1 + 4 + 3

    vector<ll> v;
    tr.to_vector(tr.root, v);
    assert((v == vector<ll>{1, 4, 3, 2, 5}));

    cout << "implicit_treap tests passed\n";
    return 0;
}
