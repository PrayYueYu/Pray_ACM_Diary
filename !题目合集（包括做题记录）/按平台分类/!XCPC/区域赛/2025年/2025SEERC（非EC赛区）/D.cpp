#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 1e9 + 7, INF = 1e18;
std::pair<int, int> vx[N];
int n, fac[N], vis[N], m;
int fa[N], sum[N], son[N], lp[N];
int getfa(int x) {
	if(x == fa[x]) return x;
	return fa[x] = getfa(fa[x]);
}
void merge(int u, int v, int r) {
	int fau = getfa(u);
	int fav = getfa(v);
	if(u == v) lp[fau] = true;
	if(fau == fav) {
		sum[fau] += r;
		return;
	}
	fa[fau] = fav;
	sum[fav] += sum[fau] + r;
	son[fav] += son[fau];
	if(lp[fau]) lp[fav] = true;
}
void solve() {
	std::cin >> n >> m;
	fac[0] = 1;
	for(int i = 1; i <= n; i++) {
		fac[i] = fac[i - 1] * i % mod;
		fa[i] = i;
		son[i] = 1;
	}
	for(int i = 1; i <= m; i++) {
		int a, b, x;
		std::cin >> a >> b >> x;
		int aa = vx[x].first, bb = vx[x].second;
		if(aa || bb) {
			if(aa != a && aa != b) aa = -1;
			if(bb != a && bb != b) bb = -1;
			vx[x] = {aa, bb};
		}
		else vx[x] = {a, b};
	}
	for(int i = 1; i <= n; i++) {
		int u = vx[i].first, v = vx[i].second;
		if(!u && !v) continue;
		if(u == -1 && v == -1) {
			std::cout << 0 << '\n';
			return;
		}
		if(u != -1 && v != -1) {
			merge(u, v, 1);
			continue;
		}
		if(u != -1) merge(u, u, 1);
		if(v != -1) merge(v, v, 1);
	}
	int tr = 0, ans = 1;
	for(int i = 1; i <= n; i++) {
		int fai = getfa(i);
		if(fai == i) {
			if(sum[i] > son[i]) {
				std::cout << 0 << '\n';
				return;
			}
			if(sum[i] == son[i]) {
				if(!lp[i]) ans *= 2;
				ans %= mod;
			}
			else {
				tr++;
				ans *= son[i];
				ans %= mod;
			}
		}
	}
	ans *= fac[tr]; ans %= mod;
	std::cout << ans;
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
