#include<bits/stdc++.h>
#define int long long
const int N = 3e5 + 10, mod = 998244353, INF = 1e18;
int a[N], n, p[N], vis[N], cnt, p2[N], g[N];
int num, b[100];
std::vector<int> v[N], r[N], f[N];
void init() {
	vis[1] = 1;
	for(int i = 2; i <= 300000; i++) {
		if(!vis[i]) {
			vis[i] = i;
			p[++cnt] = i;
		}
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] > 300000) break;
			vis[i * p[j]] = p[j];
			if(i % p[j] == 0) break;
		}
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	std::sort(a + 1, a + n + 1);
	int ans = 0, l = 1;
	a[n + 1] = -1;
	for(int i = 1; i <= n; i++) {
		if(a[i] != a[i + 1]) {
			int now = i + 1;
			if(!r[a[i]].size()) {
//				std::cout << "Y\n";
				ans = (ans + (p2[i - l + 1] - 1) * p2[n - i] % mod * a[i] % mod) % mod;
				l = i + 1;
				continue;
			}
//			std::cout << ans << '\n';
			ans = (ans + (p2[i - l + 1] - 1) * a[i] % mod) % mod;
//			std::cout << ans << '\n';
//			std::cout << "|\n";
			while(true) {
				if(now > n) break;
				auto it = std::upper_bound(r[a[i]].begin(), r[a[i]].end(), a[now]);
				
				if(it == r[a[i]].begin()) {
					int tx = std::lower_bound(a + 1, a + n + 1, (*it)) - a - 1;
					ans = (ans + a[i] * (p2[tx - now + 1] - 1) % mod * (p2[i - l + 1] - 1) % mod * p2[now - i - 1] % mod) % mod;
					now = tx + 1;
				}
				else {
					int t = it - r[a[i]].begin() - 1;
					if(it == r[a[i]].end()) {
						ans = (ans + f[a[i]][t] * (p2[n - now + 1] - 1) % mod * (p2[i - l + 1] - 1) % mod * p2[now - i - 1] % mod) % mod;
						break;
					}
					int tx = std::lower_bound(a + 1, a + n + 1, (*it))- a - 1;
					ans = (ans + f[a[i]][t] * (p2[tx - now + 1] - 1) % mod * (p2[i - l + 1] - 1) % mod * p2[now - i - 1] % mod) % mod;
					now = tx + 1;
				}
//				std::cout << "|" << now << ' ' << (*it) << ' ' << ans << "|\n";
				
			}
//			std::cout << ans << " |\n";
			l = i + 1;
		}
	}
	std::cout << ans << '\n';
}
void insert(int t, int x) {
	auto it = std::upper_bound(v[x].begin(), v[x].end(), t);
	while(it != v[x].end()) {
		r[t].push_back((*it));
		it++;
	}
}
void dfs(int t, int x, int gn) {
	if(t == num + 1) {
		if(gn == 1) return;
		insert(x, gn);
		return;
	}
	dfs(t + 1, x, gn * b[t]);
	dfs(t + 1, x, gn);
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	init();
	p2[0] = 1; g[1] = 1;
	for(int i = 1; i <= 300000; i++) {
		if((i / vis[i]) % vis[i] == 0) {
			g[i] = g[i / vis[i]];
		}
		else g[i] = g[i / vis[i]] * vis[i];
		v[g[i]].push_back(i);
		p2[i] = p2[i - 1] * 2ll % mod;
	}
	for(int i = 2; i <= 300000; i++) {
		int now = g[i];
		num = 0;
		while(true) {
			if(now == 1) break;
			b[++num] = vis[now];
			now /= vis[now];
		}
		dfs(1, i, 1);
		std::sort(r[i].begin(), r[i].end());
		for(int j = 0; j < r[i].size(); j++) {
			int x = r[i][j];
			if(i == 2) {
				f[i].push_back(1);
				continue;
			}
			auto it = std::upper_bound(r[i - 1].begin(), r[i - 1].end(), x - 1);
			if(it == r[i - 1].begin()) {
				f[i].push_back(i - 1);
			}
			else {
				int t = it - r[i - 1].begin() - 1;
				f[i].push_back(f[i - 1][t]);
			}
		}
	}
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
