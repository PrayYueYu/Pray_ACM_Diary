#include<bits/stdc++.h>
#define int long long
const int N = 1e3 + 10, mod = 998244353, INF = 1e18;
int dis[N][N], vis[N][N], n, m, a[N][N];
int xo, yo, xg, yg, xs, ys, xe, ye;
int dx[10] = {0, 1, -1, 0, 0};
int dy[10] = {0, 0, 0, 1, -1};
void init() {
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			vis[i][j] = 0;
			dis[i][j] = INF;
		}
	}
}
int bfs(int x1, int y1, int x2, int y2, int s0, int s1, int e0, int e1) {
	init();
	std::queue<std::pair<int, int>> q;
	q.push({s0, s1});
	vis[s0][s1] = true;
	dis[s0][s1] = 0;
	while(!q.empty()) {
		int x = q.front().first, y = q.front().second;
		q.pop();
		for(int i = 1; i <= 4; i++) {
			int sx = x + dx[i];
			int sy = y + dy[i];
			if(sx < 1 || sy < 1 || sx > n || sy > m) continue;
			if(a[sx][sy] || vis[sx][sy]) continue;
			dis[sx][sy] = dis[x][y] + 1;
			vis[sx][sy] = true;
			q.push({sx, sy});
		}
		if(x == x1 && y == y1 && !vis[x2][y2]) {
			dis[x2][y2] = dis[x][y] + 1;
			vis[x2][y2] = true;
			q.push({x2, y2});
		}
	}
	return dis[e0][e1];
}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= n; i++) {
		std::string s;
		std::cin >> s;
		for(int j = 0; j < m; j++) {
			if(s[j] == '#') a[i][j + 1] = 1;
			else a[i][j + 1] = 0;
			if(s[j] == 'o') xo = i, yo = j + 1;
			if(s[j] == '_') xg = i, yg = j + 1;
			if(s[j] == 'S') xs = i, ys = j + 1;
			if(s[j] == 'E') xe = i, ye = j + 1;
		}
	}
	int ans1 = 1ll + bfs(xs, ys, xo, yo, xo, yo, xg, yg) + bfs(xs, ys, xo, yo, xg, yg, xe, ye);
	int ans2 = bfs(xo, yo, xg, yg, xs, ys, xe, ye);
	int ans3 = INF;
	for(int i = 1; i <= 4; i++) {
		int sx = xg + dx[i];
		int sy = yg + dy[i];
		if(sx < 1 || sy < 1 || sx > n || sy > m) continue;
		if(a[sx][sy]) continue;
		ans3 = std::min(ans3, bfs(sx, sy, xe, ye, xs, ys, xo, yo) + bfs(sx, sy, xe, ye, xo, yo, xg, yg) + 2ll);
	}
	int ans = std::min({ans1, ans2, ans3});
	if(ans >= INF) ans = -1;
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
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
