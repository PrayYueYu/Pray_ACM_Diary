#include <bits/stdc++.h>
using namespace std;


void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> ed(m + 1, vector<int>(3));
    vector<int> a(n + 1);
    for (int i = 1; i <= m; ++i) {
        int x, y, z;
        cin >> x >> y >> z;
        a[x] |= z;
        a[y] |= z;
        ed[i] = {x, y, z};
    }

    for (int i = 1; i <= m; ++i) {
        if ((a[ed[i][0]] & a[ed[i][1]]) != ed[i][2]) {
            cout << -1 << '\n';
            return ;
        }
    }
    long long tot = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] > (1 << k) - 1) {
            cout << -1 << '\n';
            return ;
        }
        tot += a[i];
    }
    cout << tot << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
