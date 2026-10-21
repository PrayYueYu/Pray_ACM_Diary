#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, a[N], sufmax[N];
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	sufmax[n + 1] = -INF;
	for(int i = n; i >= 1; i--) {
		sufmax[i] = std::max(sufmax[i + 1], a[i]);
	}
	if(m == 1) {
		std::cout << sufmax[1] << '\n';
		return;
	}
	std::multiset<int> ms;
	int ans = -INF, sum = 0;
	for(int i = 1; i < n; i++) {
		int maxn = sufmax[i + 1];
		if(ms.size() < m - 1) {
			ms.insert(a[i]);
			sum += a[i];
		}
		else {
			auto it = ms.end(); it--;
			if(a[i] < (*it)) {
				sum -= (*it);
				ms.erase(it);
				ms.insert(a[i]);
				sum += a[i];
			}
		}
		if(ms.size() == m - 1) {
			ans = std::max(ans, m * maxn - sum);
		}
	}
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
