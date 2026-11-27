#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int f, n, m, a[N], vis[N], visx[N];
std::vector<int> edge[N], ans[N];
void dfs(int u, int fa) {
//	std::cout << u << ' ' << fa << '\n';
	for(auto v: edge[u]) {
		if(vis[v]) continue;
		if(a[u] + 1 == a[v]) {
			ans[u].push_back(v);
			vis[v] = true;
			dfs(v, u);
		}
	}
}
void check(int u, int fa, int d) {
	if(a[u] != d) {
		f = false;
		return;
	}
	for(auto v: ans[u]) {
		if(vis[v]) continue;
		vis[v] = true;
		check(v, u, d + 1);
	}
}
void solve() {
	std::cin >> n >> m;
	int s = 0;
	f = true;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		if(!a[i]) {
			if(s) f = false;
			s = i;
		}
	}
	if(!f || !s) {
		std::cout << -1 << '\n';
		return;
	}
	for(int i = 1; i <= n; i++) {
		int cnt;
		std::cin >> cnt;
		for(int j = 1; j <= cnt; j++) {
			int x;
			std::cin >> x;
			edge[i].push_back(x);
		}
	}
	vis[s] = true;
	dfs(s, 0);
	for(int i = 1; i <= n; i++) 
		if(!vis[i]) f = false;
	if(!f) {
		std::cout << -1;
		return;
	}
	for(int i = 1; i <= n; i++) {
		for(auto x: ans[i]) visx[x] = true;
		for(auto x: edge[i]) {
			if(visx[x]) continue;
			ans[i].push_back(x);
		}
		for(auto x: edge[i]) visx[x] = false;
	}
	for(int i = 1; i <= n; i++) vis[i] = false;
	vis[s] = true;
	check(s, 0, 0);
	if(!f) {
		std::cout << -1;
		return;
	}
	std::cout << s << '\n';
	for(int i = 1; i <= n; i++) {
		for(auto x: ans[i]) std::cout << x << ' ';
		std::cout << '\n';
	}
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
