#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], b[N], f[N], g[N];
int calc(int x, int y) {
	if(!x || !y || x > n || y > n) return 0;
	if(a[x] == b[y]) return 2;
	return 1;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	for(int i = 1; i <= n; i++) std::cin >> b[i];
	g[n + 1] = 0;
	g[n] = calc(n, n);
	for(int i = n - 1; i >= 1; i--) {
		g[i] = g[i + 1] + calc(i, i + 1) + calc(i + 1, i);
	}
	int ans = g[1];
	for(int i = 1; i <= n; i++) {
		f[i] = f[i - 1] + calc(i, i - 1) + calc(i, i);
		ans = std::max(ans, f[i] + g[i + 1] + calc(i + 1, i));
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
*/
