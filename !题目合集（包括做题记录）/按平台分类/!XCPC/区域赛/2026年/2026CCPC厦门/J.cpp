#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10, mod = 998244353, INF = 1e18;
int ne[N], to[N], fi[N], num;
int n, cnt[N], r[N];
std::vector<int> ans;
void init() {
	for(int i = 0; i <= n + 1; i++) {
		cnt[i] = r[i] = 0;
		fi[i] = 0;
	}
	ans.clear();
	for(int i = 0; i <= num + 1; i++) {
		ne[i] = to[i] = 0;
	} num = 0;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void update(int u) {
	for(int i = fi[u]; i; i = ne[i]) 
		cnt[to[i]]++;
}
void dfs(int u, int fa) {
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u);
	}
	if(cnt[u] >= (r[u] + 1) / 2) update(u);
	else if(cnt[u] + 1 < (r[u] + 1) / 2) {
		update(u);
		ans.push_back(u);
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		add(u, v); add(v, u);
		r[u]++; r[v]++;
	}
	dfs(1, 0);
	if(cnt[1] + 1 == (r[1] + 1) / 2) ans.push_back(1);
	std::cout << ans.size() << '\n';
	for(auto x: ans) std::cout << x << ' ';
	std::cout << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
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
