#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[200];
void solve() {
	std::cin >> n;
	std::vector<int> v;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		if(i != a[i]) v.push_back(i);
	} 
	if(!v.size()) {
		std::cout << "YES\n";
		return;
	} 
	int m = v.size() - 1;
	for(int i = 0; i <= m; i++) {
		if(i > m / 2) break;
		std::swap(a[v[i]], a[v[m - i]]);
	}
	int f = true;
	for(int i = 1; i <= n; i++) {
		if(i != a[i]) f = false;
	}
	std::cout << (f? "YES\n": "NO\n");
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
*/
