#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, vis[N], p2[N];
void solve() {
	std::cin >> n;
	int k = 0;
	for(int i = 1; i <= n; i++) k |= i;
	k *= 2;
	int now = 0;
	for(int i = n; i >= 1; i--) {
		if(p2[i]) {
			if((now ^ (i * 2)) >> p2[i] & 1) {
				now ^= (i * 2);
				vis[i] = true;
			}
			else now ^= i;
		}
		else now ^= i;
	}
	int ck = 0;
	for(int i = 1; i <= n; i++) {
		if(vis[i]) ck ^= (i * 2);
		else ck ^= i;
		std::cout << vis[i] << ' ';
		vis[i] = false;
	}
	std::cout << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	for(int t = 1; t <= 20; t++) {
		p2[(1 << (t - 1))] = t;
	}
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
test:
*/
