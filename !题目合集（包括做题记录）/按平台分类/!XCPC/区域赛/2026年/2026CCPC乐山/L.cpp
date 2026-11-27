#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, f[N][27];
std::string s;
void init() {
	for(int i = 0; i <= n + 2; i++) {
		for(int j = 0; j <= 25; j++) {
			f[i][j] = -INF;
		}
	}
}
void solve() {
	std::cin >> n >> s;
	init();
	s = " " + s;
	f[1][s[1] - 'a'] = 0;
	f[2][s[2] - 'a'] = (s[1] == s[2]);
	f[2][s[1] - 'a'] = (s[1] == s[2]);
	for(int i = 3; i <= n; i++) {
		char c1 = s[i] - 'a', c2 = s[i - 1] - 'a';
		for(int j = 0; j <= 25; j++) {
			f[i][c1] = std::max(f[i][c1], f[i - 1][j] + (j == c1));
			f[i][c2] = std::max(f[i][c2], f[i - 2][j] + (c1 == j) + (c2 == c1));
		}
	}
	int ans = -1;
	for(int i = 0; i <= 25; i++) ans = std::max(ans, f[n][i]);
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
