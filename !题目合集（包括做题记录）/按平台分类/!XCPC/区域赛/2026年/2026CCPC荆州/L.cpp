#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

void solve() {
	int X, B, D;
	std::cin >> X >> B >> D;
	if(X <= B) {
		std::cout << 0 << '\n';
		return;
	}
	if(D >= B) {
		int ans = X / B - 1;
		if(X % B != 0) ans++;
		std::cout << ans << '\n';
		return;
	}
	int p2 = 1, ans = INF;
	for(int i = 0; i <= 30; i++) {
		if(X >= p2 * B) {
			int nowN = X - p2 * B;
			if(nowN % D != 0) nowN = nowN / D + 1;
			else nowN /= D;
			nowN += p2;
			ans = std::min(ans, nowN - 1);
		}
		else ans = std::min(ans, p2 - 1);
		p2 *= 2ll;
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
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
