#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int fa[N], n, sum[N];
struct S {
	int x, y, id;
} s[N];
bool cmp1(S x, S y) {return x.x < y.x;}
bool cmp2(S x, S y) {return x.y < y.y;}
int getfa(int x) {
	if(x == fa[x]) return x;
	return fa[x] = getfa(fa[x]);
}
void merge(int x, int y) {
	int fax = getfa(x);
	int fay = getfa(y);
	if(fax == fay) return;
	fa[fax] = fay;
	sum[fay] += sum[fax];
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> s[i].x >> s[i].y;
		s[i].id = i;
		fa[i] = i;
		sum[i] = 1;
	}
	s[n + 1].id = 0; fa[0] = 0; sum[0] = 0;
	std::cin >> s[n + 1].x >> s[n + 1].y;
	std::sort(s + 1, s + n + 2, cmp1);
	for(int i = 2; i <= n + 1; i++) {
		if(s[i].x == s[i - 1].x) {
			merge(s[i - 1].id, s[i].id);
		}
	}
	std::sort(s + 1, s + n + 2, cmp2);
	for(int i = 2; i <= n + 1; i++) {
		if(s[i].y == s[i - 1].y) {
			merge(s[i - 1].id, s[i].id);
		}
	}
	
	int ans = 0;
	for(int i = 0; i <= n; i++) {
		int fai = getfa(i);
		if(fai == i) {
			if(i == getfa(0)) {
				ans += sum[i];
			}
			else ans += sum[i] + 1;
		}
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1;
	std::cin >> T;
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
test:
*/
