#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k;
void solve() {
	std::cin >> n >> k;
	int ans = 0, las;
	for(int i = 1; i <= n; i++) {
		int x;
		std::cin >> x;
		if(x == k) {
			ans++;
			las = x;
			continue;
		}
		if(i != 1) {
			if(las > k && x < k) ans++;
			if(las < k && x > k) ans++;
		}
		las = x;
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
