#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int n, h, a[N], f[N][N], sum[N][N];
void solve() {
	std::cin >> n >> h;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	for(int i = 1; i <= n; i++) {
		int maxn = a[i];
		f[i][i] = maxn;
		for(int j = i - 1; j >= 1; j--) {
			maxn = std::max(maxn, a[j]);
			f[i][j] = maxn;
		}
		maxn = a[i];
		for(int j = i + 1; j <= n; j++) {
			maxn = std::max(maxn, a[j]);
			f[i][j] = maxn;
		}
		for(int j = 1; j <= n; j++) {
			sum[i][j] = sum[i][j - 1] + h - f[i][j];
		}
	}
	int ans = -1;
	for(int i = 1; i <= n; i++) {
		ans = std::max(ans, sum[i][n]);
		int maxn = a[i], id = i;
		for(int j = i + 1; j <= n; j++) {
			if(maxn < a[j]) {
				maxn = a[j];
				id = j;
			}
			int now = sum[i][id - 1] + sum[j][n] - sum[j][id] + h - a[id];
			ans = std::max(ans, now);
		}
		maxn = a[i], id = i;
		for(int j = i - 1; j >= 1; j--) {
			if(maxn < a[j]) {
				maxn = a[j];
				id = j;
			}
			int now = sum[i][id - 1] + sum[j][n] - sum[j][id] + h - a[id];
			ans = std::max(ans, now); 
		}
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
test:
*/
