#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], k;
bool check(int mid) {
	int sum = 0, rek = k, rem = 0;
	int r = mid % (n - 1), kx = mid / (n - 1);
	if(!r) r = n - 1, kx--;
	r--;
	rem = kx - 1;
	int cnt = 0;
	for(int i = 1; i <= n; i++) {
		if(a[i] > kx) continue;
		cnt++;
		int now = kx - a[i];
		if(rem) {
			if(rem <= kx / 2) {
				int t = std::min(now, rem);
				rem -= t;
				now -= t;
			}
			else {
				if(now > kx / 2) {
					int t = kx / 2;
					now -= t;
					rem -= t;
				}
				else {
					rem -= now;
					now = 0;
				}
			}
		}
		if(rek) {
			int t = std::min(rek, now);
			rek -= t;
			now -= t;
		}
		if(now) return false;
	}
	int t = 0;
	if(cnt >= 2) t = n - cnt + std::min(rem + rek, cnt - 1);
	else t = n - (cnt - 1) + std::min(rem + rek, cnt);
	if(t >= r) return true;
	return false;
}
void solve() {
	std::cin >> n >> k;
	for(int i = 1; i <= n; i++) std::cin >> a[i];
	int l = n, r = 1e18;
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
	int T; std::cin >> T;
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
