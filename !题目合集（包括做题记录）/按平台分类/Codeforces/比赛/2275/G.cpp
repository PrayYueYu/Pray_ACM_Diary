#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 3e18;
int fa[N], n, m, q, f[N];
std::vector<int> v;
void init() {
	v.clear();
	for(int i = 0; i <= n; i++) f[i] = 0;
}
struct S {
	int u, v, w;
} s[N];
bool cmp(S x, S y) {
	return x.w < y.w;
}
int getfa(int x) {
	if(x == fa[x]) return fa[x];
	return fa[x] = getfa(fa[x]);
}
int calc(int t, int x) {
	if(t >= n) return -INF;
	return f[t] - t * (t + 1) / 2 * x;
}
void solve() {
	std::cin >> n >> m >> q;
	for(int i = 1; i <= n; i++) fa[i] = i;
	int sum = 0, st = 0;
	for(int i = 1; i <= m; i++) {
		std::cin >> s[i].u >> s[i].v >> s[i].w;
		sum += s[i].w;
	}
	std::sort(s + 1, s + m + 1, cmp);
	for(int i = 1; i <= m; i++) {
		int fau = getfa(s[i].u);
		int fav = getfa(s[i].v);
		if(fau == fav) continue;
		fa[fau] = fav;
		sum -= s[i].w;
		v.push_back(s[i].w);
	}
	int cnt = 0;
	for(int i = 1; i <= n; i++) {
		int fai = getfa(i);
		if(fai == i) cnt++;
	}
	st = cnt - 1;
	std::sort(v.begin(), v.end(), std::greater<int>());
	for(int i = 0; i < st; i++) f[i] = -INF;
	int pre = 0;
	for(int i = st; i <= n - 1; i++) {
		f[i] = sum + pre;
		if(i - st < v.size()) pre += v[i - st];
	}
	
	for(int i = 1; i <= q; i++) {
		int x; std::cin >> x;
		int l = st, r = n - 1;
	    while(r - l > 2) {
	        int lmid = l + (r - l) / 3;
	        int rmid = r - (r - l) / 3;
	        if(calc(lmid, x) > calc(rmid, x)) r = rmid;
	        else l = lmid;
	    }
	    int ans = std::max({calc(st, x), calc(st + 1, x)});
	    for(int i = l; i <= std::min(n - 1, r); i++) ans = std::max(ans, calc(i, x));
	    std::cout << ans << ' ';
	}
	std::cout << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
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
