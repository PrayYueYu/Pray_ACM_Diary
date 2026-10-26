#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10, INF = 1e18;
int  n, c;
std::string s;
int ksm(int x, int y, int mod) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		x = x * x % mod;
		y >>= 1;
	}
	return ans;
}
int calc(int mod) {
	int ans = 1;
	for(int i = 1; i < n; i++) {
		if(s[i] == '0') ans = ans * (i - 1) % mod;
		else ans = ans * 2ll % mod;
	}
	return ans;
}
void solve() {
	std::cin >> n >> c;
	std::cin >> s; s = " " + s;
	if(s[1] == '0' || s[n] == '0') {
		std::cout << -1 << '\n';
		return;
	}
	int las = 0;
	if(!calc(c)) {
		std::cout << -1 << '\n';
		return;
	}
	std::cout << calc(1000000007) << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T; std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
------------------------------
	Writer: yueyuweihu
	Blog: prayyueyu.github.io
------------------------------
test:
*/
