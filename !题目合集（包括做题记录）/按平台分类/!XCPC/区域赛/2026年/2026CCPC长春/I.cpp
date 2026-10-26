#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int op, n;
std::string s;
void solve() {
	if(op == 1) {
		std::cin >> n;
		std::cin >> s;
		s = " " + s;
		std::string ans = "";
		for(int i = 1; i <= n - 1; i += 2) {
			if(s[i] == '0' && s[i + 1] == '0') {
				ans += "010";
			}
			else if(s[i] == '1' && s[i + 1] == '1') {
				ans += "101";
			}
			else if(s[i] == '1' && s[i + 1] == '0') {
				if(ans.size() == 0) {
					ans += "110";
					continue;
				}
				if(ans[ans.size() - 1] == '0') {
					ans += "110";
				}
				else ans += "001";
			}
			else {
				int now = i;
				int f = -1;
				while(true) {
					if(now + 2 > n) {
						break;
					}
					if(now + 3 > n) {
						if(s[now + 2] == '0') f = 0;
						else f = 1;
						break;
					}
					if(s[now + 2] == '0' && s[now + 3] == '1') {
						now += 2;
						continue;
					}
					if(s[now + 2] == '0') {
						f = 0;
						break;
					}
					if(s[now + 2] == '1') {
						f = 1;
						break;
					}
				}
//				std::cout << now << '\n';
				for(int j = i; j <= now; j += 2) {
					if(f == -1) {
						ans += "100";
						continue;
					}
					if(f == 1) ans += "100";
					else ans += "011";
				}
				
				i = now;
			}
			
		}
		if(n & 1) ans += s[n];
		std::cout << ans.size() << std::endl << ans << std::endl;
	}
	else {
		std::cin >> n >> s;
		s = " " + s;
		std::string ans = "";
		for(int i = 1; i <= n - 1; i += 3) {
			if(s[i] == '0') {
				if(s[i + 1] == '1') {
					if(s[i + 2] == '1') {
						ans += "01";
					}
					else ans += "00";
				}
				else {
					ans += "10";
				}
			}
			else {
				if(s[i + 1] == '1') {
					ans += "10";
				}
				else {
					if(s[i + 2] == '1') {
						ans += "11";
					}
					else ans += "01";
				}
			}
		}
		if(n % 3 == 1) ans += s[n];
		std::cout << ans.size() << std::endl << ans << std::endl;
	}
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
//	freopen("1.out", "w", stdout);
	int T = 1; 
	std::cin >> T >> op;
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
1 1
11
11011001010
*/
