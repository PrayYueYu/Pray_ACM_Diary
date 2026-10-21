#include<bits/stdc++.h>
#define int long long
//#define getchar getchar_unlocked
const int N = 5e5 + 10, mod = 998244353, INF = 1e18;
int n, ne[N], to[N], fi[N], num, cnt[N], d[N], vis[N], clo[N], son[N];
std::queue<int> q[N];
std::vector<int> v[N], havson[N];
std::set<int> s;
void init() {
	for(int i = 0; i <= num + 5; i++) {
		to[i] = ne[i] = 0;
	}
	num = 0;
	s.clear();
	for(int i = 0; i <= n + 2; i++) {
		fi[i] = cnt[i] = 0;
		while(!q[i].empty()) q[i].pop();
		v[i].clear();
		vis[i] = false;
		clo[i] = 0;
		vis[i] = 0;
		havson[i].clear();
		son[i] = 0;
	}
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa) {
	d[u] = d[fa] + 1;
	cnt[d[u]]++;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u);
		son[u] = v;
	}
	if(son[u]) havson[d[u]].push_back(u);
}
void solve() {
	std::cin >> n;
	for(int i = 1; i < n; i++) {
		int u, vx; std::cin >> u >> vx;
		add(u, vx);
		add(vx, u);
	}
	d[0] = 0;
	dfs(1, 0);
	int maxn = -1, maxd = -1;
	for(int i = 1; i <= n; i++) {
		maxn = std::max(maxn, cnt[d[i]]);
		maxd = std::max(maxd, d[i]);
	}
	
	int ans = maxn; 
	for(int i = 1; i <= n; i++) {
		int val = -1;
		if(i == 1) val = 0;
		for(int j = fi[i]; j; j = ne[j]) {
			val++;
		}
		if(val == cnt[d[i] + 1] && val == maxn) {
			ans = maxn + 1;
			break;
		}
	}
	for(int i = 1; i <= maxd; i++) {
		if(havson[i].size() == 1) continue;
		for(int j = 0; j < havson[i].size(); j++) {
			int ne = j + 1;
			if(ne == havson[i].size()) ne = 0;
			clo[havson[i][ne]] = son[havson[i][j]];
			vis[son[havson[i][j]]] = true;
		}
	}
	for(int i = 1; i <= n; i++) {
		if(vis[i]) continue;
		q[d[i]].push(i);
	}
	for(int i = 1; i <= maxd; i++) {
		if(q[i].size()) s.insert(i);
	}
	std::cout << ans << '\n';
	for(int t = 1; t <= ans; t++) {
		std::vector<int> del;
		int now = 0;
		while(true) {
			if(!s.size()) break;
			auto it = s.upper_bound(now);
			if(it == s.end()) break;
			int x = (*it);
			int id = q[x].front();
			q[x].pop();
			if(!q[x].size()) del.push_back(x);
			v[t].push_back(id);
			while(true) {
				if(!clo[id]) break;
				id = clo[id];
				v[t].push_back(id);
			}
			now = d[id];
			if(son[id]) now++;
		}
		for(auto x: del) {
			s.erase(x);
		}
	}
	
	for(int i = 1; i <= ans; i++) {
		std::cout << v[i].size() << ' ';
		for(auto x: v[i]) std::cout << x << ' ';
		std::cout << '\n';
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0); std::cout.tie(0);
	int T; std::cin >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
------------------------------
	Writer: yueyuweihu
	Blog: prayyueyu.github.io
------------------------------
test:
*/
