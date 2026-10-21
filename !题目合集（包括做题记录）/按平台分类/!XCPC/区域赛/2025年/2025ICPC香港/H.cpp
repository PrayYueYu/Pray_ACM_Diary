#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::string s;
void solve() {
	std::cin >> s;
	int n = s.size(), f = false;
	for(int i = 0; i < n - 1; i++) {
		if(s[i] == s[i + 1]) f = true;
	}
	if(f) std::cout << n - 1 << '\n';
	else std::cout << n - 2 << '\n';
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
*/
