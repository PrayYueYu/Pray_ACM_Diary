#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, id[N];
std::vector<std::vector<int>> a;
//std::set<int> s[N];
void solve() {
	std::cin >> n >> m;
	a.assign(n + 2, std::vector<int>(m + 2));
	int ans = 0;
//	for(int i = 1; i <= n; i++) sum[i] = 0;
	for(int i = 1; i <= n; i++) {
		int maxn = -1;
		for(int j = 1; j <= m; j++) {
			std::cin >> a[i][j];
			id[j] = 1;
			if(j == 1) ans += a[i][j]; 
		}
	}
	for(int j = 2; j <= m; j++) {
		std::vector<int> v;
		v.resize(n + 2);
		for(int i = 1; i <= n; i++) v[i] = a[i][j];
		for(int i = 1; i <= n; i++) {
			while(true) {
				if(id[j] > n) break;
				if(a[i][j - 1] > v[id[j]]) {
					a[i][j - 1] -= v[id[j]];
					id[j]++;
				}
				else {
					v[id[j]] -= a[i][j - 1];
					if(id[j] == i) {
						ans += v[id[j]];
						id[j]++;
					}
					break;
				}
			}
		}
	}

	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
//	std::cin >> T;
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
5 5
12 7 25 4 18
5 20 3 16 9
8 11 6 14 2
3 9 17 5 12
10 4 13 8 7

4 4
1 1 1 0
1 0 2 1
1 2 1 1
0 2 1 1
*/
