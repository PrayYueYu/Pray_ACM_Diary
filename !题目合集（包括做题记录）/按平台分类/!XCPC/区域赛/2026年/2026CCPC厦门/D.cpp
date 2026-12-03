#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int p, q, vis[N], visa[N], visb[N], a[N], b[N], to[N], n, ra[N], rb[N], tr[N];
struct S {
	int x, y;
} s[N], t[N];
void init() {
	for(int i = 0; i <= 200000; i++) {
		visa[i] = visb[i] = vis[i] = false;
		to[i] = 0;
	}
	for(int i = 0; i <= n + 1; i++) {
		tr[i] = 0;
		ra[i] = rb[i] = 0;
	}
}
int lowbit(int x) {return x & (-x);}
void add(int x, int y) {
	while(x <= n + 1) {
		tr[x] += y;
		tr[x] %= mod;
		x += lowbit(x);
	}
}
int query(int x) {
	int ans = 0;
	while(x) {
		ans += tr[x];
		ans %= mod;
		x -= lowbit(x);
	}
	return ans;
}
void solve() {
	std::cin >> p >> q;
	std::vector<int> v;
	for(int i = 1; i <= p; i++) {
		std::cin >> s[i].x >> s[i].y;
		v.push_back(s[i].x);
	}
	for(int i = 1; i <= q; i++) {
		std::cin >> t[i].x >> t[i].y;
		v.push_back(t[i].x);
	}
	std::sort(v.begin(), v.end());
	v.erase(std::unique(v.begin(), v.end()), v.end());
	for(int i = 1; i <= p; i++) {
		s[i].x = std::lower_bound(v.begin(), v.end(), s[i].x) - v.begin() + 1;
		vis[s[i].x] = s[i].y;
	}
	int cnt = 0;
	for(int i = q; i >= 1; i--) {
		t[i].x = std::lower_bound(v.begin(), v.end(), t[i].x) - v.begin() + 1;
		if(vis[t[i].x]) {
			if(vis[t[i].x] != t[i].y) {
				visa[t[i].x] = visb[t[i].x] = true;
				cnt++;
			}
			vis[t[i].x] = false;
		}
	}
	int cntx = cnt;
	n = cnt;
	for(int i = p; i >= 1; i--) {
		if(visa[s[i].x]) {
			visa[s[i].x] = false;
			to[s[i].x] = cnt;
			a[cnt] = cnt;
			cnt--;
		}
	}
	for(int i = q; i >= 1; i--) {
		if(visb[t[i].x]) {
			visb[t[i].x] = false;
			b[cntx] = to[t[i].x];
			cntx--;
		}
	}
	for(int i = 1; i <= n; i++) rb[b[i]] = i;
	add(1, 1);
	for(int i = 1; i <= n; i++) add(rb[i] + 1, query(rb[i]));
	std::cout << query(n + 1) << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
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
test:
*/
