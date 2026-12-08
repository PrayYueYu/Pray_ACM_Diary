#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, x[3][10], y[3][10], to[3][10];
int check(int xx, int yy) {
	if(!xx && yy < n) return 1;
	if(yy == n && xx < n) return 2;
	if(xx == n && yy) return 3;
	if(!yy && xx) return 4;
	return 0;
}
void calc(int t, int i) {
	int p = check(x[t][i], y[t][i]);
	if(!p) return;
	if(p == 1) to[t][i] = y[t][i];
	if(p == 2) to[t][i] = n + x[t][i];
	if(p == 3) to[t][i] = 2 * n + (n - y[t][i]);
	if(p == 4) to[t][i] = 3 * n + (n - x[t][i]);
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> x[1][i] >> y[1][i] >> x[2][i] >> y[2][i];
		calc(1, i);
		calc(2, i);
		if(to[1][i] > to[2][i]) std::swap(to[1][i], to[2][i]);
	}
	for(int i = 1; i <= n; i++) {
		if(!check(x[1][i], y[1][i]) || !check(x[2][i], y[2][i])) continue;
		for(int j = 1; j <= n; j++) {
			if(i == j) continue;
			if(!check(x[1][j], y[1][j]) || !check(x[2][j], y[2][j])) continue;
			if(to[1][i] < to[1][j] && to[2][i] > to[1][j] && to[2][i] < to[2][j]) {
				std::cout << "NO\n";
				return;
			}
			if(to[1][j] < to[1][i] && to[1][i] < to[2][j] && to[2][j] < to[2][i]) {
				std::cout << "NO\n";
				return;
			}
		}
	}
	std::cout << "YES\n";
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
