#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

void solve() {
	std::string s;
	std::cin >> s;
	int now = -1;
	std::vector<char> ans;
	ans.resize((int)s.size() + 2);
	for(int i = 0; i < s.size(); i++) {
		if(s[i] == '-') {
			if(now == -1) continue;
			now--;
			continue;
		}
		if(now == -1) {
			ans[++now] = s[i];
			continue;
		}
		else if(now == 0) {
			if(ans[now] == s[i]) continue;
			else ans[++now] = s[i];
			continue;
		}
		else if(now >= 1) {
			if(ans[now] == s[i] || ans[now - 1] == s[i]) continue;
			else ans[++now] = s[i];
			continue;
		}
	}
	for(int i = 0; i <= now; i++) std::cout << ans[i];
	if(now == -1) std::cout << '-';
	std::cout << '\n';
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
