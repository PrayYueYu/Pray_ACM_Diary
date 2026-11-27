#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, sum[4][10];
std::string s1, s2, s3;
void solve() {
	std::cin >> n >> s1 >> s2 >> s3;
	for(int i = 0; i < n; i++) {
		sum[1][s1[i] - '0']++;
		sum[2][s2[i] - '0']++;
		sum[3][s3[i] - '0']++;
	}
	int minn1 = std::min({sum[1][0], sum[2][0], sum[3][0]});
	int minn2 = std::min({sum[1][1], sum[2][1], sum[3][1]});
	std::cout << std::max(minn1, minn2) << '\n';
	for(int i = 1; i <= 3; i++) {
		for(int j = 0; j <= 1; j++) {
			sum[i][j] = 0;
		}
	}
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
