#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;


int query(int x) {
	std::cout << "? " << x << '\n';
	std::cout.flush();
	int f; std::cin >> f;
	return f;
}
void solve() {
	int l = 0, r = 1000000000;
	while(l < r) {
		int mid = (l + r) >> 1;
		if(query(mid)) r = mid;
		else l = mid + 1;
	}
	std::cout << "! " << l << '\n';
	std::cout.flush();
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
