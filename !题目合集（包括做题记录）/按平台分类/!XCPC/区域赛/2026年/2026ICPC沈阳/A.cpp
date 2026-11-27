#include<bits/stdc++.h>
#define int long long
const int N = 20 + 10;
int n = 1, k, a[N], p[N], px[N][100], ans, vis[N];
std::map<int, int> rk;
std::vector<int> v;
void init() {
	rk.clear();
	v.clear();
	ans = 0;
	n = 1;
}
void pre(int t, int now) {
	if(t == k + 1) {
		v.push_back(now);
		return;
	}
	for(int i = 0; i <= a[t]; i++) {
		pre(t + 1, now * px[t][i]);
	}
}
void dfsx(int t, int now) {
	if(t == k + 1) {
		v.push_back(now);
		return;
	}
	for(int i = 0; i <= vis[t]; i++) {
		dfsx(t + 1, now * px[t][i]);
	}
}
bool check(int now, int d) {
	int sum = 1;
	for(int i = 1; i <= k; i++) {
		sum = sum * (vis[i] + 1);
	}
	if(sum <= 2) return true;
	if(rk[now] != 1 + (sum - 1) * d) return false;
	dfsx(1, 1);
	std::sort(v.begin(), v.end());
	int dx = rk[v[1]] - rk[v[0]];
	for(int i = 2; i < v.size(); i++) {
		if(rk[v[i]] - rk[v[i - 1]] != dx) return false;
	}
	return true;
}
void dfs(int t, int now, int minn) {
	if(t == k + 1) {
		v.clear();
		if(now == 1 || check(now, rk[minn] - 1)) {
			int x = n / now, nx = n / now;
			for(int i = 1; i <= k; i++) {
				if(nx % p[i] == 0) {
					x = (x / p[i]) * (p[i] - 1);
				}
			}
			ans += x;
		}
		return;
	}
	for(int i = 0; i <= a[t]; i++) {
		int x = minn;
		if(i) {
			if(x == 1) x = p[t];
			else x = std::min(x, p[t]);
		}
		vis[t] = i;
		dfs(t + 1, now * px[t][i], x);
	}
}
void solve() {
	std::cin >> k;
	for(int i = 1; i <= k; i++) {
		std::cin >> p[i] >> a[i];
		px[i][0] = 1;
		for(int j = 1; j <= a[i]; j++) 
			px[i][j] = px[i][j - 1] * p[i];
		n = n * px[i][a[i]];
	}
	pre(1, 1);
	std::sort(v.begin(), v.end());
	for(int i = 0; i < v.size(); i++) {
		int x = v[i];
		rk[x] = i + 1;
	}
	dfs(1, 1, 1);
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
