#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], k, cnt[N];

void solve() {
	std::cin >> n >> k;
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		cnt[i] = 0;
		for(int j = 0; j <= 6; j++) {
			if(a[i] >> j & 1) {
				cnt[i]++;
			}
		} 
		if(!(cnt[i] & 1)) ans++;
	}
	std::cout << ans << ' ';
	for(int i = 1; i <= k; i++) {
		int p, x;
		std::cin >> p >> x;
		if(!(cnt[p] & 1)) ans--;
		cnt[p] = 0; a[p] = x;
		for(int j = 0; j <= 6; j++) {
			if(a[p] >> j & 1) cnt[p]++;
		}
		if(!(cnt[p] & 1)) ans++;
		std::cout << ans << ' ';
	}
	std::cout << '\n';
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
*/
