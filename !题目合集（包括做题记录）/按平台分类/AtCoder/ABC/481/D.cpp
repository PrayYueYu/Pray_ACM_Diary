#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int num, to[N], fi[N], ne[N], w[N];
int dis[N], n, m, s, t;
std::vector<int> edge[N];
void add(int u, int v, int c) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = c;
}
void dij() {
	std::priority_queue<std::pair<int, int>> q;
	dis[s] = 0;
	q.push({0, s});
	while(!q.empty()) {
		int u = q.top().second;
		int d = -q.top().first;
		q.pop();
		if(d != dis[u]) continue;
		for(int i = fi[u]; i; i = ne[i]) {
			int v = to[i];
			if(dis[v] > dis[u] + w[i]) {
				dis[v] = dis[u] + w[i];
				q.push({-dis[v], v});
			} 
		}
	}
}
void solve() {
	std::cin >> n >> m >> s >> t;
	for(int i = 1; i <= m; i++) {
		int u, v;
		std::cin >> u >> v;
		edge[u].push_back(v);
	}
	for(int i = 1; i <= n; i++) {
		dis[i] = INF;
		std::sort(edge[i].begin(), edge[i].end());
		int f = 0;
		for(auto x: edge[i]) {
			add(i, x, f);
			f = 1;
		}
	}
	dij();
	if(dis[t] == INF) std::cout << -1 << '\n';
	else std::cout << dis[t] << '\n';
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
test:
*/
