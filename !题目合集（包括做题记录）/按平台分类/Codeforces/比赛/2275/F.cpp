#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10, mod = 998244353, INF = 1e18;
int vis[N], p[N], cnt;
int f[N], a[N], n, val[N];
std::vector<std::pair<int, int>> v[N];
std::set<int> s;
void initdfs(int t, int x, int now) {
	if(t == v[x].size()) {
		f[now] = 0;
		return;
	}
	initdfs(t + 1, x, now);
	initdfs(t + 1, x, now * v[x][t].first);
}
void init() {
	s.clear();
	for(int i = 1; i <= n; i++) {
		initdfs(0, i, 1);
		for(auto x: v[i]) val[x.first] = 0;
		v[i].clear();
	}

}
void pre() {
	vis[1] = 1;
	for(int i = 2; i <= N - 10; i++) {
		if(!vis[i]) {
			vis[i] = i;
			p[++cnt] = i;
		}
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] > N - 10) break;
			vis[i * p[j]] = p[j];
			if(i % p[j] == 0) break;
		}
	}
}
void dfs(int t, int x, int now) {
	if(t == v[x].size()) {
		int r = a[x] / now;
		int sr = std::sqrt(r);
		if(sr * sr == r) f[now]++;
		return;
	}
	dfs(t + 1, x, now);
	dfs(t + 1, x, now * v[x][t].first);
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		int now = a[i];
		while(true) {
			if(now == 1) break;
			int nowp = vis[now], num = 0;
			while(true) {
				if(now % nowp != 0) break;
				now /= nowp;
				num++;
			}
			v[i].push_back({nowp, (num & 1)});
		}
		dfs(0, i, 1);
	}
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		for(auto x: v[i]) {
			if(val[x.first]) s.erase(x.first);
			val[x.first] ^= x.second;
			if(val[x.first]) s.insert(x.first);
		}
		if(s.size() > 9) continue;
		int ned = 1, flag = true;
		for(auto x: s) {
			ned *= x;
			if(ned > 1000000) {
				flag = false;
				break;
			}
		}
		if(!flag) continue;
		ans += f[ned];
	}
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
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
*/
