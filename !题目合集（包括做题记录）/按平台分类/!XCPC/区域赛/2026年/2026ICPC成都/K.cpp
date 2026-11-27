
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 1e5 + 10;
int n;
ll a[maxn], l[maxn];
inline bool check(ll x) {
    ll L = a[1] - x, R = a[1] + x;
    for (int i = 2; i <= n; i++) {
        ll lx = a[i] - x, rx = a[i] + x;
        ll nL = LLONG_MAX, nR = LLONG_MIN;
        bool flag = false;
        if (lx <= R - l[i]) {
            flag = true;
            nL = min(nL, lx);
            nR = max(nR, min(rx, R - l[i]));
        }
        if (L + l[i] <= rx) {
            flag = true;
            nL = min(nL, max(lx, L + l[i]));
            nR = max(nR, rx);
        }
        if (!flag) return false;
        L = nL;
        R = nR;
    }
    return true;
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 2; i <= n; i++) cin >> l[i];

    ll l = 0, r = 1e9;
    while (l < r) {
        ll mid = (l + r) >> 1;
        if (check(mid)) r = mid;
        else l = mid + 1;
    }
    cout << l << '\n';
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
