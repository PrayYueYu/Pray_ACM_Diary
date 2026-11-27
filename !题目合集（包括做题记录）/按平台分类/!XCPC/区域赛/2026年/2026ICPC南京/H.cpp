#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10, mod = 998244353, INF = 1e18;
int num, fi[N], to[N], ne[N];
int n, k, maxn[N], ans, InvAll, sz[N], a[N];
int fac[N], invfac[N];
std::vector<int> pre[N], suf[N];
void init() {
	for(int i = 0; i <= n + 1; i++) {
		pre[i].clear();
		suf[i].clear();
		maxn[i] = sz[i] = fi[i] = 0;
	}
	for(int i = 0; i <= num + 1; i++) {
		to[i] = ne[i] = 0;
	} num = 0;
	ans = 0;
}
int ksm(int x, int y) {
	int ansx = 1;
	while(y) {
		if(y & 1) ansx = ansx * x % mod;
		x = x * x % mod;
		y >>= 1;
	}
	return ansx;
}
void prex() {
	fac[0] = 1;
	for(int i = 1; i <= 1000000; i++) fac[i] = fac[i - 1] * i % mod;
	invfac[1000000] = ksm(fac[1000000], mod - 2);
	for(int i = 999999; i >= 0; i--) invfac[i] = invfac[i + 1] * (i + 1) % mod;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
int C(int x, int y) {
	if(y > x) return 0;
	return (fac[x] * invfac[y] % mod * invfac[x - y]) % mod;
}
void dfs1(int u, int fa) {
	sz[u] = 1;
	maxn[u] = a[u];
	int cnt = 0;
	std::vector<int> po;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs1(v, u);
		sz[u] += sz[v];
		maxn[u] = std::max(maxn[v], maxn[u]);
		cnt++;
		po.push_back(v);
	}
	pre[u].resize(cnt + 2);
	suf[u].resize(cnt + 2);
	suf[u][cnt + 1] = pre[u][0] = 0;
	for(int i = 0; i < cnt; i++) pre[u][i + 1] = std::max(pre[u][i], maxn[po[i]]);
	for(int i = cnt - 1; i >= 0; i--) suf[u][i + 1] = std::max(suf[u][i + 2], maxn[po[i]]);
}
void dfs2(int u, int fa) {
	int cnt = 0;
	
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		else {
			cnt++;
			int t = sz[u] - sz[v];
			if(k - (t - 1) >= 0) {
				int maxnx = std::max({pre[u][cnt - 1], suf[u][cnt + 1], a[u], maxn[fa]});
				ans += InvAll * C(n - 1 - t, k - (t - 1)) % mod * maxnx % mod;
				ans %= mod;
			}
		}
	}
	if(fa) {
		int t = sz[u] - sz[fa];
		if(k - (t - 1) >= 0) {
			int maxnx = std::max({pre[u][cnt], a[u]});
			ans += InvAll * C(n - 1 - t, k - (t - 1)) % mod * maxnx % mod;
			ans %= mod;
		}
	}
	
	cnt = 0;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		cnt++;
		int t1 = maxn[u], t2 = maxn[v];
		maxn[u] = std::max({pre[u][cnt - 1], suf[u][cnt + 1], maxn[fa], a[u]});
		maxn[v] = std::max(maxn[v], maxn[u]);
		sz[u] -= sz[v];
		sz[v] += sz[u];
		dfs2(v, u);
		sz[v] -= sz[u];
		sz[u] += sz[v];
		maxn[u] = t1;
		maxn[v] = t2;
	}
}
void solve() {
	std::cin >> n >> k;
	InvAll = ksm(C(n - 1, k), mod - 2);
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v); add(v, u);
	}
	dfs1(1, 0);
	dfs2(1, 0);
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	prex();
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
