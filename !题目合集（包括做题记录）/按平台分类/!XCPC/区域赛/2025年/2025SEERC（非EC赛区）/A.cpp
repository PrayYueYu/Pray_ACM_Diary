#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m;
void solve() {
	std::cin >> n >> m;
	int t = std::log2(m);
	if(n > t) std::cout << "Ana\n";
	else std::cout << "Bob\n";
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
 -------------------
| Writer: ÔÂö§Ş±‹¬ | 
-------------------
test:
*/
