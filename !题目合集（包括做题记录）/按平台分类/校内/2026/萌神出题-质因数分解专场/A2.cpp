#include<bits/stdc++.h>
#define int long long
const int N = 1e7 + 10, mod = 998244353;
int cnt, p[N];
bool vis[N];
long long n;
void init() {
	vis[1] = true;
	for(int i = 2; i < N; i++) {
		if(!vis[i]) {
			p[++cnt] = i;
		}
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] >= N) break;
			vis[i * p[j]] = true;
			if(i % p[j] == 0) break;
		}
	}
}
void solve() {
	std::cin >> n;
	int ans = 0;
	for(int i = 1; i <= cnt; i++) {
		if(n % p[i] == 0) {
			ans = p[i];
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
