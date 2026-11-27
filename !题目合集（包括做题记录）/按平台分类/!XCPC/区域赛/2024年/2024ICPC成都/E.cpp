#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int f[N], ne[N], to[N], fi[N], num;
int n, q, r[N][22], sum[N][22], g[N], dep[N], siz[N];
std::vector<int> pre[N], suf[N]; 
void init() {
	for(int i = 0; i <= num + 2; i++) {
		ne[i] = to[i] = 0;
	} num = 0;
	for(int i = 0; i <= n + 2; i++) {
		f[i] = fi[i] = r[i][0] = sum[i][0] = dep[i] = g[i] = 0;
		pre[i].clear();
		suf[i].clear();
		siz[i] = 0;
	}
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
int ksm(int x, int y) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		y >>= 1;
		x = x * x % mod;
	}
	return ans;
}
void dfs1(int u, int fa) {
	dep[u] = dep[fa] + 1;
	r[u][0] = fa;
	std::vector<int> po;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs1(v, u);
		po.push_back(v);
	}
	siz[u] = po.size();
	pre[u].resize(siz[u] + 2);
	suf[u].resize(siz[u] + 2);
	suf[u][siz[u] + 1] = pre[u][0] = 1;
	for(int i = 0; i < siz[u]; i++) pre[u][i + 1] = pre[u][i] * (f[po[i]] + 1) % mod;
	for(int i = siz[u] - 1; i >= 0; i--) suf[u][i + 1] = suf[u][i + 2] * (f[po[i]] + 1) % mod;
	f[u] = pre[u][siz[u]];
}
void dfs2(int u, int fa) {
	g[u] = f[u];
	int cnt = 0;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		cnt++; int t = f[v];
		f[u] = (f[fa] + 1) * pre[u][cnt - 1] % mod * suf[u][cnt + 1] % mod;
		f[v] = f[v] * (f[u] + 1) % mod;
		dfs2(v, u);
		f[v] = t;
		f[u] = (f[fa] + 1) * pre[u][siz[u]] % mod;
	}
}
void dfs(int u, int fa) {
	sum[u][0] = f[fa];
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u);
	}
}
std::pair<int, int> lca(int x, int y) {
    if(dep[x] < dep[y]) std::swap(x, y);
    int sumx = f[x] + f[y];
    for(int i = 20; i >= 0; i--) { 
        if(dep[r[x][i]] >= dep[y]) {
        	sumx += sum[x][i];
        	sumx %= mod;
            x = r[x][i];
        }
    }
    if(x == y) return {x, ((sumx - 2 * f[x]) % mod + mod) % mod};
    for(int i = 20; i >= 0; i--) {
        if(r[x][i] != r[y][i]) {
        	sumx += sum[x][i] + sum[y][i];
        	sumx %= mod;
            x = r[x][i];
            y = r[y][i];
        }
    }
    return {r[x][0], sumx};
}
void solve() {
	std::cin >> n >> q;
	for(int i = 2; i <= n; i++) {
		int x;
		std::cin >> x;
		add(i, x); add(x, i);
	}
	dfs1(1, 0);
	dfs(1, 0);
	dfs2(1, 0);
	
    for(int j = 1; j <= 20; j++) {
    	for(int i = 1; i <= n; i++) {
            r[i][j] = r[r[i][j - 1]][j - 1];
            sum[i][j] = sum[i][j - 1] + sum[r[i][j - 1]][j - 1];
            sum[i][j] %= mod;
        }
    }
    for(int i = 1; i <= q; i++) {
    	int x, y;
    	std::cin >> x >> y;
    	if(x == y) {
    		std::cout << g[x] << '\n';
    		continue;
		}
		else {
			auto ans = lca(x, y);
			std::cout << (g[ans.first] + ans.second) % mod << '\n';
		}
	}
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
