#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, ans[N], a[N];
void solve() {
	std::cin >> n;
	bool f = true;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		if(i >= 2 && a[i] > a[i - 1]) f = false;
		ans[i] = -1;
	}
	if(!f || (a[1] != n && a[1] != n - 1)) {
		std::cout << "NO\n";
		return;
	}
	std::deque<int> dq;
	for(int i = 0; i < a[n]; i++) dq.push_back(i);
	for(int i = n - 1; i >= 1; i--) {
		if(a[i] == a[i + 1]) {
			if(!dq.size()) {
				f = false;
				break;
			}
			int x = dq.front();
			if(x >= a[i]) {
				f = false;
				break;
			}
			dq.pop_front();
			ans[i + 1] = x;
		}
		else {
			for(int j = a[i + 1] + 1; j <= a[i] - 1; j++) {
				dq.push_back(j);
			}
		}
	}
	if(dq.size() > 1) f = false;
	if(!f) {
		std::cout << "NO\n";
		return;
	}
	if(dq.size()) ans[1] = dq.front();
	else ans[1] = 1000000000;
	std::cout << "YES\n";
	for(int i = 1; i <= n; i++) {
		if(ans[i] == -1) ans[i] = 1000000000;
		std::cout << ans[i] << ' ';
	}
	std::cout << '\n';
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
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
