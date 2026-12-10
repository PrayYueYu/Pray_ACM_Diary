#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, m, vis[N];
std::vector<int> v[N];
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			int x;
			std::cin >> x;
			v[j].push_back(x);
		}
	}
	for(int i = 1; i <= m; i++) std::sort(v[i].begin(), v[i].end());
	std::set<int> s;
	for(auto x: v[1]) s.insert(x);
	int cnt = 0;
	for(int i = 2; i <= m; i++) {
		for(int j = 0; j < n; j++) {
			auto it = s.upper_bound(v[i][j]);
			if(it == s.end()) {
				vis[j] = true;
				continue;
			}
			s.erase(it); cnt++;
		}
		for(int j = 0; j < n; j++) {
			if(vis[j]) s.insert(v[i][j]);
			vis[j] = false;
		}
	}
	if(cnt >= n) std::cout << "YES\n";
	else std::cout << "NO\n";
	for(int i = 1; i <= m; i++) v[i].clear();
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
