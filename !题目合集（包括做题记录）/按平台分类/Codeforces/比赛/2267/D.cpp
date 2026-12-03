#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, a[N], vis[N], f[N][2];
bool check(int x, int y) {
	if(vis[x] != vis[y]) return true;
	return false;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		vis[a[i]] = i % 2;
	}
	f[n][0] = f[n][1] = 1;
	for(int i = n - 1; i >= 1; i--) {
		int t = 0;
		if((n - i + 1) % 2 == 0) t = 0;
		else t = 1;
		int v = check(i, i + 1);
		f[i][0] = (f[i + 1][0] * v) | (f[i + 1][1] * (t ^ v));
		f[i][1] = (f[i + 1][1] * v) | (f[i + 1][0] * (t ^ v));
	}
	std::cout << ((f[1][0] | f[1][1])? "YES": "NO") << '\n';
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
