#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n;
std::string s;
void solve() {
	std::cin >> n >> s;
	s = " " + s;
	int maxn = 0, minn = 0;
	for(int i = 1; i <= n; i++) {
		if(i >= 2 && s[i - 1] == '1' && s[i + 1] == '1') s[i] = '1';
		if(s[i] == '1') maxn++; 
	}
	int cnt = 0;
	for(int i = 1; i <= n; i++) {
		if(s[i] == '1') cnt++;
		if(i == n || s[i + 1] == '0') {
			minn += cnt - (cnt - 1) / 2;
			cnt = 0;
		}
	}
	std::cout << minn << ' ' << maxn << '\n';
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
