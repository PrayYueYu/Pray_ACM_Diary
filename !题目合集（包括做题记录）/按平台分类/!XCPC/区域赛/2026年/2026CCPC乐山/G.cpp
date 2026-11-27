#include<bits/stdc++.h>
#define int long long
const int N = 1e5 + 10, mod = 998244353, INF = 1e18;
int n, a[N], p[N], q;
struct S {
	int a[2][2];
} s[N], tr[N << 2];
void pushup(int p) {
	for(int i = 0; i <= 1; i++) {
		for(int j = 0; j <= 1; j++) {
			tr[p].a[i][j] = 0;
			for(int k = 0; k <= 1; k++) {
				tr[p].a[i][j] += tr[p * 2].a[i][k] * tr[p * 2 + 1].a[k][j];
				tr[p].a[i][j] %= mod;
			}
		}
	}
}
void build(int p, int l, int r) {
	if(l == r) {
		tr[p] = s[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(p * 2, l, mid);
	build(p * 2 + 1, mid + 1, r);
	pushup(p);
}
int query() {
	int ans = (tr[1].a[0][0] + tr[1].a[0][1]) % mod;
	ans = (ans + tr[1].a[1][0]) % mod;
	ans = (ans + tr[1].a[1][1]) % mod;
	return ans;
}
void update(int p, int l, int r, int t) {
	if(r < t || l > t) return;
	if(l == r && l == t) {
		tr[p] = s[l];
		return;
	}
	int mid = (l + r) >> 1;
	update(p * 2, l, mid, t);
	update(p * 2 + 1, mid + 1, r, t);
	pushup(p);
}
void re(int i) {
	if(p[i + 1] - a[i + 1] >= p[i]) s[i].a[0][0] = 1;
	else s[i].a[0][0] = 0;
	s[i].a[0][1] = 1;
	if(p[i + 1] - a[i + 1] >= p[i] + a[i]) s[i].a[1][0] = 1;
	else s[i].a[1][0] = 0;
	if(p[i + 1] >= p[i] + a[i]) s[i].a[1][1] = 1;
	else s[i].a[1][1] = 0;
}
void solve() {
	std::cin >> n >> q;
	for(int i = 1; i <= n; i++) std::cin >> p[i];
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	if(n == 1) {
		std::cout << 2 << '\n';
		for(int i = 1; i <= q; i++) {
			int x, y;
			std::cin >> x >> y;
			std::cout << 2 << '\n';
		}
		return;
	}
	for(int i = 1; i < n; i++) re(i);
	build(1, 1, n - 1);
	std::cout << query() << '\n';
	for(int i = 1; i <= q; i++) {
		int x, y;
		std::cin >> x >> y;
		a[x] = y;
		if(x < n) {
			re(x);
			update(1, 1, n - 1, x);
		}
		if(x > 1) {
			re(x - 1);
			update(1, 1, n - 1, x - 1);
		}
		std::cout << query() << '\n';
	}
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
