#include<bits/stdc++.h>
#define int long long
const int N = 1e4 + 10, mod = 998244353, INF = 1e18;
int a[N], n, p[N], vis[N], cnt, p2[N], f[N][N], g[N];
void init() {
	vis[1] = 1;
	for(int i = 2; i < N; i++) {
		if(!vis[i]) {
			vis[i] = i;
			p[++cnt] = i;
		}
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] >= N) break;
			vis[i * p[j]] = p[j];
			if(i % p[j] == 0) break;
		}
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	std::sort(a + 1, a + n + 1);
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		for(int j = i; j <= n; j++) {
			if(i == j) {
				ans += a[i];
				ans %= mod;
				continue;
			}
			int d = j - i - 1;
			ans = (ans + p2[d] * f[a[i]][a[j]] % mod) % mod;
		}
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	freopen("1.in", "r", stdin);
	init();
	p2[0] = 1; g[1] = 1;
	for(int i = 1; i < N; i++) {
		if((i / vis[i]) % vis[i] == 0) {
			g[i] = g[i / vis[i]];
		}
		else g[i] = g[i / vis[i]] * vis[i];
		p2[i] = p2[i - 1] * 2ll % mod;
	}
	for(int i = 1; i < N; i++) {
		f[i][i] = i;
		int cnt = 0;
		for(int j = i + 1; j < N; j++) {
			if(i == 1) {
				f[i][j] = 1;
				continue;
			}
			if(j > i && g[i] % g[j] == 0) {
				f[i][j] = f[i - 1][j - 1];
			}
			else f[i][j] = f[i][j - 1];
			if(f[i][j] != f[i][j - 1]) cnt++;
		}

	}
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
1
2
177 243
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
