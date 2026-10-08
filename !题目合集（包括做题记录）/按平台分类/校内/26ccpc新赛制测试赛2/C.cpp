#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::priority_queue<int> q;
int n, a[N], b[N];
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	for(int i = 1; i <= n; i++) {
		std::cin >> b[i];
	}
	int sum = 0, ans = 0, f = true;
	for(int i = 1; i <= n; i++) {
		sum += a[i];
		q.push(b[i]);
		if(sum < 0) {
			while(!q.empty()) {
				sum += q.top();
				ans++;
				q.pop();
				if(sum >= 0) break;
			}
			if(sum < 0) {
				f = false;
				break;
			}
		}
	}
	if(!f) std::cout << -1;
	else std::cout << ans << '\n';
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
