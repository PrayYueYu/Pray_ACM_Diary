#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int l, r;
    cin >> l >> r;
    int ans = 1;
    int pre = r, maxr = r;
    for (int i = 2; i <= n; ++i) {
        cin >> l >> r;
        maxr = max(maxr, r);
        if (l >  pre) {
            ++ans;
            pre = maxr;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) 
        solve();
    
    return 0;
}
