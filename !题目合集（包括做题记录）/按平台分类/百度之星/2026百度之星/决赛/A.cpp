#include<bits/stdc++.h>
#define int long long 
const int N = 1e6 + 10, mod = 998244353;
int n, ans, S, ne[N], to[N], fi[N], num, vis[N], m, siz[N];
int f[N], a[N], now;
void init() {
	ans = 0; S = 1;
	for(int i = 0; i <= num + 1; i++) {
		ne[i] = to[i] = 0;
	}
	num = 0;
	for(int i = 0; i <= n + 1; i++) {
		fi[i] = 0;
		vis[i] = siz[i] = f[i] = 0;
	}
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa, int d) {
	if(vis[u]) {
		siz[u] += vis[u];
//		ans += d * vis[u];
	}
	f[u] = d;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u, d + 1);
		siz[u] += siz[v];
	}
}
void dfsx(int u, int fa) {
	if(now > m) return;
	int maxn = -1, id = 0;
	for(int i = fi[u]; i ; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		if(maxn < siz[v]) {
			maxn = siz[v];
			id = v;
		}
	}
	if(!id) return;
	int v = id;
	while(true) {
		if(now > m) break;
		if(siz[v] > m - (now - 1) - siz[v] + 1) {
			ans++;
			dfsx(v, u);
		}
		ans += f[a[now]] - f[u];
		now++;
	}
}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v); add(v, u);
	}
	
	for(int i = 1; i <= m; i++) {
		std::cin >> a[i];
		vis[a[i]]++;
	}
	dfs(1, 0, 0);
//	std::cout << ans << '\n';
	S = 1;
	now = 1;
	dfsx(1, 0);
	
	ans += f[S];
	std::cout << ans << '\n';
}
signed main() {
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*

*/
