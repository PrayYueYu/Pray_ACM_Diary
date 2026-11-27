#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, d, a[N], ne[N], vl[N], vr[N], f[N];
void init() {
	for(int i = 0; i <= n + 2; i++) {
		ne[i] = 0;
	}
}
void solve() {
	std::cin >> n >> d;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
//		if(i >= 2) a[i] = a[i] - a[1];
	}
//	a[1] = 0;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j < i; j++) {
			if(a[i] - a[j] <= d) {
				ne[i] = j;
				break;
			}
		}
	}
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		vl[0] = vr[0] = i;
		f[i] = 0;
		for(int j = i + 1; j <= n; j++) {
			if(!ne[j]) break;
			if(ne[j] <= i) f[j] = 1;
			else f[j] = f[ne[j]] + 1;
			if(!vl[f[j]]) {
				vl[f[j]] = vr[f[j]] = j;
			}
			else vr[f[j]] = j;
			if(vr[f[j] - 1] - std::max(vl[f[j] - 1], ne[j]) == 1) {
				ans++;
//				std::cout << i << ' ' << j << ' ' << f[j] << ' ' << vl[f[j] - 1] << ' ' << vr[f[j] - 1] << '\n';
			}
		}
		for(int j = i; j <= n; j++) {
			vl[f[j]] = vr[f[j]] = 0;
			f[j] = 0;
		}
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
//	freopen("migrate3.in", "r", stdin);
	int T = 1, rb;
	std::cin >> rb >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
