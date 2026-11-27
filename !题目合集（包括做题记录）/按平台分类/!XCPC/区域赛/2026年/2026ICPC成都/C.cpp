#include<bits/stdc++.h>
#define int long long
#define ll long long
const int N = 100 + 10, mod = 998244353, INF = 1e18;
int n, m, p[N], v[N], f[N][N];
std::vector<int> g[N][N];
int ksm(int x, int y) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		y >>= 1;
		x = x * x % mod;
	}
	return ans;
}
void solve() {
	std::cin >> n >> m;
	int fx = true;
	for(int i = 1; i <= m; i++) {
		std::cin >> p[i] >> v[i];
		if(v[i] < v[i - 1]) fx = false;
		if(p[i] == 1 && v[i]) fx = false;
	}
	if(!fx) {
		std::cout << 0 << '\n';
		return;
	}
	p[0] = 1, v[0] = 0;
	f[0][0] = 1;
	for(int i = 1; i <= m; i++) {
		for(int j = 0; j <= p[i]; j++) {
			for(int k = std::max(0ll, j - (p[i] - p[i - 1])); k <= std::min(p[i - 1], j); k++) {
				int t3 = v[i] - v[i - 1] - (p[i] - p[i - 1]) * k;
				int t2 = j - k;
				int t1 = p[i] - p[i - 1];
				if(t3 < 0) break;
				if(t3 > t1 * (t1 + 1) / 2) continue;
				f[i][j] = (f[i][j] + f[i - 1][k] * g[t1][t2][t3]) % mod;
			}
		}
	}
	int ans = 0;
	for(int i = 0; i <= n; i++) {
		ans = (ans + f[m][i]) % mod;
	}
	ans = ans * ksm(2, n - p[m]) % mod;
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	for(int i = 0; i <= 100; i++) {
		for(int j = 0; j <= i + 1; j++) {
			g[i][j].resize(i * (i + 1) / 2 + 2);
		}
	}
	g[0][0][0] = 1;
	for(int i = 1; i <= 100; i++) {
		g[i][0][0] = 1;
		for(int j = 0; j <= i; j++) {
			for(int k = 0; k <= i * (i + 1) / 2; k++) {
				if(!j && !k) continue;
				int t1 = 0, t2 = 0;
				if(i - 1 >= j && k <= i * (i - 1) / 2) t1 = g[i - 1][j][k];
				if(k - i >= 0 && j >= 1 && (k - i) <= i * (i - 1) / 2) t2 = g[i - 1][j - 1][k - i];
				g[i][j][k] = (t1 + t2) % mod;
			}
		}
	}
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
		for(int i = 1; i <= m; i++) {
			for(int j = 0; j <= p[i]; j++) f[i][j] = 0;
		}
//		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
