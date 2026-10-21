#include<bits/stdc++.h>
#define int long long 
const int N = 2e6 + 10, mod = 998244353;
int n, m, a[N];
bool check(int x, int y) {
	if((x & y) == 0) return true;
	if((x ^ y) == 0) return true;
	return false;
}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	for(int i = 1; i <= m; i++) {
		int ans = 3, x;
		std::cin >> x;
		for(int j = 1; j <= n; j++) {
			int t1 = x & a[j];
			int t2 = x | a[j];
			int t3 = x ^ a[j];
			if(!t1 || !t3) {
				ans = 1;
				break;
			}
			for(int k = 1; k <= n; k++) {
				if(ans == 2) break;
				if(check(t1, a[k])) {
					ans = 2;
					break;
				}
				if(check(t2, a[k])) {
					ans = 2;
					break;
				}
				if(check(t3, a[k])) {
					ans = 2;
					break;
				}
			}
		}
		std::cout << ans << ' ';
	}
	std::cout << '\n';
}
signed main() {
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*

*/
