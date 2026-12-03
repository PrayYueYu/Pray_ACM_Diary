#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k, a[N], b[N];
void solve() {
	std::cin >> n >> k;
	int cnt1 = 0, cnt2 = 0;
	for(int i = 1; i <= n; i++) {
		int t; std::cin >> t;
		if(t & 1) a[++cnt1] = t;
		else b[++cnt2] = t;
	}
	if(!cnt1 || !cnt2) {
		if(k) {
			std::cout << -1 << '\n';
			return;
		}
		for(int i = 1; i <= cnt2; i++) std::cout << b[i] << ' ';
		for(int i = 1; i <= cnt1; i++) std::cout << a[i] << ' ';
		std::cout << '\n';
		return;
	}
	if(!k) {
		std::cout << -1 << '\n';
		return;
	}
	int maxn = std::min(cnt1 - 1, cnt2) * 2ll + std::min(2ll, std::max(0ll, cnt2 - (cnt1 - 1)));
	if(k > maxn) {
		std::cout << -1 << '\n';
		return;
	}
	int f1 = 0, f2 = 0, t = 0;
	if(k == 2 * cnt1) {
		f1 = f2 = 1;
		t = cnt1 - 1;
	}
	else {
		if(k & 1) {
			f1 = 1;
			t = (k - 1) / 2;
		}
		else t = k / 2;
	}
	if(cnt2 < f1 + f2 + t) {
		std::cout << -1 << '\n';
		return;
	}
	int nowb = 1;
	
	if(f1) {
//		std::cout << cnt2 - f1 - f2 - t + 1 << "Y\n";
		for(int i = 1; i <= cnt2 - f1 - f2 - t + 1; i++) std::cout << b[i] << ' ';
		nowb = cnt2 - f1 - f2 - t + 2;
	}
	if(f2) cnt2--;
	for(int i = 1; i <= cnt1; i++) {
		std::cout << a[i] << ' ';
		if(i < t) {
			std::cout << b[nowb] << ' ';
			nowb++;
		}
		else if(i == t) {
			for(int j = nowb; j <= cnt2; j++) std::cout << b[j] << ' ';
		}
	}
	if(f2) std::cout << b[cnt2 + 1] << ' ';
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
