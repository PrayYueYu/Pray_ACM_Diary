#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, k, a[100];
void solve() {
	std::cin >> n >> k;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	if(a[n] >= a[n - 1]) {
		std::cout << "Python will never be faster than C++\n";
		return;
	}
	int now = n + 1;
	int las1 = a[n], las2 = a[n - 1];
	while(true) {
		int x = std::max(0ll, las1 * 2 - las2);
		if(x < k) {
			std::cout << "Python 3." << now << " will be faster than C++";
			return;
		}
		now++;
		las2 = las1;
		las1 = x;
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
test:
*/
