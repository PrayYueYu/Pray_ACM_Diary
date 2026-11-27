#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18, modx = 1000000007;
int n, m, ans[N], vis[N], chec[N];
std::vector<int> edge[N][10];
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= m; i++) {
		int u, v, c;
		std::cin >> u >> v >> c;
		edge[u][c].push_back(v);
	}
	std::vector<int> po;
	ans[1] = 0;
	chec[1] = 0;
	po.push_back(1);
	while(true) {
		std::vector<int> nex;
		if(!po.size()) break;
		for(auto u: po) vis[u] = true;
		int l = 0;
		for(int i = 0; i < po.size(); i++) {
			if(i != po.size() - 1 && ans[po[i]] == ans[po[i + 1]] && chec[po[i]] == chec[po[i + 1]]) continue;
			//×¢Òâ¿¨µ¥ hash 
			for(int j = 1; j <= 9; j++) {
				for(int k = l; k <= i; k++) {
					int u = po[k];
					for(auto v: edge[u][j]) {
						if(vis[v]) continue;
						vis[v] = true;
						nex.push_back(v);
						ans[v] = (ans[u] * 10ll + j) % mod;
						chec[v] = (chec[u] * 10ll + j) % modx;
					}
				}
			}
			l = i + 1;
		}
		po.clear();
		for(auto x: nex) po.push_back(x);
	}
	for(int i = 2; i <= n; i++) {
		std::cout << ans[i] << '\n';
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
