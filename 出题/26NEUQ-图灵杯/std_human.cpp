#include<bits/stdc++.h>
const int N = 5e5 + 10, mod = 998244353, INF = 1e18;
int ne[N], to[N], fi[N], num, w[N];
int ans, n, siz[N], r[N];
void init() {
	for(int i = 0; i <= n + 1; i++) {
		fi[i] = 0;
		siz[i] = r[i] = 0;
	}
	for(int i = 0; i <= num + 1; i++) {
		ne[i] = to[i] = w[i] = 0;
	} num = 0;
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
		siz[u] += siz[v];
		if(w[i] == 1) r[u] += r[v] + 1;
	}
	ans += siz[u] - r[u];
	siz[u]++;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i < n; i++) {
		int u, v;
		char c;
		std::cin >> u >> v >> c;
		add(u, v, (c == '<')); add(v, u, (c == '>'));
	}
	ans = 0;
	dfs(1, 0);
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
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
*/
