#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 2e18;
int a[N], b[N], c[N], n, k;
bool check(int mid) {
	int sum = 0;
	for(int i = 1; i <= n; i++) {
		if(a[i] + b[i] + c[i] >= mid) continue;
		if(a[i] > b[i] || a[i] > c[i] || b[i] > c[i]) {
			sum += mid - (a[i] + b[i] + c[i]);
			if(sum > k) return false;
			continue;
		}
		int minn = std::min(c[i] - b[i] + 1, b[i] - a[i] + 1);
		sum += mid - (a[i] + b[i] + c[i]) + 2 * minn;
		if(sum > k) return false;
	}
	if(sum > k) return false;
	return true;
}
void solve() {
	std::cin >> n >> k;
	int maxn = INF;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i] >> b[i] >> c[i];
		if(a[i] == b[i] && b[i] == c[i]) {
			maxn = std::min(maxn, a[i] + b[i] + c[i]);
		}
	}
	int l = -3000000000ll, r = maxn;
	while(l < r) {
		int mid = (l + r + 1) >> 1;
		if(check(mid)) l = mid;
		else r = mid - 1;
	}
	std::cout << l << '\n';
	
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
*/
