#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int a[N], n, L, k;
void solve() {
	int id;
	std::cin >> id;
	if(id == 1) {
		std::cin >> n >> L;
		for(int i = 1; i <= n; i++) {
			std::cin >> a[i];
			a[i] = a[i] / L;
		}
		std::sort(a + 1, a + n + 1);
		for(int i = n; i >= 1; i--) std::cout << a[i] << ' ';
	}
	else {
		std::cin >> n >> k;
		for(int i = 1; i <= n; i++) {
			std::cin >> a[i];
		}
		int sum = 0;
		for(int i = 1; i <= n; i++) {
			if(sum + a[i] >= k) {
				std::cout << i << '\n';
				return;
			}
			sum += a[i];
		}
		std::cout << -1;
	}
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
