#include<bits/stdc++.h>
#define int long long
const int N = 1e6 + 10;
int  n, c, vis[N];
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
	int ans = 2ll % mod;
	for(int i = 2; i < n; i++) {
		if(s[i] == '?') continue;
		if(s[i] == '0') ans = ans * (i - 1) % mod;
		else ans = ans * 2ll % mod;
	}
	if(ans % c == 0) return false;
	if(s[2] == '?') vis[2] = true;
	int cnt = 0;
	for(int i = 3; i < n; i++) {
		if(s[i] != '?') continue;
		ans = ans * 2ll % mod;
		if(!ans) break;
		cnt++;
	}
	for(int i = 3; i < n; i++) {
		if(s[i] != '?') continue;
		if(i & 1) {
			if(cnt) cnt--;
			else return false;
		}
	}
	for(int i = n - 1; i > 3; i--) {
		if(s[i] != '?') continue;
		if(!(i & 1)) {
			if(cnt) cnt--;
			else vis[i] = true;
		}
	}
	mod = 1000000007;
	ans = 2 % mod;
	for(int i = 2; i < n; i++) {
		if(s[i] == '?') {
			if(vis[i]) ans = ans * (i - 1) % mod;
			else ans = ans * 2ll % mod;
		}
		else {
			if(s[i] == '0') ans = ans * (i - 1) % mod;
			else ans = ans * 2ll % mod;
		}
	}
	return ans;
}
void solve() {
	std::cin >> n >> c;
	for(int i = 1; i <= n; i++) vis[i] = false;
	std::cin >> s; s = " " + s;
	if(s[1] == '0' || s[n] == '0') {
		std::cout << -1 << '\n';
		return;
	}
	int x = calc(c);
	if(!x) std::cout << "-1\n";
	else std::cout << x << '\n';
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
