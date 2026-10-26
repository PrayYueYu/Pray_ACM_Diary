#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k, cnt[N], a[N];
void solve() {
	std::cin >> n >> k;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		if(a[i] > k) continue;
		int t = i % k;
		if(!t) t = k;
		int x = (a[i] + 1 - t) % k;
		x = (x + k) % k;
		if(!x) x = k;
		cnt[x]++;
//		std::cout << x << '\n';
	}
	int ans = INF;
	for(int i = 1; i <= k; i++) {
		ans = std::min(ans, n - cnt[i]);
		cnt[i] = 0;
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
