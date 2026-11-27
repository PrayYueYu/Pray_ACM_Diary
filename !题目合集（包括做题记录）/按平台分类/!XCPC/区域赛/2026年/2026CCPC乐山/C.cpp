#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k;
void calc(int x) {
	if(__builtin_popcountll(x - 1) % 2 == 0) std::cout << "cat\n";
	else std::cout << "dog\n";
	return;
}
void solve() {
	std::cin >> n >> k;
	if(n <= k) {
		std::cout << "cat\n";
		return;
	}
	if(k == 1) {
		calc(n);
		return;
	}
	n -= k;
	int t = (n - 1) / (k + 1) + 2;
	calc(t);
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
