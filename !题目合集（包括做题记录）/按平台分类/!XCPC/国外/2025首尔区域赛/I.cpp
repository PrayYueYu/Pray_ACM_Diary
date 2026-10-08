#include<bits/stdc++.h>
#define int long long
const int N = 2e2 + 10, mod = 998244353, INF = 1e18;
int n, m, a[N][N], r[N][N], vis[N][N], ans;
int dx[10] = {0, 1, -1, 0, 0};
int dy[10] = {0, 0, 0, 1, -1};
void rec() {
	for(int j = 1; j <= m; j++) {
		for(int i = n; i >= 1; i--) {
			if(a[i][j] == -2) {
				for(int k = i - 1; k >= 1; k--) {
					if(a[k][j] >= -1) {
						std::swap(a[i][j], a[k][j]);
						r[k][j] = false;
						if(a[i][j] == 0) {
							r[i][j] = true;
						}
						break;
					}
				}
			}
		}
	}
}
bool solve1() {
	bool f = false;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			for(int k = 1; k <= 4; k++) {
				int sx1 = i + dx[k];
				int sy1 = j + dy[k];
				int sx2 = i + dx[k] * 2;
				int sy2 = j + dy[k] * 2;
				if(sx2 > n || sy2 > m || sx2 < 1 || sy2 < 1) continue;
				if(a[i][j] == a[sx1][sy1] && a[i][j] == a[sx2][sy2] && a[i][j] >= 1) {
					vis[i][j] = vis[sx1][sy1] = vis[sx2][sy2] = true;
					f = true;
				}
			}
		}
	}
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			if(vis[i][j]) {
				a[i][j] = -2;
				ans++;
			}
			vis[i][j] = false;
		}
	}
	return f;
}
bool solve2() {
	bool f = false;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			if(r[i][j] && !a[i][j]) {
				f = true;
				vis[i][j] = true;
				for(int k = i + 1; k <= n; k++) {
					if(a[k][j] == -1) break;
					if(a[k][j] == -2) continue;
					vis[k][j] = true;
				}
				for(int k = i - 1; k >= 1; k--) {
					if(a[k][j] == -1) break;
					if(a[k][j] == -2) continue;
					vis[k][j] = true;
				}
				for(int k = j + 1; k <= m; k++) {
					if(a[i][k] == -1) break;
					if(a[i][k] == -2) continue;
					vis[i][k] = true;
				}
				for(int k = j - 1; k >= 1; k--) {
					if(a[i][k] == -1) break;
					if(a[i][k] == -2) continue;
					vis[i][k] = true;
				}
			}
		}
	}
	
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			if(vis[i][j]) {
				ans++;
				a[i][j] = -2;
			}
			vis[i][j] = false;
			r[i][j] = false;
		}
	}
	
	return f;
}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			std::cin >> a[i][j];
		}
	}
	int l1, l2, r1, r2;
	std::cin >> l1 >> r1 >> l2 >> r2;
	std::swap(a[l1][r1], a[l2][r2]);
	while(true) {
		rec();
		bool f = false;
		if(solve1()) {
			f = true;
			continue;
		}
		if(solve2()) f = true;
		if(!f) break;
	}
	std::cout << ans << '\n';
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
*/
