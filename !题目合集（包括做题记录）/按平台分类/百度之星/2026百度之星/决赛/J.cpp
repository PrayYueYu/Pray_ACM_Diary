#include<bits/stdc++.h>
#define int long long 
const int N = 2e6 + 10, mod = 998244353;
int n, m, a[N];
int dx[10] = {0, 1, 0, -1, 0};
int dy[10] = {0, 0, 1, 0, -1};
struct S {
	int val, x, y, id;
};
struct cmp {
	bool operator()(const S &x, const S &y) const {
		return x.val > y.val;
	}
};
std::priority_queue<S, std::vector<S>, cmp> q;
void solve() {
	std::cin >> n >> m;
	std::cin >> l >> r >> d >> s >> c;
	int x = 0, y = 0;
	for(int i = 1; i <= n; i++) {
		std::string s;
		std::cin >> s;
		for(int j = 0; j < m; j++) {
			if(s[j] == '.') a[i][j + 1] = 0;
			else if(s[j] == '*') a[i][j + 1] = 1;
			else {
				a[i][j + 1] = 0;
				if(s[j] == 'C') x = i, y = j + 1;
			}
		}
	}
	for(int i = 1; i <= 4; i++) {
		int sx = x + dx[i];
		int sy = y + dy[i];
		if(!a[sx][sy]) id = i;
	}
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= m; j++) {
			for(int k = 1; k <= 4; k++) {
				f[i][j][k] = INF;
			}
		}
	}
	f[x][y][id] = 0;
	q.push_back({0, x, y, id});
	while(!q.empty()) {
		auto now = q.top();
		x = now.x;
		y = now.y;
		id = now.id;
//		if(vis[x][y][id]) continue;
//		vis[x][y][id] = true;
		q.pop();
		for(int i = 1; i <= 3; i++) {
			int neid = (id + i);
			if(neid > 4) neid -= 4;
			if(f[x][y][neid] > f[x][y][id] + i * c) {
				f[x][y][neid] = f[x][y][id] + i * c;
				q.push({x, y, neid});
			}
		}
		for(int i = 1; i <= 4; i++) {
			int sx = x + dx[i];
			int sy = y + dy[i];
			if(sx < 1 || sy < 1 || sx > n || sy > m) continue;
			
		}
	}
}
signed main() {
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*

*/
