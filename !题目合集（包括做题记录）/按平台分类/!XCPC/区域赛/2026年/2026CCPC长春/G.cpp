#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, m, bridge[N], dfn[N], low[N], timer, c[N], d[N], fa[N], r[N], p[N], l[N], rx[N];
std::vector<std::pair<int, int>> edge[N];
std::string a, b;
void init() {
	timer = 0;
	for(int i = 0; i <= n + 1; i++) {
		edge[i].clear();
		dfn[i] = low[i] = c[i] = d[i] = r[i] = p[i] = 0;
	}
	for(int i = 0; i <= m + 1; i++) bridge[i] = 0;
}
void add(int u, int v, int i) {
	edge[u].push_back({v, i});
	edge[v].push_back({u, i});
}
void dfs(int u, int pe) {
	dfn[u] = low[u] = ++timer;
	p[u] = d[u];
	for(auto x: edge[u]) {
		int v = x.first;
		int id = x.second;
	    if(id == pe) continue;
	    if(!dfn[v]) {
	        dfs(v, id);
	        p[u] ^= p[v];
	        low[u] = std::min(low[u], low[v]);
	        if(low[v] > dfn[u]) bridge[id] = true;
	    } else low[u] = std::min(low[u], dfn[v]);
	}
}
int getfa(int x) {
	if(x == fa[x]) return x;
	return fa[x] = getfa(fa[x]);
}
void merge(int x, int y) {
	int fax = getfa(x);
	int fay = getfa(y);
	if(fax == fay) return;
	fa[fax] = fay;
}
void solve() {
	std::cin >> n >> m;
	std::cin >> a >> b;
	c[0] = c[n + 1] = 0;
	for(int i = 0; i < n; i++) {
		fa[i + 1] = i + 1;
		int t1 = a[i] - '0';
		int t2 = b[i] - '0';
		if((t1 ^ t2)) c[i + 1] = 1;
		else c[i + 1] = 0;
	}
	for(int i = 0; i <= n; i++) {
		d[i] = (c[i] ^ c[i + 1]);
	}
	for(int i = 1; i <= m; i++) {
		std::cin >> l[i] >> rx[i];
		add(l[i] - 1, rx[i], i);
		add(rx[i], l[i] - 1, i);
		merge(l[i] - 1, rx[i]);
	}
	
	for(int i = 0; i <= n; i++) {
		if(!dfn[i]) {
			dfs(i, -1);
		}
	}
	
	int f = true;
	for(int i = 0; i <= n; i++) {
		int fai = getfa(i);
		r[fai] ^= d[i];
	}
	for(int i = 0; i <= n; i++) {
		int fai = getfa(i);
		if(fai != i) continue;
		if(r[i]) f = false;
	}
	for(int i = 1; i <= m; i++) {
//		std::cout << i << ' ' << bridge[i] << '\n';
		if(!f) {
			std::cout << 0;
			continue;
		}
		if(!bridge[i]) {
			std::cout << 1;
			continue;
		}
		int t = l[i] - 1;
		if(dfn[t] < dfn[rx[i]]) t = rx[i];
		if(!p[t]) std::cout << 1;
		else std::cout << 0;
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
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
