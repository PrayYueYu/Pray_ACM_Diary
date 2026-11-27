#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, A, B, C, minn[510];
int f[510][510], a[N];
void solve() {
	std::cin >> n >> m >> A >> B >> C;
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	int sumA = 0;
	for(int i = 1; i <= m; i++) minn[i] = INF;
	for(int i = 0; i <= m; i++) {
		for(int j = 0; j <= m; j++) {
			f[i][j] = INF;
		}
	}
	f[0][0] = 0;
	for(int i = 1; i <= n; i++) {
		int t1 = (i & 1);
		int t2 = (t1 ^ 1);
		sumA += A;
		minn[a[i]] = INF;
		for(int j = 0; j <= m; j++) {
			if(j == a[i]) continue;
			int tx = f[j][a[i]] + B;
			if(!j) tx = INF;
			f[a[i]][j] = std::min({f[a[i]][j] + std::min(A, B), tx, minn[j] + C});
			f[a[i]][j] -= A;
			minn[a[i]] = std::min(minn[a[i]], f[a[i]][j]);
		}
	} 
	int ans = INF;
	for(int i = 0; i <= m; i++) {
		ans = std::min(ans, minn[i] + sumA);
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
