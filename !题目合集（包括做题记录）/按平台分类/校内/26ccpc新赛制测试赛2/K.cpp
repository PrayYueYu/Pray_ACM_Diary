#include<bits/stdc++.h>
#define int long long
const int N = 2e4 + 10, mod = 998244353, INF = 1e18;
int ne[N], to[N], fi[N], num;
int n, K, f[N][21], vis[N], ans[N];
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs1(int u, int fa) {
	for(int i = 0; i <= K; i++) f[u][i] = 0;
	if(vis[u]) f[u][1] = 1;
	else f[u][0] = 1;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs1(v, u);
		for(int j = K; j >= 0; j--) {
			for(int k = j; k >= 0; k--) {
				f[u][j] = (f[u][j] + f[u][k] * f[v][j - k] % mod) % mod;
			}
		}
	}

}
int ksm(int x, int y) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		y >>= 1;
		x = x * x % mod;
	}
	return ans;
}
void dfs2(int u, int fa) {
	ans[u] = f[u][K];
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		for(int j = 0; j <= K; j++) {
			for(int k = 0; k < j; k++) {
				f[u][j] = ((f[u][j] - f[u][k] * f[v][j - k] % mod) % mod + mod) % mod;
			}
			f[u][j] = f[u][j] * ksm((f[v][0] + 1), mod - 2) % mod;
		}
		for(int j = K; j >= 0; j--) {
			for(int k = j; k >= 0; k--) {
				f[v][j] = (f[v][j] + f[v][k] * f[u][j - k] % mod) % mod;
			}
		}
		dfs2(v, u);
		for(int j = 0; j <= K; j++) {
			for(int k = 0; k < j; k++) {
				f[v][j] = ((f[v][j] - f[v][k] * f[u][j - k] % mod) % mod + mod) % mod;
			}
			f[v][j] = f[v][j] * ksm((f[u][0] + 1), mod - 2) % mod;
		}
		for(int j = K; j >= 0; j--) {
			for(int k = j; k >= 0; k--) {
				f[u][j] = (f[u][j] + f[u][k] * f[v][j - k] % mod) % mod;
			}
		}
	}
}
void solve() {
	std::cin >> n >> K;
	for(int i = 1; i <= n; i++) std::cin >> vis[i];
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v); add(v, u);
	}
	dfs1(1, 0);
	dfs2(1, 0);
	for(int i = 1; i <= n; i++) {
		std::cout << ans[i] << ' ';
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
4 1
0 1 0 0
1 2
1 3
2 4
*/
