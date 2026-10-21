#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N];
int calc(int x) {
	if(x + 4 > n) return INF;
	return a[x] + a[x + 2] - a[x + 4];
}
std::map<int, int> mp;
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	int ans = 0;
	mp.clear();
	for(int i = n - 4; i >= 1; i--) {
		if(i + 4 > n) break;
		int now = calc(i);
		ans += mp[now];
		int ne1 = calc(i + 2);
		int ne2 = calc(i + 4);
		if(ne1 == now) ans--;
		if(ne2 == now) ans--;
		mp[now]++;
	}
	std::cout << ans << '\n';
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
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
