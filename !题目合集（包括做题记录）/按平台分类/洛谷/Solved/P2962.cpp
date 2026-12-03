#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int n, m, ans = INF, ALL;
std::vector<int> edge[N];
std::map<int, int> mp;
void dfs1(int x, int op, int now) {
	if(x == n / 2 + 1) {
		if(!mp[now]) mp[now] = op + 1;
		else mp[now] = std::min(mp[now], op + 1);
		return;
	}
	dfs1(x + 1, op, now);
	for(auto v: edge[x]) {
		now ^= (1ll << v);
	}
	now ^= (1ll << x);
	dfs1(x + 1, op + 1, now);
}
void dfs2(int x, int op, int now) {
	if(x == n + 1) {
		int t = (ALL ^ now);
		if(mp[t] || !t) ans = std::min(ans, op + mp[t]);
		return;
	}
	dfs2(x + 1, op, now);
	for(auto v: edge[x]) {
		now ^= (1ll << v);
	}
	now ^= (1ll << x);
	dfs2(x + 1, op + 1, now);
}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= m; i++) {
		int u, v;
		std::cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	for(int i = 1; i <= n; i++) {
		ALL ^= (1ll << i);
	}
	dfs1(1, 0, 0); dfs2(n / 2 + 1, 0, 0);
	std::cout << ans - 1;
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
