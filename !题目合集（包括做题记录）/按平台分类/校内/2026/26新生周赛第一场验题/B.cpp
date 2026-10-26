#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, q;
std::map<std::pair<int, int>, int> mp;
void solve() {
	std::cin >> n >> q;
	for(int i = 1; i <= q; i++) {
		int op, a, b;
		std::cin >> op >> a >> b;
		if(op == 1) {
			mp[{a, b}] = 1;
		}
		else if(op == 2) {
			mp[{a, b}] = 0;
		}
		else {
			if(mp[{a, b}] && mp[{b, a}]) {
				std::cout << "Yes\n";
			}
			else std::cout << "No\n";
		}
	}
}
signed main() {
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
