#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10, mod = 998244353, INF = 1e18;
int n, las[N], f[N][3];
std::map<int, int> mp;
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		int a;
		std::cin >> a;
		las[i] = mp[a];
		mp[a] = i;
	}
	for(int i = 1; i <= n; i++) {
		f[i][0] = std::max(f[i - 1][0], f[i - 1][1]);
		if(las[i] >= 1) {
			f[i][1] = std::max(f[i][1], f[las[i]][1] + 1);
			f[i][1] = std::max(f[i][1], f[las[i]][0] + 2);
		}
	}
	std::cout << std::max(f[n][0], f[n][1]) << '\n';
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
9
1 2 3 1 3 1 2 3 2
*/
