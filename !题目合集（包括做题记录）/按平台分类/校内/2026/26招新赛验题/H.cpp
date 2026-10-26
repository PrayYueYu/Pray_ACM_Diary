#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, s, k, a[N], cnt[N];
bool check(int mid) {
	int r = 0, sum = 0, val = 0;
	for(int i = 1; i <= n; i++) cnt[i] = 0;
	for(int l = 1; l <= n; l++) {
		while(true) {
			if(r == n) break;
			if(cnt[a[r + 1]] % s == 0) {
				if(sum + 1 > mid) break;
				else sum++;
			}
			r++; cnt[a[r]]++;
		}
		val += (r - l + 1);
		cnt[a[l]]--;
		if(cnt[a[l]] % s == 0) sum--;
	}
	if(val >= k) return true;
	return false;
}

void solve() {
	std::cin >> n >> s >> k;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	int l = 1, r = n;
	while(l < r) {
		int mid = (l + r) >> 1;
		if(check(mid)) r = mid;
		else l = mid + 1;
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
