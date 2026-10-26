#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k;
std::string s;
char ans[N];
void solve() {
	std::cin >> n;
	std::cin >> s; s = " " + s;
	int f = false;
	for(int i = n; i >= 1; i--) {
		if(s[i] == 'O') {
			if(!f) {
				f ^= 1;
				ans[i] = 'O';
			}
			else ans[i] = 'M';
		}
		else {
			if(!f) ans[i] = 'M';
			else {
				f ^= 1;
				ans[i] = 'O';
			}
		}
	} 
	std::cout << "YES\n";
	if(!k) return;
	for(int i = 1; i <= n; i++) {
		std::cout << ans[i];
	}
	std::cout << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
	std::cin >> T >> k;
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
