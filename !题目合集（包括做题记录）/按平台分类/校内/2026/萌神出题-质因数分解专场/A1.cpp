#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, cnt, vis[N], p[N];
void init() {
	vis[1] = true;
	for(int i = 2; i < N; i++) {
		if(!vis[i]) {
//			vis[i] = i;
			p[++cnt] = i;
		}
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] >= N) break;
			vis[i * p[j]] = p[j];
			if(i % p[j] == 0) break;
		}
	}
}
void solve() {
	std::cin >> n;
	int ans = INF;
	for(int i = 2; i <= sqrt(n); i++) {
		if(n % i == 0 && !vis[i]) {
			ans = i;
			break;
		}
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	init();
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
