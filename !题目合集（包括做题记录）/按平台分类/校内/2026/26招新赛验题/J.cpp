#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
char a[200][200];
int di[10] = {0, -1, -1, -1, 0, 0, 1, 1, 1};
int dj[10] = {0, -1, 0, 1, -1, 1, -1, 0, 1};
int n;
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) {
			std::cin >> a[i][j];
		}
	}
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) {
			if(a[i][j] == '*') continue;
			int cnt = 0;
			for(int k = 1; k <= 8; k++) {
				int si = i + di[k];
				int sj = j + dj[k];
				if(si < 1 || si > n || sj < 1 || sj > n) {
					cnt++;
					continue;
				}
				if(a[si][sj] == '*') cnt++;
			}
			int t = a[i][j] - '0';
			if(std::abs(cnt - t) != 1) ans++;
		}
	}
	std::cout << ans;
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
*/
