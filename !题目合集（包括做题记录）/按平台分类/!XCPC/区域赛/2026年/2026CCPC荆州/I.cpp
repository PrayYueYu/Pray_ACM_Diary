#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k;
std::string s;
void solve() {
	std::cin >> n >> k >> s;
	std::set<int> sx;
	for(int i = 0; i < n; i++) {
		if(s[i] == '0') sx.insert(i);
	}
	for(int i = 0; i < n; i++) {
		if(!sx.size() || k <= 1) break;
		if(s[i] == '0') continue;
		auto it = sx.end(); it--;
		int t = (*it);
		if(t > i) {
			std::swap(s[i], s[t]);
			k -= 2;
			sx.erase(it);
		}
		else break;
	}
	std::cout << s << '\n';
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
test:
*/
