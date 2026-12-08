#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, b, a[N];
signed main() {
	std::cin >> n >> b;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		a[n + i] = a[i];
	}
	int minn = n;
	for(int j = 0; j < b; j++) {
		int cnt = INF, cnt0 = 0;
		for(int i = 1; i <= 2 * n; i++) {
			if(!(a[i] >> j & 1)) {
				if(cnt) minn = std::min(minn, cnt);
				cnt = 0;
				cnt0++;
				if(cnt0 >= 3) minn = 1;
			}
			else cnt++, cnt0 = 0;
		}
	}
	std::cout << minn << '\n';
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Ş±‹¬ | 
-------------------
test:
*/
