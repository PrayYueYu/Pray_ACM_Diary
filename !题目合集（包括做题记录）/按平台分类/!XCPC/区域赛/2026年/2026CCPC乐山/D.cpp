#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N];
void solve() {
	std::cin >> n;
	int maxn = -1;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		maxn = std::max(maxn, a[i]);
	}
	if(maxn & 1) {
		for(int i = n; i >= 1; i--) {
			if(a[i] == maxn) {
				std::cout << i << '\n';
				return;
			}
		}
	}
	else {
		for(int i = 1; i <= n; i++) {
			if(a[i] == maxn) {
				std::cout << i << '\n';
				return;
			}
		}
	}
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
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
