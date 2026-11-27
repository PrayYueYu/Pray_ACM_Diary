#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n;
bool ask(int x, int y) {
	std::cout << "? " << x << ' ' << y << std::endl;
	int f; std::cin >> f;
	return f;
}
void solve() {
	std::cin >> n;
	std::deque<int> dq, ans;
	for(int i = 1; i <= n; i++) {
		if(!dq.size()) {
			dq.push_back(i);
			continue;
		}
		int x = dq.back();
		if(ask(x, i)) dq.push_front(i);
		else dq.push_back(i);
	}
	int s = dq.back(); dq.pop_back();
	while(!dq.empty()) {
		int x = dq.front();
		dq.pop_front();
		if(!ans.size()) {
			ans.push_back(x);
			continue;
		}
		int y = ans.back();
		if(ask(y, x)) ans.push_front(x);
		else ans.push_back(x);
	}
	ans.push_back(s);
	std::cout << "! ";
	while(!ans.empty()) {
		std::cout << ans.front() << ' ';
		ans.pop_front();
	}
	std::cout << std::endl;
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
