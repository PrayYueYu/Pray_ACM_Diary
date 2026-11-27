#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

void solve() {
	int l, r;
	std::cin >> l >> r;
	if(l == 0) {
		if(r > 0) std::cout << r - 1 << '\n';
		else std::cout << 0 << '\n';
		return;
	}
	if(l > 0) {
		std::cout << r - l << '\n';
		return;
	}
	if(r == 0) {
		std::cout << -l - 1 << '\n';
		return;
	}
	if(r < 0) std::cout << r - l << '\n';
	else {
		int x = -l, y = r;
		if(x == y) std::cout << 0 << '\n';
		else if(std::abs(x - y) == 1) std::cout << 0 << '\n';
		else {
			std::cout << std::abs(x - y) - 1 << '\n';
		}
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
