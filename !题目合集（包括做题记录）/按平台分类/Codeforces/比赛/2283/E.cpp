#include<bits/stdc++.h>
#define int long long
const int N = 5000 + 10, mod = 998244353, INF = 1e18;
int n, f[4][N], g[N];
bool vis[N];
int fac[N], invfac[N], d[N];
std::string s;
void init() {
	for(int i = 0; i <= n + 1; i++) {
		for(int k = 0; k <= 3; k++) {
			f[k][i] = 0;
		}
		vis[i] = 0;
		g[i] = 0;
	}
}
int ksm(int x, int y) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		y >>= 1;
		x = x * x % mod;
	}
	return ans;
}
int C(int x, int y) {
	int ans = fac[x] * invfac[y] % mod;
	return (ans * invfac[x - y]) % mod;
}
void pre() {
	fac[0] = 1;
	for(int i = 1; i <= 5000; i++) fac[i] = fac[i - 1] * i % mod;
	invfac[5000] = ksm(fac[5000], mod - 2);
	for(int i = 4999; i >= 0; i--) invfac[i] = invfac[i + 1] * (i + 1) % mod;
	d[0] = 1;
	for(int i = 1; i <= 5000; i++) {
		for(int j = 0; j <= i - 1; j++) {
			d[i] = (d[i] + d[j] * C(i - 1, j) % mod) % mod;
		}
	}
}
void solve() {
	std::vector<int> v[5];
	std::cin >> n >> s;
	s = " " + s;
	f[0][0] = 1;
	v[0].push_back(0);
	g[1] = 1;
	int cnt0 = 0, cnt1 = 0;
	for(int i = 1; i <= n; i++) {
		if(s[i] == '0') cnt0++;
		else cnt1++;
	}

	for(int i = 1; i <= n; i++) {
		int t1 = 0, t2 = 0, t3 = 0, t4 = 0;
		t1 = (i - 3) % 4;
		t2 = (i - 2) % 4;
		t3 = (i - 1) % 4;
		t4 = i % 4;
		g[i] = g[i - 1] + 1;
		if(i >= 2 && s[i] != s[i - 1]) {g[i] = std::max(g[i], g[i - 2] + 4);}
		if(i >= 3 && s[i] == s[i - 2] && s[i] != s[i - 1]) {g[i] = std::max(g[i], g[i - 3] + 6);}
		
		if(g[i] == g[i - 1] + 1) {
			for(auto x: v[t3]) {
				f[t4][x] = f[t3][x];
				vis[x] = true;
				v[t4].push_back(x);
			}
		}
		if(i >= 2 && s[i] != s[i - 1] && g[i] == g[i - 2] + 4) {
			int t1x = 1;
			for(auto x: v[t2]) {
				if(!vis[x + t1x]) {
					f[t4][x + t1x] = f[t2][x];
					v[t4].push_back(x + t1x);
					vis[x + t1x] = true;
				}
				else {
					f[t4][x + t1x] = (f[t4][x + t1x] + f[t2][x]) % mod;
				}
			}
		}
		if(i >= 3 && s[i] == s[i - 2] && s[i] != s[i - 1] && g[i] == g[i - 3] + 6) {
			int t1x = 1, t2x = 1;
			if(s[i] == '0') t1x++;
			else t2x++;
			for(auto x: v[t1]) {
				if(!vis[x + t1x]) {
					f[t4][x + t1x] = f[t1][x];
					v[t4].push_back(x + t1x);
					vis[x + t1x] = true;
				}
				else {
					f[t4][x + t1x] = (f[t4][x + t1x] + f[t1][x]) % mod;
				}
			}
		}
		if(i >= 3) v[t1].clear();
		if(i != n) for(auto x: v[t4]) vis[x] = false;
	}
	int tx = g[n] - n;
	std::cout << g[n] << ' ';
	int ans = 0, t4 = n % 4;
	for(auto x: v[t4]) {
		ans = (ans + f[t4][x] * d[cnt0 - x] % mod * d[cnt1 - (tx - x)] % mod) % mod;
	}
	std::cout << ans << '\n';

}
signed main() { 
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	pre();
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
