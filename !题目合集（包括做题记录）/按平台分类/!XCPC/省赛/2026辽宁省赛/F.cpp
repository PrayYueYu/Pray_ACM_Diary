#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, f[N][8];
std::string s;
int D(int x, int y) {
	return std::min(std::abs(x - y), 7 - std::abs(x - y));
}
void solve() {
	std::cin >> s;
	n = s.size();
	s = " " + s;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= 7; j++) f[i][j] = INF;
	}
	int t1 = s[1] - '0';
	int t2 = t1 + 2, t3 = t1 + 4;
	t2 = (t2 - 1) % 7 + 1, t3 = (t3 - 1) % 7 + 1;
	f[1][t1] = f[1][t2] = f[1][t3] = 0;
	for(int i = 2; i <= n; i++) {
		t1 = s[i] - '0';
		t2 = t1 + 2, t3 = t1 + 4;
		t2 = (t2 - 1) % 7 + 1, t3 = (t3 - 1) % 7 + 1;
		for(int j = 1; j <= 7; j++) {
			if(j != t1 && j != t2 && j != t3) continue;
			for(int k = 1; k <= 7; k++) {
				f[i][j] = std::min(f[i][j], D(k, j) + f[i - 1][k]);
			}
		}
	}
	int ans = INF;
	for(int i = 1; i <= 7; i++) ans = std::min(ans, f[n][i]);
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
