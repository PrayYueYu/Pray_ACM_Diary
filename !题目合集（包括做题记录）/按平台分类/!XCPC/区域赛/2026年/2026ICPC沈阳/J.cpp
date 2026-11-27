#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, m, q, a[N], tr[62][3][N], ans[N], trx[N], rank1[N], rank2[N];
struct S {
	int a, id;
} s[N];
struct LR {
	int l, r, id;
} as[N], t[N], tp[N];
bool cmp(S x, S y) {return x.a < y.a;}
bool cmp2(LR x, LR y) {return x.r > y.r;}
bool cmp3(LR x, LR y) {return x.id > y.id;}
int lowbit(int x) {return x & (-x);}
void init() {
	for(int i = 0; i <= 2; i++) {
		for(int j = 0; j <= 61; j++) {
			for(int k = 1; k <= n; k++) {
				tr[j][i][k] = INF;
			}
		}
	}
}
void add(int r, int t, int x, int y, int f) {
	if(!f) {
		while(x <= n) {
			tr[r][t][x] = std::max(tr[r][t][x], y);
			x += lowbit(x);
		}
	}
	else {
		while(x <= n) {
			tr[r][t][x] = std::min(tr[r][t][x], y);
			x += lowbit(x);
		}
	}
}
int query(int r, int t, int x, int f) {
	int ansx = 0;
	if(!f) {
		ansx = 0;
		while(x) {
			ansx = std::max(ansx, tr[r][t][x]);
			x -= lowbit(x);
		}
	}
	else {
		ansx = INF;
		while(x) {
			ansx = std::min(ansx, tr[r][t][x]);
			x -= lowbit(x);
		}
	}
	return ansx;
}
void addx(int x, int y) {
	while(x <= n) {
		trx[x] += y;
		x += lowbit(x);
	}
}
int queryx(int x) {
	int ansx = 0;
	while(x) {
		ansx += trx[x];
		x -= lowbit(x);
	}
	return ansx;
}
void solve() {
	std::cin >> n >> m >> q;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		s[i].a = a[i];
		s[i].id = i;
	}
	for(int i = 1; i <= q; i++) {
		std::cin >> as[i].l >> as[i].r;
		as[i].id = i;
	}
	std::sort(as + 1, as + q + 1, cmp2);
	std::sort(s + 1, s + n + 1, cmp);
	for(int i = 1; i <= n; i++) {
		rank1[s[i].id] = i;
		rank2[s[i].id] = n - i + 1;
	}
	for(int i = 1; i <= n; i++) {
		t[i].l = 1;
		t[i].r = n;
		t[i].id = i;
		for(int j = 0; j < m; j++) {
			if((a[i] >> j & 1)) {
				t[i].l = std::max(t[i].l, query(j, 2, rank2[i] - 1, 0) + 1);
				add(j, 1, rank1[i], i, 0);
			}
			else {
				t[i].l = std::max(t[i].l, query(j, 1, rank1[i] - 1, 0) + 1);
				add(j, 2, rank2[i], i, 0);
			}
		}
	}
	init();
	for(int i = n; i >= 1; i--) {
		for(int j = 0; j < m; j++) {
			if((a[i] >> j & 1)) {
				t[i].r = std::min(t[i].r, query(j, 2, rank2[i] - 1, 1) - 1);
				add(j, 1, rank1[i], i, 1);
			}
			else {
				t[i].r = std::min(t[i].r, query(j, 1, rank1[i] - 1, 1) - 1);
				add(j, 2, rank2[i], i, 1);
			}
		}
		tp[i].l = t[i].l;
		tp[i].r = t[i].r;
		tp[i].id = t[i].id;
	}
	std::sort(t + 1, t + n + 1, cmp2);
	std::sort(tp + 1, tp + n + 1, cmp3);
	int nowid = 1, nowid2 = 1;
	for(int i = 1; i <= q; i++) {
		while(true) {
			if(nowid2 > n) break;
			if(tp[nowid2].id > as[i].r) {
				addx(tp[nowid2].l, -1);
				addx(tp[nowid2].id + 1, 1);
				nowid2++;
			}
			else break;
		}
		while(true) {
			if(nowid > n) break;
			if(t[nowid].r >= as[i].r) {
				addx(t[nowid].l, 1);
				addx(t[nowid].id + 1, -1);
				nowid++;
			}
			else break;
		}
		ans[as[i].id] += queryx(as[i].l);
	}
	for(int i = 1; i <= q; i++) {
		std::cout << ans[i] << '\n';
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
