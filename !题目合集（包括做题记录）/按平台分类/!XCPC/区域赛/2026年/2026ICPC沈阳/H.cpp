#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[11][11], t1[100], t2[100];
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::string s;
		std::cin >> s;
		for(int j = 0; j < n; j++) {
			if(s[j] == '.') a[i][j + 1] = 0;
			else {
				a[i][j + 1] = s[j] - '0';
				t1[i] = j + 1;
				t2[j + 1] = i;
			}
		}
	}
	for(int j = 1; j <= n; j++) {
		int p = a[t2[j]][j];
		for(int t = j + 1; t <= n; t++) a[t2[j]][t] = p;
		int maxn = n;
		for(int i = t2[j] - 1; i >= 1; i--) {
			if(a[i][j]) break;
			maxn = std::min(maxn, t1[i] - 1);
			for(int t = j; t <= maxn; t++) a[i][t] = p;
		}
		maxn = n;
		for(int i = t2[j] + 1; i <= n; i++) {
			if(a[i][j]) break;
			maxn = std::min(maxn, t1[i] - 1);
			for(int t = j; t <= maxn; t++) a[i][t] = p;
		}
	}
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) {
			std::cout << a[i][j];
		}
		std::cout << '\n';
	}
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
