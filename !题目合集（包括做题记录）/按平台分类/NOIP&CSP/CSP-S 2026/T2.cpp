#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int rb, n, m, d, q, p[N], k[N], f[510][510];
std::vector<std::pair<int, int>> v[N];
void solve() {
	std::cin >> rb >> n >> m >> d >> q;
	for(int i = 1; i <= m; i++) {
		std::cin >> p[i];
	}
	for(int i = 1; i <= n; i++) {
		std::cin >> k[i];
		for(int j = 1; j <= k[i]; j++) {
			int a, t;
			std::cin >> a >> t;
			v[a].push_back({i, t});
		}
	}
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) {
			if(i == j) continue;
			f[i][j] = INF;
		}
	}
	for(int i = 1; i <= m; i++) {
		for(int j = 0; j < v[i].size(); j++) {
			for(int k = j + 1; k < v[i].size(); k++) {
				int x = v[i][j].first, y = v[i][k].first, c = v[i][j].second + v[i][k].second;
				f[x][y] = f[y][x] = std::min(f[x][y], c);
			}
		}
	}
	for(int k = 1; k <= n; k++) {
		for(int i = 1; i <= n; i++) {
			for(int j = i + 1; j <= n; j++) {
				f[i][j] = f[j][i] = std::min(f[i][k] + f[k][j], f[i][j]);
			}
		}
	}
	for(int i = 1; i <= q; i++) {
		int x, y;
		std::cin >> x >> y;
		int ans = p[x] + p[y];
		int minn = INF;
		for(int j = 0; j < v[x].size(); j++) {
			for(int k = 0; k < v[y].size(); k++) {
				int t1 = v[x][j].first, t2 = v[y][k].first;
				minn = std::min(minn, f[t1][t2] + v[x][j].second + v[y][k].second);
			}
		}
		std::cout << ans + minn << '\n'; 
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
