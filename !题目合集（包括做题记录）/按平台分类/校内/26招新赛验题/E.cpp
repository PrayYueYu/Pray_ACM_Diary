#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, vis[N], to[N];
struct S {
	int r, id;
} a[N], b[N];
bool cmp(S x, S y) {
	return x.r < y.r;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i].r;
		a[i].id = i;
	}
	for(int i = 1; i <= n; i++) {
		std::cin >> b[i].r;
		b[i].id = i;
	}
	std::sort(a + 1, a + n + 1, cmp);
	std::sort(b + 1, b + n + 1, cmp);
	int nowid = 1, ans = 0;
	for(int i = 1; i <= n; i++) {
		while(true) {
			if(nowid == n) break;
			if(a[nowid].r > b[i].r && !vis[a[nowid].id]) break;
			nowid++;
		}
		if(a[nowid].r > b[i].r && !vis[a[nowid].id]) {
			vis[a[nowid].id] = true;
			to[b[i].id] = a[nowid].id;
			ans++;
		}
	}
	std::cout << ans << '\n';
	int u = 1;
	for(int i = 1; i <= n; i++) {
		if(to[i]) {
			std::cout << to[i] << ' ';
			continue;
		}
		while(true) {
			if(!vis[u]) break;
			u++;
		}
		std::cout << u << ' ';
		vis[u] = true;
	}
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
