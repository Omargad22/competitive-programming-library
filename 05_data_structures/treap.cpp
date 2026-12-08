/*
    Algorithm: Randomized Treap (Split & Merge)

    Description:
    Balanced binary search tree combining BST property on keys and heap property
    on random priorities. Supports insert, erase, k-th element, and split/merge.

    When to Use:
    - Order statistics, splitting/merging sorted sets by key value in O(log N).

    Time Complexity: O(log N) expected per operation.
    Space Complexity: O(N).

    Edge Cases & Notes:
    - Always use a proper PRNG (`mt19937`) instead of `rand()` for priorities.
    - Store `sz` (subtree size) and call `pull(t)` after every structural change.

    Related: 05_data_structures/implicit_treap.cpp
*/

#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <utility>

struct Treap {
    struct Node {
        int key, sz;
        uint32_t prio;
        Node *l = nullptr, *r = nullptr;
        Node(int k, uint32_t p) : key(k), sz(1), prio(p) {}
    };

    Node* root = nullptr;
    std::mt19937 rng{42};

    static int size(Node* t) { return t ? t->sz : 0; }
    static void pull(Node* t) {
        if (t) t->sz = 1 + size(t->l) + size(t->r);
    }

    // Splits t into l (keys <= key) and r (keys > key)
    static void split(Node* t, int key, Node*& l, Node*& r) {
        if (!t) { l = r = nullptr; return; }
        if (t->key <= key) {
            split(t->r, key, t->r, r);
            l = t;
        } else {
            split(t->l, key, l, t->l);
            r = t;
        }
        pull(t);
    }

    static Node* merge(Node* l, Node* r) {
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

    void insert(int key) {
        Node *l, *r;
        split(root, key, l, r);
        root = merge(merge(l, new Node(key, rng())), r);
    }

    void erase_one(int key) {
        Node *l, *m, *r;
        split(root, key - 1, l, m);
        split(m, key, m, r);
        if (m) {
            Node* to_del = m;
            m = merge(m->l, m->r);
            delete to_del;
        }
        root = merge(merge(l, m), r);
    }

    // 0-indexed k-th smallest
    int kth(int k) const {
        Node* cur = root;
        while (cur) {
            int lsz = size(cur->l);
            if (k < lsz) cur = cur->l;
            else if (k == lsz) return cur->key;
            else { k -= lsz + 1; cur = cur->r; }
        }
        assert(false);
        return -1;
    }

    int count_less(int key) {
        Node *l, *r;
        split(root, key - 1, l, r);
        int res = size(l);
        root = merge(l, r);
        return res;
    }
};

int main() {
    Treap tr;
    for (int x : {10, 30, 20, 20, 5}) tr.insert(x);
    assert(Treap::size(tr.root) == 5);
    assert(tr.kth(0) == 5 && tr.kth(1) == 10 && tr.kth(2) == 20 && tr.kth(4) == 30);
    assert(tr.count_less(20) == 2);

    tr.erase_one(20);
    assert(Treap::size(tr.root) == 4);
    assert(tr.kth(2) == 20 && tr.kth(3) == 30);

    std::cout << "treap tests passed\n";
    return 0;
}
