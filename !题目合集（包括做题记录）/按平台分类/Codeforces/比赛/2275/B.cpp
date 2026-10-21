#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::string s;
int n, st[N], vis[N];
void solve() {
	std::cin >> n;
	std::cin >> s;
	s = " " + s; 
	int cnt = 0;
	for(int i = 1; i <= n; i++) {
		if(s[i] == '1') {
			st[++cnt] = i;
		}
		else if(s[i] == '2') {
			if(!cnt) {
				vis[i] = true;
				continue;
			}
			vis[st[cnt]] = true;
			cnt--;
		}
		else {
			vis[i] = true;
		}
	}
	int ans = 0;
	for(int i = 1; i <= n; i++) 
		if(!vis[i]) ans++;
	std::cout << ans << '\n';
	for(int i = 1; i <= n; i++) {
		if(vis[i]) continue;
		std::cout << i << ' ';
	}
	for(int i = 1; i <= n; i++) vis[i] = false; 
	std::cout << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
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
