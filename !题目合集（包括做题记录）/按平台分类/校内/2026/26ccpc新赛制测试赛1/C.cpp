#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::string s, a, b;
int n, mod1 = 998244353, mod2 = 1000000007, p = 1331, r, q;
int pn1, pn2;
void solve() {
	int id;
	std::cin >> id;
	if(id == 2) {
		std::cin >> r >> s;
		std::cin >> q;
		n = s.size();
		for(int i = 1; i <= q; i++) {
			int x;
			std::cin >> x;
			std::cout << s[(x + r) % n];
		}
		return;
	}
	std::cin >> n >> a >> b;	
	pn1 = pn2 = 1;
	for(int i = 1; i < n; i++) {
		pn1 = pn1 * p % mod1;
		pn2 = pn2 * p % mod2;
	}
	int hash1 = 0, hash2 = 0;
	for(int i = 0; i < n; i++) {
		hash1 = (hash1 * p + a[i]) % mod1;
		hash2 = (hash2 * p + a[i]) % mod2;
	}
	int hashx = 0, hashy = 0;
	for(int i = 0; i < n; i++) {
		hashx = (hashx * p + b[i]) % mod1;
		hashy = (hashy * p + b[i]) % mod2;
	}

	for(int i = 0; i < n; i++) {
		if(hashx == hash1 && hashy == hash2) {
			std::cout << i;
			return;
		}
		hashx = ((hashx - b[i] * pn1 % mod1) % mod1 + mod1) % mod1;
		hashx = (hashx * p + b[i]) % mod1;
		hashy = ((hashy - b[i] * pn2 % mod2) % mod2 + mod2) % mod2;
		hashy = (hashy * p + b[i]) % mod2;
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);

	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
2
1
abcde
3
0 2 4
*/
