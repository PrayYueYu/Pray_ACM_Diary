#include<bits/stdc++.h>
#define int __int128
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
void solve() {
	int a, b, ha, hb;
	a = read(), b = read(), ha = read(), hb = read();
	int t = hb / a;
	for(int i = std::max((__int128)0, t - 2); i <= t + 2; i++) {
		if(hb - i * a > 0 && hb - (i + 1) * a <= 0) {
			t = i;
			break;
		}
	}
	if(ha - (t + 4) * b > 0) std::cout << "YES\n";
	else std::cout << "NO\n"; 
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
test:
*/
