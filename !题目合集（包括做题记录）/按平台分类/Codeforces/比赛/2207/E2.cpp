#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 1000000007, INF = 1e18;
int n, a[N];
void solve() {
	std::cin >> n;
	bool f = true;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		if(i >= 2 && a[i] > a[i - 1]) f = false;
	}
	if(!f || (a[1] != n && a[1] != n - 1)) {
		std::cout << "0\n";
		return;
	}
	std::deque<int> dq;
	int ans = 1;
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
			ans = ans * dq.size() % mod;
			dq.pop_front();
		}
		else {
			for(int j = a[i + 1] + 1; j <= a[i] - 1; j++) {
				dq.push_back(j);
			}
			ans = ans * (i + 1) % mod;
		}
	}
	if(dq.size() > 1) f = false;
	if(!f) {
		std::cout << "0\n";
		return;
	}
	if(dq.size()) ans *= 1;
	else {
		if(a[1] == n) ans = ans * n % mod;
		else ans = ans * 1;
	}
	std::cout << ans << '\n';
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
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
