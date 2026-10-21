#include<bits/stdc++.h>
#define int long long
const int N = 3e3 + 10, mod = 998244353, INF = 1e18;
int n, f[N][N], a[N], m;
std::vector<int> v[N];
void init() {
	for(int i = 1; i <= n; i++) {
		for(int j = i; j <= m; j++) {
			f[i][j] = 0;
		}
	}
}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	if(!a[1]) a[1] = 1;
	else if(a[1] != 1) {
		std::cout << 0 << '\n';
		return;
	}
	f[1][1] = 1;
	int ans = 0;
	for(int i = 2; i <= n; i++) {
		if(a[i]) {
			for(auto x: v[a[i]]) {
				f[i][a[i]] += f[i - 1][x];
				f[i][a[i]] %= mod;
			}
			continue;
		}
		for(int j = i; j <= m; j++) {
			for(auto x: v[j]) {
				f[i][j] += f[i - 1][x];
				f[i][j] %= mod;
			}
		}
	}
	for(int i = n; i <= m; i++) ans = (ans + f[n][i]) % mod;
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	for(int i = 1; i <= 3000; i++) {
		for(int j = i + 1; j <= 3000; j++) {
			if(std::__gcd(i, j) == j - i) v[j].push_back(i);
		}
	}
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
