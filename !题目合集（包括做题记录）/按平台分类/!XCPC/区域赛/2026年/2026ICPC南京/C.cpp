#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, k, x[N], y[N], h[N], vis[N];
int check(int x, int y) {
	if(x == 1 && y == 1) return 1;
	if(x == 1 && y == m) return 2;
	if(x == n && y == 1) return 3;
	if(x == n && y == m) return 4;
	return false;
}
void solve() {
	std::cin >> n >> m >> k;
	vis[1] = vis[2] = vis[3] = vis[4] = 0;
	for(int i = 1; i <= k; i++) {
		std::cin >> x[i] >> y[i] >> h[i];
		if(x[i] == 1 && y[i] == 1) vis[1]++;
		if(x[i] == 1 && y[i] == m) vis[2]++;
		if(x[i] == n && y[i] == 1) vis[3]++;
		if(x[i] == n && y[i] == m) vis[4]++;
	}
	int ans = 0, f = 1;
	for(int i = 1; i <= k; i++) {
		if(check(x[i], y[i])) {
			
		}
		else {
			f = -1;
		}
	}
	if(f == -1) {
		std::cout << -1 << '\n';
		return;
	}
	if(n == 1 && m == 1) ans = 0;
	else {
		if(n == 1 || m == 1) {
			ans += std::abs(vis[1] - vis[4]);
		}
		else {
			ans += std::abs(vis[1] - vis[4]) + std::abs(vis[2] - vis[3]);
		}
	}
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
