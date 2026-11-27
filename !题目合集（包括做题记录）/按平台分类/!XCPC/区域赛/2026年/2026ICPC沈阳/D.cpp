#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a, b, k;
void solve() {
	std::cin >> n >> a >> b >> k;
	if(n == 1) {
		std::cout << 1 << '\n';
		return;
	}
	if(a + b > n + 1 || a + b <= 2) {
		std::cout << -1 << '\n';
		return;
	}
	if(b == 1) {
		if(k == 1) {
			std::cout << 1 << '\n';
			return;
		}
		if(k <= a) {
			std::cout << n - a + k << '\n';
			return;
		}
		std::cout << n - k + 2 << '\n';
		return;
	}
	if(k <= a) {
		std::cout << n - a + k << '\n';
		return;
	}
	if(k < a + b - 1) {
		std::cout << n - k + 1 << '\n';
		return;
	}
	if(k == a + b - 1) {
		std::cout << 1 << '\n';
		return;
	}
	std::cout << n + 2 - k << '\n';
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
9 5 1 6
*/
