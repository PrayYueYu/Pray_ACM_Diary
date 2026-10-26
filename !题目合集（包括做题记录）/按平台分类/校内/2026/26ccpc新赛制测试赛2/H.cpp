#include<bits/stdc++.h>
#define int long long
const int N = 1e4 + 10, mod = 998244353, INF = 1e18;
int ne[N], to[N], fi[N], num, f[N][16], dep[N], a[N], n, fa[N];
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int F) {
	dep[u] = dep[F] + 1;
	f[u][0] = F;
	for(int i = 1; i <= 15; i++) {
		f[u][i] = f[f[u][i - 1]][i - 1];
		
	}
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		dfs(v, u);
	}
}
int LCA(int x, int y) {
	if(dep[x] < dep[y]) std::swap(x, y);
	for(int i = 15; i >= 0; i--) {
		if(dep[f[x][i]] >= dep[y]) {
			x = f[x][i];
		}
	}
	if(x == y) return x;
	for(int i = 15; i >= 0; i--) {
		if(f[x][i] != f[y][i]) {
			x = f[x][i];
			y = f[y][i];
		}
	}
	return f[x][0];
}

void solve() {
	int id;
	std::cin >> id;
	if(id == 1) {
		std::cin >> n;
		for(int i = 2; i <= n; i++) std::cin >> fa[i];
		for(int i = 1; i <= n; i++) std::cin >> a[i];
		std::cout << n << std::endl;
		for(int i = 2; i <= n; i++) std::cout << fa[i] << ' ';
		std::cout << std::endl;
		for(int i = 1; i <= n; i++) std::cout << a[i] << ' ';
		std::cout << std::endl;
		return;
	}
	std::cin >> n;
	for(int i = 2; i <= n; i++) {
		std::cin >> fa[i];
		add(fa[i], i);
	}
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	a[0] = INF;
	dfs(1, 0);
	int q;
	std::cin >> q;
	for(int i = 1; i <= q; i++) {
		int u, v;
		std::cin >> u >> v;
		int lca = LCA(u, v);
		int minn = INF, cnt = 0;
		while(true) {
			if(a[u] < minn) {
				minn = a[u];
				cnt = 1;
			}
			else if(a[u] == minn) cnt++;
			if(u == lca) break;
			u = fa[u];
		}
		while(true) {
			if(a[v] < minn) {
				minn = a[v];
				cnt = 1;
			}
			else if(minn == a[v]) cnt++;
			if(v == lca) break;
			v = fa[v];
		}
		if(minn == a[lca]) cnt--;
		std::cout << minn << ' ' << cnt << std::endl;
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
*/
