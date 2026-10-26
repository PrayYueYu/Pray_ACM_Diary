#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::string s, t;
void solve() {
	std::cin >> s >> t;
//	int n = s.size() - 1
	while(true) {
		int flag = false;
		for(int i = 0; i < s.size(); i++) {
			if(i + t.size() - 1 > s.size() - 1) break;
			int f = true;
			for(int j = i; j <= i + t.size() - 1; j++) {
				if(s[j] != t[j - i]) {
					f = false;
					break;
				}
			}
			if(f) {
				flag = true;
				for(int j = i; j <= i + t.size() - 1; j++) {
					if(s[j] == 'z') s[j] = 'a';
					else s[j]++;
				}
			}
		}
		if(!flag) break;
	}
	std::cout << s;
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
*/
