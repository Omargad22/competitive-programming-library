/*
    Algorithm: Suffix Automaton (SAM)

    Description:
    Minimal deterministic finite automaton recognizing all suffixes of a string S
    in O(N) states and O(N) transitions:
    - Count distinct substrings in O(N).
    - Check substring existence in O(|P|).
    - Compute Longest Common Substring of two strings in O(|S| + |T|).

    When to Use:
    - Distinct substrings, substring occurrence counts, LCS of two strings.

    Time Complexity: O(N * log(SIGMA)) or O(N * SIGMA) build.
    Space Complexity: O(N * SIGMA) (at most 2*N - 1 states).

    Edge Cases & Notes:
    - Each state `v` represents end-pos equivalence class of lengths
      `(len[link[v]], len[v]]`; so `len[v] - len[link[v]]` distinct substrings!

    Related: 08_string_algorithms/suffix_array_and_lcp.cpp
*/

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1;
        std::map<char, int> next;
    };

    std::vector<State> st;
    int last = 0;

    explicit SuffixAutomaton(int reserve_n = 0) {
        st.reserve(2 * reserve_n + 2);
        st.push_back(State{0, -1, {}});
    }

    void extend(char c) {
        int cur = static_cast<int>(st.size());
        st.push_back(State{st[last].len + 1, 0, {}});
        int p = last;
        while (p != -1 && !st[p].next.count(c)) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = static_cast<int>(st.size());
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    long long count_distinct_substrings() const {
        long long ans = 0;
        for (size_t i = 1; i < st.size(); ++i) {
            ans += st[i].len - st[st[i].link].len;
        }
        return ans;
    }

    int longest_common_substring(const std::string& t) const {
        int v = 0, l = 0, best = 0;
        for (char c : t) {
            while (v != 0 && !st[v].next.count(c)) {
                v = st[v].link;
                l = st[v].len;
            }
            if (st[v].next.count(c)) {
                v = st[v].next.at(c);
                ++l;
            }
            best = std::max(best, l);
        }
        return best;
    }
};

int main() {
    std::string s = "banana";
    SuffixAutomaton sam(static_cast<int>(s.size()));
    for (char c : s) sam.extend(c);

    assert(sam.count_distinct_substrings() == 15);
    assert(sam.longest_common_substring("ananas") == 5); // "anana"

    std::cout << "suffix_automaton tests passed\n";
    return 0;
}
