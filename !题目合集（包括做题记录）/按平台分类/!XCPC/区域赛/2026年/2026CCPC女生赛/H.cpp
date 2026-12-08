#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, k, a[N][10], b[N][10], c[N][10], minna[N], minnb[N], minnbc[N], s[N], t[N];
void solve() {
	std::cin >> n >> k;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= k; j++) {
			std::cin >> a[i][j];
		}
	}
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= k; j++) {
			std::cin >> b[i][j];
		}
	}
	for(int i = 1; i < n; i++) {
		for(int j = 1; j <= k; j++) {
			std::cin >> c[i][j];
		}
	}
	for(int i = 1; i <= k; i++) c[n][i] = 0;
	for(int i = 1; i <= n; i++) {
		minna[i] = minnb[i] = minnbc[i] = INF;
		for(int j = 1; j <= k; j++) {
			minna[i] = std::min(minna[i], a[i][j]);
			minnb[i] = std::min(minnb[i], b[i][j]);
			minnbc[i] = std::min(minnbc[i], b[i][j] + c[i][j]);
		}
	}
	for(int i = 1; i <= n; i++) {
		s[i] = std::min(s[i - 1] + minnb[i], t[i - 1] + minna[i]);
		t[i] = std::min(s[i - 1] + minnbc[i], t[i - 1] + minna[i]);
	}
	std::cout << std::min(s[n], t[n]) << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
