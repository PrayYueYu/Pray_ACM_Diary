#include<bits/stdc++.h>
#define int long long
const int N = 5e3 + 10, mod = 998244353, INF = 1e18;
int ne[2 * N], fi[2 * N], to[2 * N], num;
int tim, n, re[N], dfn[N], sum[N][N], siz[N];
std::string s;
void init() {
	for(int i = 0; i <= num + 1; i++) {
		ne[i] = to[i] = 0;
	}
	num = 0;
	for(int i = 0; i <= n + 1; i++) {
		siz[i] = re[i] = dfn[i] = fi[i] = 0;
	}
	for(int i = 1; i <= tim; i++) {
		for(int j = 1; j <= tim; j++) {
			sum[i][j] = 0;
		}
	}
	tim = 0;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa) {
	dfn[u] = ++tim;
	re[tim] = u;
	siz[u] = 1;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u);
		siz[u] += siz[v];
	}
}
int calc(int l1, int r1, int l2, int r2) {
	if(l1 > l2 || r1 > r2) return 0;
	int ans = sum[l1][r1] - sum[l1][r2 + 1] - sum[l2 + 1][r1] + sum[l2 + 1][r2 + 1];
	ans = (ans % mod + mod) % mod;
	return ans;
}
void solve() {
	std::cin >> n;
	std::cin >> s;
	s = " " + s;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v); add(v, u);
	}
	dfs(1, 0);
	for(int i = 0; i <= tim + 1; i++) {
		sum[tim + 1][i] = sum[i][tim + 1] = 0;
	}
	int ans = 0;
	for(int i = tim; i >= 1; i--) {
		for(int j = tim; j >= 1; j--) {
			int u = re[i], v = re[j];
			int now = calc(i + 1, j + 1, i + siz[u] - 1, j + siz[v] - 1);
			if(s[u] == s[v]) now = (now + 1) % mod;
			else now = 0;
			ans = (ans + now) % mod;
			sum[i][j] = ((sum[i + 1][j] + sum[i][j + 1] - sum[i + 1][j + 1] + now) % mod + mod) % mod;
		}
	}
	for(int i = 1; i <= n; i++) {
	    int L = dfn[i], R = dfn[i] + siz[i] - 1;
	    int res = calc(L, L, R, R);
	    std::cout << res << " \n"[i == n];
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
