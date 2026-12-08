#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 1e9 + 7, INF = 1e18;
int vis[100], p[100], n, r, msk[100];
void insert(int x) {
	int msk_now = 0;
	for(int i = 60; i >= 0; i--) {
		if(!(x >> i & 1)) continue;
		if(!p[i]) {
			p[i] = x;
			r++;
			msk[i] = msk_now ^ (1ll << i);
			return;
		}
		x = x ^ p[i];
		msk_now ^= msk[i];
	}
	for(int i = 0; i <= 59; i++) {
		if(msk_now >> i & 1) vis[i] = true;
	}
}
int ksm(int x, int y) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		y >>= 1;
		x = x * x % mod;
	}
	return ans;
}
void solve() {
	std::cin >> n;
	int inv2 = ksm(2, mod - 2);
	for(int i = 1; i <= n; i++) {
		int x, z = 0;
		std::cin >> x;
		insert(x);
		for(int j = 0; j <= 60; j++) {
			if(p[j] && !vis[j]) z++;
		}
		int p22 = ksm(2, i - r);
		std::cout << ((ksm(2, i) - ((i + z) * p22 % mod * inv2 % mod) % mod) % mod + mod) % mod << '\n';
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
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
