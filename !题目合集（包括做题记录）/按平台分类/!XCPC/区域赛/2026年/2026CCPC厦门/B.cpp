#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n;
std::string s;
void solve() {
	std::cin >> n >> s;
	int cnt0 = 0, cnt1 = 0;
	for(int i = 0; i < n; i++) {
		if(i == n - 1 || s[i] != s[i + 1]) {
			if(s[i] == 'R') cnt0++;
			else if(s[i] == 'B') cnt1++;
		}
	}
	if(cnt0 > cnt1) {
		std::cout << "Blue\n";
		return;
	}
	std::cout << "Red\n";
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
