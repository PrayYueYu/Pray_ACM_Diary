#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], f[N], g[N], h[N], p[N];
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
//		std::cin >> a[i];
	}
	std::sort(a + 1, a + n + 1);
	f[2] = (n - 2);
	g[2] = h[2] = 1;
	if(n == 2) f[2] = 1;
	int Pi = 1;
	p[0] = p[1] = 1;
	for(int i = 2; i <= n; i++) {
		p[i] = p[i - 1] * (i - 1) % mod;
	}
	f[2] = (f[2] * p[n - 2]) % mod;
	for(int i = 3; i <= n; i++) {
		Pi = Pi * (n - i + 1) % mod;
		g[i] = g[i - 1] * (n - i) % mod + g[i - 1] + h[i - 1] + Pi;
		g[i] %= mod;
		h[i] = (n - i) * h[i - 1] % mod + h[i - 1] + Pi;
		h[i] %= mod;
		if(i != n) f[i] = g[i] * (n - i) % mod;
		else f[i] = g[i];
		f[i] = f[i] * p[n - i] % mod;
	}
	int ALL = h[n], ans = 0;
	for(int i = 1; i <= n; i++) {
		int t = ((f[i] - ALL) % mod + mod) % mod;
		if(i == n) t = (t + ALL) % mod;
		ans = (ans + t * a[i]) % mod;
		std::cout << f[i] << ' ' << g[i] << ' ' << h[i] << '\n';
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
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
