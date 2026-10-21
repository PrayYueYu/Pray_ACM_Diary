#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int f[N][N * 3][2][2], n, siz[N], sum[N];
int num, ne[N * 2], to[N * 2], fi[N * 2], w[N * 2];
void init() {
	for(int i = 0; i <= n; i++) {
		fi[i] = 0;
		siz[i] = sum[i] = 0;
	}
	for(int i = 0; i <= num; i++) {
		ne[i] = to[i] = w[i] = 0;
	}
	num = 0;
}
void add(int u, int v, int c) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = c;
}
void dfs(int u, int fa) {
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u);
		siz[u] += siz[v] + 1;
		sum[u] += sum[v] + w[i];
	}
	for(int i = 0; i <= 1; i++) {
		for(int j = 0; j <= 1; j++) {
			f[u][2 * siz[u]][i][j] = 2 * sum[u];
			f[u][0][i][j] = 0;
		}
	}
	int maxn = 0;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		
		for(int j = 2 * maxn; j >= 0; j--) {
			f[u][j + 2 * siz[v] + 2][1][1] = std::max(f[u][j + 2 * siz[v] + 2][1][1], f[u][j][1][1] + 2 * sum[v] + 2 * w[i]);
			for(int k = 0; k <= 2 * siz[v]; k++) {
				f[u][j + k + 1][1][1] = std::max(f[u][j + k + 1][1][1], f[u][j][0][1] + f[v][k][0][1] + w[i]);
			}
		}
		for(int j = 2 * maxn; j >= 0; j--) {
			f[u][j + 2 * siz[v] + 2][0][1] = std::max(f[u][j + 2 * siz[v] + 2][0][1], f[u][j][0][1] + 2 * w[i] + 2 * sum[v]);
			for(int k = 0; k <= 2 * siz[v]; k++) {
				f[u][j + k + 1][0][1] = std::max(f[u][j + k + 1][0][1], f[u][j][0][0] + w[i] + f[v][k][0][1]);
			}
		}
		for(int j = 2 * maxn; j >= 0; j--) {
			f[u][j + 2 * siz[v] + 2][0][0] = std::max(f[u][j + 2 * siz[v] + 2][0][0], f[u][j][0][0] + 2 * sum[v] + 2 * w[i]);
		}
		maxn += siz[v] + 1;
	}
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		for(int j = 2 * siz[v]; j >= 0; j--) {
			f[u][j][1][1] = std::max(f[u][j][1][1], f[v][j][1][1]);
		}
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		for(int j = 0; j < 2 * n; j++) {
			f[i][j][0][0] = f[i][j][0][1] = f[i][j][1][1] = -INF;
		}
	}
	for(int i = 1; i < n; i++) {
		int u, v, c;
		std::cin >> u >> v >> c;
		add(u, v, c);
		add(v, u, c);
	}
	dfs(1, 0);
	for(int i = 0; i < 2 * n - 1; i++) {
		int t = f[1][i][1][1];
		if(t <= -10000000000000) t = 0;
		std::cout << 2 * sum[1] - t << ' ';
	}
	std::cout << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
1
5
1 2 2
2 3 3
2 4 1
4 5 3
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
