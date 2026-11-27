#include<bits/stdc++.h>
const int N = 6e5 + 10, mod = 998244353;
int n, a[N], to[N], t[N], q, ans[N];
struct S {
	int l, r, sum, t1, t2;
} tr[N << 2][2][2];
struct ANS {
	int l, r, k, id;
} s[N];
bool cmp(ANS x, ANS y) {return x.k < y.k;}
void pushup(int p) {
	for(int i = 0; i <= 1; i++) {
		for(int j = 0; j <= 1; j++) {
			tr[p][i][j].sum = -1;
			tr[p][i][j].l = tr[p][i][j].r = -1;
			for(int t1 = 0; t1 <= 1; t1++) {
				for(int t2 = 0; t2 <= 1; t2++) {
					if(tr[p * 2][i][t2].r == t1 && tr[p * 2 + 1][t1][j].l == t2) {
						if(tr[p * 2][i][t2].sum >= 0 && tr[p * 2 + 1][t1][j].sum >= 0) {
							tr[p][i][j].l = tr[p * 2][i][t2].l;
							tr[p][i][j].r = tr[p * 2 + 1][t1][j].r;
							tr[p][i][j].t1 = t1;
							tr[p][i][j].t2 = t2;
							tr[p][i][j].sum = tr[p * 2][i][t2].sum + tr[p * 2 + 1][t1][j].sum;
							break;
						}
					}
				}
			}
		}
	}
}
void add(int p, int l, int r, int lx, int rx) {
	if(r < lx || rx < l) return;
	if(l == r) {
		for(int i = 0; i <= 1; i++) {
			for(int j = 0; j <= 1; j++) {
				if(!i && !j) {
					tr[p][i][j].l = tr[p][i][j].r = 1;
					tr[p][i][j].sum = 1;
					continue;
				}
				if((l == 1 && i) || (l == n && j)) {
					tr[p][i][j].sum = -1;
					tr[p][i][j].l = tr[p][i][j].r = -1;
					continue;
				}
				if((i && t[l - 1] < t[l]) || (j && t[l + 1] < t[l])) {
					tr[p][i][j].sum = tr[p][i][j].l = tr[p][i][j].r = 0;
				}
				else {
					tr[p][i][j].sum = -1;
					tr[p][i][j].l = tr[p][i][j].r = -1;
				}
			}
		}
		return;
	}
	int mid = (l + r) >> 1;
	add(p * 2, l, mid, lx, rx);
	add(p * 2 + 1, mid + 1, r, lx, rx);
	pushup(p);
}
int query(int p, int l, int r, int lx, int rx, int t1, int t2) {
	if(lx <= l && r <= rx) return tr[p][t1][t2].sum;
	if(r < lx || rx < l) return 0;
	int mid = (l + r) >> 1;
	int ans = query(p * 2, l, mid, lx, rx, t1, tr[p][t1][t2].t2);
	ans += query(p * 2 + 1, mid + 1, r, lx, rx, tr[p][t1][t2].t1, t2);
	return ans;
}
void solve() {
	std::cin >> n >> q;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		t[i] = a[i];
		to[a[i]] = i;
	}
	for(int i = 1; i <= q; i++) {
		std::cin >> s[i].k >> s[i].l >> s[i].r;
		s[i].id = i;
	}
	std::sort(s + 1, s + q + 1, cmp);
	add(1, 1, n, 1, n);
	int nowk = 1;
	for(int i = 1; i <= q; i++) {
		while(true) {
			if(nowk == s[i].k) break;
			t[to[nowk]] += n;
			int L = std::max(1, to[nowk] - 1), R = std::min(n, to[nowk] + 1);
			add(1, 1, n, L, R);
			nowk++;
		}
		ans[s[i].id] = query(1, 1, n, s[i].l, s[i].r, 0, 0);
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
