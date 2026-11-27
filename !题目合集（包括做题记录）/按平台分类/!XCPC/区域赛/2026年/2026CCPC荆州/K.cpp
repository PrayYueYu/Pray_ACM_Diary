#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int ans, n, a[N], p[N], vis[N];
std::vector<int> v;
bool check(int x, int y) {
	if(v[x] >= 2 && !vis[v[x] - 1] && std::abs(a[v[x] - 1] - a[v[y]]) == 1) return true;
	if(v[x] < n && !vis[v[x] + 1] && std::abs(a[v[x] + 1] - a[v[y]]) == 1) return true;
	return false;
}
void dfs(int t, int sum) {
	if(t == v.size()) {
		for(int i = 0; i < v.size(); i++) {
			for(int j = 0; j < v.size(); j++) {
				if(!vis[v[i]] || !vis[v[j]]) continue;
				if(!check(i, j)) return;
			}
		}
		ans = std::min(ans, n - sum);
		return;
	}
	vis[v[t]] = true;
	dfs(t + 1, sum + 1);
	vis[v[t]] = false;
	dfs(t + 1, sum);
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		p[a[i]] = i;
	}
	ans = n;
	for(int i = 1; i <= n; i++) {
		v.clear();
		std::set<int> s;
		s.insert(i);
		if(i >= 2) {
			int t = a[i - 1] - 1;
			if(p[t]) s.insert(p[t]);
			t = a[i - 1] + 1;
			if(p[t]) s.insert(p[t]);
		}
		if(i < n) {
			int t = a[i + 1] - 1;
			if(p[t]) s.insert(p[t]);
			t = a[i + 1] + 1;
			if(p[t]) s.insert(p[t]);
		}
		for(auto t: s) v.push_back(t);
		dfs(0, 0);
	}
	std::cout << ans << '\n';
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
