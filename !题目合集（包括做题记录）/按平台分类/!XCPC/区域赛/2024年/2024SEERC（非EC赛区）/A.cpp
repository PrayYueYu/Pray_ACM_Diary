#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int ne[N], to[N], fi[N], num;
int n, deg[N];
struct S {
	int a, b, c;
};
std::vector<S> ans;
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa, int S) {
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		for(int j = fi[v]; j; j = ne[j]) {
			int vx = to[j];
			if(vx == u) continue;
			ans.push_back({S, v, vx});
		}
		dfs(v, u, S);
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v);
		add(v, u);
		deg[u]++;
		deg[v]++;
	}
	int maxn = -1, id = 0;
	for(int i = 1; i <= n; i++) {
		if(maxn < deg[i]) {
			maxn = deg[i];
			id = i;
		}
	}
	dfs(id, 0, id);
	std::cout << n - 1 - deg[id] << '\n';
	for(auto x: ans) std::cout << x.a << ' ' << x.b << ' ' << x.c << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
