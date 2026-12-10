#include<bits/stdc++.h>
#define int __int128
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, m, a[N], b[N], p2[200];
std::string s;
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
struct S {
	int sum, tag;
	char a;
} tr[N * 4];
void pushup(int p) {tr[p].sum = tr[p * 2].sum + tr[p * 2 + 1].sum;}
void build(int p, int l, int r) {
	if(l == r) {
		tr[p].sum = b[l];
		tr[p].a = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(p * 2, l, mid);
	build(p * 2 + 1, mid + 1, r);
	pushup(p);
}
void Lazy(int p, int c) {
	tr[p].sum *= p2[c];
	tr[p].tag += c;
}
void pushdown(int p) {
	if(!tr[p].tag) return;
	Lazy(p * 2, tr[p].tag);
	Lazy(p * 2 + 1, tr[p].tag);
	tr[p].tag = 0;
}
void update(int p, int l, int r, int lx, int rx, int sum) {//Çø¼ä sum + 1 ~ sum + tr[p].sum 
	if(sum + 1 > rx || sum + tr[p].sum < lx) return;
	if(lx <= sum + 1 && sum + tr[p].sum <= rx) {
		Lazy(p, 1);
		return;
	}
	if(l == r) {
		int len = std::min(tr[p].sum + sum, rx) - std::max(sum + 1, lx) + 1;
		tr[p].sum += len;
		return;
	}
	
	pushdown(p);
	int mid = (l + r) >> 1;
	update(p * 2 + 1, mid + 1, r, lx, rx, sum + tr[p * 2].sum);
	update(p * 2, l, mid, lx, rx, sum);
	pushup(p);
}
char query(int p, int l, int r, int t, int sum) {
	if(sum + 1 > t || sum + tr[p].sum < t) return 'A';
	if(l == r) return tr[p].a;
	pushdown(p);
	int mid = (l + r) >> 1;
	char a1 = query(p * 2, l, mid, t, sum);
	char a2 = query(p * 2 + 1, mid + 1, r, t, sum + tr[p * 2].sum);
	pushup(p);
	if(a1 != 'A') return a1;
	if(a2 != 'A') return a2;
	return 'A';
}

void solve() {
	p2[0] = 1;
	for(int i = 1; i <= 110; i++) p2[i] = p2[i - 1] * 2;
	n = read(), m = read();
	std::cin >> s;
	s = " " + s;
	int now = 0, cnt = 0;
	for(int i = 1; i <= n; i++) {
		cnt++;
		if(i == n || s[i] != s[i + 1]) {
			b[++now] = cnt;
			a[now] = s[i];
			cnt = 0;
		}
	}
	n = now;
	build(1, 1, n);
	for(int i = 1; i <= m; i++) {
		int op, l, r;
		op = read();
		if(op == 1) {
			l = read(), r = read();
			update(1, 1, n, l, r, 0);
		}
		else {
			l = read();
			std::cout << query(1, 1, n, l, 0) << '\n';
		}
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
 -------------------
| Writer: ÔÂö§Ş±‹¬ | 
-------------------
test:
*/
