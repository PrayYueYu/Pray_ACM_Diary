#include<bits/stdc++.h>
#define int long long
const int N = 1e5 + 10, mod = 998244353, INF = 1e18;

int n, a[N], ne[N];
int nex(int x) {
	int ans = 0;
	while(true) {
		if(!x) break;
		int t = x % 10;
		x /= 10;
		ans += t * t;
	}
	return ans;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		for(int j = i + 1; j <= n; j++) {
			if(a[i] == a[j]) {
				ans++;
				continue;
			}
			int x = a[i], y = a[j];
			x = nex(x), y = nex(y);
			for(int k = 1; k <= 30; k++) {
				x = ne[x];
				y = ne[y];
			}
			if(x == y) ans++;
		}
	}
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	for(int i = 1; i <= 1000; i++) {
		ne[i] = nex(i);
	}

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
*/
