#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], c[N], C;
std::unordered_map<int, int> mp, cnt1, cnt2;
void solve() {
	std::cin >> n >> C;
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	for(int i = 1; i <= n; i++) std::cin >> c[i];
	int ans = 0, sumac = 0;
	for(int i = n; i >= 1; i--) {
		sumac += c[i] * a[i];
		int p = 0, d = a[i] - a[i - 1];
		ans += mp[d];
		if(C + 1 - c[i] == c[i]) {
			p = -sumac;
		}
		else {
			p = -sumac;
			p += 2ll * cnt1[c[i]] + cnt2[c[i]] * c[i];
		}
		mp[p]++;
		cnt1[C + 1 - c[i]] += c[i] * a[i];
		cnt2[C + 1 - c[i]] += a[i];
	}
	std::cout << ans;
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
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
