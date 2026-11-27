#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, d[N], fi[N], to[N], num, ne[N], s[N], S, m;
void init() {
	for(int i = 0; i <= n + 1; i++) {
		fi[i] = 0;
		d[i] = 0;
		s[i] = 0;
	}
	S = 0;
	for(int i = 0; i <= num + 1; i++) {
		ne[i] = to[i] = 0;
	}
	num = 0;
} 
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs1(int u, int F) {
	d[u] = d[F] + 1;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == F) continue;
		if(v == 1) S = u;
		dfs1(v, u);
	}
}
void dfs2(int u, int F, int sx) {
	s[u] = sx;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == F) continue;
		if(!sx) dfs2(v, u, v);
		else dfs2(v, u, sx);
	}
}
void solve() {
	std::cin >> n >> m;
	int F = false;
	S = 0;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v);
		add(v, u);
	}
	d[0] = -1;
	dfs1(n, 0);
	if(!F) dfs2(1, 0, 0);
	int maxn = d[S];
	for(int i = 1; i <= m; i++) {
		int x;
		std::cin >> x;
		if(s[x] != S) continue;
		maxn = std::max(maxn, d[x]);
	}
	std::cout << 1 + maxn << '\n';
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
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
