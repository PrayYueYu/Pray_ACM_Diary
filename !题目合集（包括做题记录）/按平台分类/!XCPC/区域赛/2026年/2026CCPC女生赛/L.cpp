#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, q, s[100], e[100], f[100];
std::map<std::pair<std::string, std::string>, int> mp;
bool check(int sx, int ex) {
	if(5 * sx >= ex) return true;
	return false;
}
void solve() {
	std::set<int> ans;
	std::cin >> n >> m >> q;
	for(int i = 0; i <= 25; i++) {
		s[i] = e[i] = 0;
		f[i] = 0;
	}
	for(int i = 1; i <= q; i++) {
		std::string nam, pid, res;
		int tim;
		std::cin >> nam >> pid >> res >> tim;
		int t = mp[{nam, pid}];
		if(!t) {
			e[pid[0] - 'A']++;
			if(res == "WA") mp[{nam, pid}] = 2;
			else mp[{nam, pid}] = 1, s[pid[0] - 'A']++;
		}
		else if(t == 2) {
			if(res == "AC") {
				mp[{nam, pid}] = 1;
				s[pid[0] - 'A']++;
			}
		}
		
		for(int j = 0; j < n; j++) {
			if(s[j] >= 50 || (e[j] > 0 && check(s[j], e[j])) || tim >= 240) {
				if(!f[j]) f[j] = 1;
			}
			else {
				if(f[j]) {
					f[j] = 0;
					ans.insert(j);
				}
			}
		}
	}
	for(auto x: ans) std::cout << (char)(x + 'A');
	if(!ans.size()) std::cout << '-';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	solve();
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
