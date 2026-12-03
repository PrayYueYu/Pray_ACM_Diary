#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int a[N], n, t;
void solve() {
	std::cin >> n >> t;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	int ans = 0, sumc = 0;
	std::priority_queue<int> q;
	for(int i = 1; i <= n; i++) {
		t -= a[i];
		int c;
		std::cin >> c;
		q.push(c);
		sumc += c;
		while(!q.empty()) {
			int x =q.top();
			if(t - sumc < 0) {
				q.pop();
				sumc -= x;
			}
			else break;
		}
		ans = std::max(ans, (int)q.size());
	}
	std::cout << ans << '\n';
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
test:
*/
