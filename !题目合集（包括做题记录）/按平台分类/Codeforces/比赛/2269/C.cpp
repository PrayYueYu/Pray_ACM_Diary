#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], k;
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}

void solve() {
	int ans = 0;
	std::cin >> n >> k;
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	for(int i = 1; i <= std::min(k - 1, n - k + 1); i++) {
		ans += std::max(a[i], a[n - i + 1]);
	}
	if(k - 1 <= n - k + 1) {
		for(int i = k; i <= n - k + 1; i++) ans += a[i];
	}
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
*/
