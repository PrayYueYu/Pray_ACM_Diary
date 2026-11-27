#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

int n, a[N];
void solve() {
	std::cin >> n;
	int minn = INF;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		minn = std::min(a[i], minn);
	}
	if(!minn) {
		std::cout << n << '\n';
		return;
	}
	if(minn >= n) {
		std::cout << 0 << '\n';
	}
	else std::cout << n << '\n';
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
