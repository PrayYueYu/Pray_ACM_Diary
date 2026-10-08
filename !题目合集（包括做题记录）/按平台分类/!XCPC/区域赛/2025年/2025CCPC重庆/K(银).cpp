#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e6 + 10, mod = 998244353;
int cnt[N], a[N], vis[N], fa[N];
int n, m, F;
std::vector<int> v[N];
void init() {
	for(int i = 1; i <= n; i++) {
		v[i].clear();
		vis[i] = false;
	}
}
int getfa(int x) {
	if(x == fa[x]) return x;
	return fa[x] = getfa(fa[x]);
}
void merge(int x, int y) {
	int fax = getfa(x), fay = getfa(y);
	if(fax == fay) return;
	fa[fax] = fay;
}
void add(int x, int y) {
	if(x == y) {
		F = false;
		return;
	}
	v[x].push_back(y);
}
void dfs(int u) {
	vis[u] = true;
	int res = 0, las = -1;
	for(auto vx: v[u]) {
		if(vx == las) continue;
		las = vx;
		if(vis[vx]) res++;
	}
	las = -1;
	for(auto vx: v[u]) {
		if(vx == las) continue;
		las = vx;
		if(vis[vx]) continue;
		dfs(vx);
	}
	cnt[u] = m - res;
}
void solve() {
	std::cin >> n >> m;
	F = 1;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		fa[i] = i;
		cnt[i] = 0;
	}
	if(a[1]) {
		std::cout << "0\n";
		return;
	} 
	for(int i = 2; i <= n; i++) {
		int j = a[i - 1];
		while(true) {
			if(!j || j + 1 == a[i]) break;
			j = a[j];
		}
		if(j + 1 == a[i]) merge(j + 1, i);
		else if(a[i]) F = false;
	}
	for(int i = 1; i <= n; i++) fa[i] = getfa(i);
	for(int i = 2; i <= n; i++) {
		int j = a[i - 1];
		while(true) {
			if(!j || j + 1 == a[i]) break;
			add(fa[j + 1], fa[i]);
			add(fa[i], fa[j + 1]);
			j = a[j];
		}
		if(!j && j + 1 != a[i]) {
			add(fa[1], fa[i]);
			add(fa[i], fa[1]);
		}
	}
	if(!F) {
		std::cout << "0\n";
		return;
	}
	for(int i = 1; i <= n; i++) {
		if(fa[i] != i) continue;
		std::sort(v[i].begin(), v[i].end());
	}
	for(int i = 1; i <= n; i++) {
		if(!vis[fa[i]]) {
			dfs(fa[i]);
		}
	}
	int ans = 1;
	for(int i = 1; i <= n; i++) {
		if(fa[i] == i) {
			if(cnt[i] <= 0) ans = 0;
			ans = ans * cnt[i] % mod;
		}
	}
	std::cout << ans << '\n';
}
signed main() {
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
*/
