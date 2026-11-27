#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 2e18;
int l, r, p2[100], c[100];
void solve() {
	std::cin >> l >> r;
	int ans = 0;
	for(int i = l; i <= r; i++) {
		int now = i - 1, sum = 0, minn = INF;
		if(i == 0) continue;
		if(i == 1) {
			ans = (ans + 1) % mod;
			continue;
		}
		if(i == 2) {
			ans = (ans + 3) % mod;
			continue;
		}
		for(int j = 61; j >= 1; j--) {
			now -= p2[j];
			sum += c[j];
			if(now <= 0) {
				minn = std::min(minn, sum);
				now += p2[j];
				sum -= c[j];
			}
		}
		ans = (ans + minn - i) % mod;
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int p = 1;
	for(int i = 1; i <= 61; i++) {
		p = p * 2ll;
		c[i] = p + i - 1;
		p2[i] = p - 2;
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
