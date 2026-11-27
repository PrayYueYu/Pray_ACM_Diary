#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10, mod = 998244353, INF = 1e18;
int num, ne[N], fi[N], to[N];
int n, k, s;
void init() {
	for(int i = 0; i <= num + 1; i++) {
		ne[i] = to[i] = 0;
	} num = 0;
	for(int i = 0; i <= n + 1; i++) {
		fi[i] = 0;
	}
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
int dfs(int u, int fa) {
	int d1 = INF, d2 = INF;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		int d = dfs(v, u) + 1; 
		if(d < d1) {
			std::swap(d1, d2);
			d1 = d;
		}
		else if(d < d2) d2 = d;
	}
	if(d1 == INF) return 0;
	if(d2 == INF) return d1;
	if(d1 + d2 <= k + 1) return 0;
	return d1; 
	
}
void solve() {
	std::cin >> n >> k >> s;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v); add(v, u);
	}
	
	if(!dfs(s, 0)) std::cout << "YES\n";
	else std::cout << "NO\n";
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
