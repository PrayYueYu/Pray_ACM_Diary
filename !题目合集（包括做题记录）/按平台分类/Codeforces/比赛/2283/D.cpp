#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int num, ne[N], to[N], fi[N];
int f[4][N], n;
void init() {
	for(int i = 0; i <= n + 2; i++) {
		fi[i] = 0;
		f[1][i] = f[2][i] = f[3][i] = 0;
	}
	for(int i = 0; i <= num + 2; i++) {
		ne[i] = to[i] = 0;
	}
	num = 0;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa, int S, int t) {
	f[t][u] = S;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		if(!S) dfs(v, u, v, t);
		else dfs(v, u, S, t); 
	}
}
bool check(int k, int t) {
	bool fx = false;
	for(int i = 1; i <= n; i++) {
		if(k - i >= 1 && k - i <= n && i != k - i) {
			if(f[t][i] != f[t][k - i]) {
				fx = true;
				break;
			}
		}
	}
	return fx;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v);
		add(v, u);
	}
	if((n + 1) & 1) {
		std::cout << n + 1 << '\n';
		return;
	}
	dfs(n, 0, 0, 1);
	dfs((n + 1) / 2, 0, 0, 2);
	dfs(1, 0, 0, 3);
	for(int i = n; i <= n + 2; i++) {
		if(check(i, i - n + 1)) {
			std::cout << i << '\n';
			return;
		}
	}
	std::cout << n + 1 << '\n';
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
