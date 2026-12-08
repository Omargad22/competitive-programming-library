/*
    Template: ICPC Team Template

    Description:
    Compact ICPC regional / World Finals team starter template with macros,
    debug stub, and fast I/O.

    When to Use:
    - ICPC contests and team practice sessions.

    Time Complexity: N/A
    Space Complexity: N/A
*/

#include <bits/stdc++.h>
using namespace std;

#define all(x) begin(x), end(x)
#define sz(x) static_cast<int>((x).size())
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pii = pair<int, int>;

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x) (void)0
#endif

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (cin >> n) {
        vi a(n);
        for (int& x : a) cin >> x;
        sort(all(a));
        cout << (sz(a) ? a[0] : 0) << '\n';
    }
    return 0;
}
