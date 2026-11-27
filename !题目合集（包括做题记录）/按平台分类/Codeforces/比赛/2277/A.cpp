#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], cnt[N], k;

void solve() {
	std::cin >> n >> k;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		cnt[a[i]]++;
	}
	int res = 0;
	for(int i = 0; i <= n + 1; i++) {
		if(cnt[i] + res < k || !cnt[i]) {
			std::cout << i << '\n';
			break;
		}
		res = cnt[i] + res - k;
	}
	for(int i = 1; i <= n; i++) {
		cnt[a[i]]--;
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
