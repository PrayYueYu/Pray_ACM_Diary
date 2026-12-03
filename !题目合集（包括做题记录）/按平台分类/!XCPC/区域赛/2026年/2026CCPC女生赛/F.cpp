#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
void solve() {
	int x, y, l, r, v;
	std::cin >> x >> y >> l >> r >> v;
	int real = std::min(r, y) - std::max(l, x);
	int a = (y - x) * (r - l), b = real * v;
	int g = std::__gcd(a, b);
	std::cout << a / g << '/' << b / g;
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
| Writer: ÔÂö§Ş±‹¬ | 
-------------------
test:
*/
