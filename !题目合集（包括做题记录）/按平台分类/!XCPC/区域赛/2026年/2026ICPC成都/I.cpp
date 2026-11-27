#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::string sx;
int ne[N], to[N], fi[N], num;
int n, m, vis[N], in[N], out[N], tim, fa[N];
void init() {
	for(int i = 0; i <= num + 2; i++) {
		ne[i] = to[i] = 0;
	} num = 0;
	for(int i = 0; i <= n + 2; i++) {
		fi[i] = vis[i] = in[i] = out[i] = fa[i] = 0;
	} tim = 0;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa) {
	vis[u] = true;
	in[u] = ++tim;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u);
	}
	out[u] = ++tim;
}
struct S {
	int in, id;
} s[N];
bool cmp(S x, S y) {
	return x.in < y.in;
}
void solve() {
	if(sx == "cat") {
		std::cin >> n >> m;
		for(int i = 1; i <= m; i++) {
			int u, v;
			std::cin >> u >> v;
			add(u, v); add(v, u);
		}
//		std::cout << "Y\n";
		for(int i = 1; i <= n; i++) {
			if(!vis[i]) {
				dfs(i, 0);
			}
		}
		for(int i = 1; i <= n; i++) {
			std::cout << in[i] << ' ';
		}
		std::cout << std::endl;
		return;
	}
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> s[i].in;
		s[i].id = i;
	}
	std::sort(s + 1, s + n + 1, cmp);
	std::vector<std::pair<int, int>> ans;
	int las = s[1].id;
	fa[s[1].id] = 0;
	ans.push_back({0, s[1].id});
	for(int i = 2; i <= n; i++) {
		int d = s[i].in - s[i - 1].in - 1;
		int now = s[i - 1].id;
		while(d--) {now = fa[now];}
		ans.push_back({now, s[i].id});
		fa[s[i].id] = now;
	}
	int sz = ans.size();
	for(auto x: ans) {
		if(!x.first || !x.second) sz--;
	}
	std::cout << sz << '\n';
	for(auto x: ans) {
		if(!x.first || !x.second) continue;
		std::cout << x.first << ' ' << x.second << '\n';
	}
	std::cout.flush();
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1;
	std::cin >> sx;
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
