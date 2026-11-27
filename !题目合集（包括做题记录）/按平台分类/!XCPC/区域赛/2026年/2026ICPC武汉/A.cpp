#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n;
void solve() {
	std::cin >> n;
	int f = 0, ans = 1;
	for(int i = 1; i <= n; i++) {
		std::string s;
		std::cin >> s;
		if(s == "yeshenle") {
			if(f == 2) ans++;
			f = 1;
		}
		if(s == "zaoshanghao") f = 2;
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
