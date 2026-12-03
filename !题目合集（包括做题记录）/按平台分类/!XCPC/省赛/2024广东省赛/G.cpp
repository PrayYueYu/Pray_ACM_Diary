#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

int check(int l1, int r1, int l2, int r2) {
	if(l1 > r2) return 0;
	if(l2 > r1) return 0;
	return std::min(r1, r2);
}
void solve() {
	int L, R, d;
	std::cin >> L >> R;
	d = R - L;
	int ans = d / 2;
	for(int i = 1; i <= std::min(d, 1000000ll); i++) {
		if(R / i - (L - 1) / i >= 2) {
			ans = std::max(ans, i);
		}
	}
	for(int i = 2; i <= 1000000; i++) {
		int l = R / (i + 1) + 1, r = R / i;
		
		if(l > d) continue;
		r = std::min(r, d);
		
		int lx = (L - 1) / (i - 1) + 1, rx = d;
		
		if(lx > d) continue;
//		if(i == 2) {
//			std::cout << l << ' ' << r << '\n';
//			std::cout << lx << ' ' << rx << ' ' << d << '\n';
//		}
		ans = std::max(ans, check(l, r, lx, rx));
	}
	std::cout << ans << '\n';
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
1
19580905336 99295489037

49647744518
----------------------
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
*/
