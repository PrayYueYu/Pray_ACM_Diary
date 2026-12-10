#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int n, maxn = -1, sum = 0;
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		int a;
		std::cin >> a;
		maxn = std::max(maxn, a);
		sum += a;
	}
	if(sum - maxn >= n || !maxn) std::cout << "Puss in Boots";
	else std::cout << "Donkey";
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
