#include<bits/stdc++.h>
#define int __int128
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
void print(int x) {
	if(x == 1) std::cout << "Mutsumi" << std::endl;
	else std::cout << "Mortis" << std::endl;
}
void solve() {
	int n, x, y, k;
	n = read(), k = read(), x = read(), y = read();
	if(n <= k) {
		print(1);
		return;
	}
	if(n % (k + 1) == 0) {
		print(2);
		return;
	}
	
	if((n % (k + 1)) * (y - 1) % (k + 1) == 0 && (n % (k + 1)) * (x * y - 1) % (k + 1) != 0) {
		print(2);
		return;
	}
	print(1);
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = read();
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
