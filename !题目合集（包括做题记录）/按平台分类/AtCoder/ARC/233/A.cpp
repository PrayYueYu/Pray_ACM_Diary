#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, vis[N];
void init() {
	for(int i = 0; i <= n + 1; i++) vis[i] = false;
}
void print(int x) {
	std::cout << "! " << x << '\n';
	std::cout.flush();
	return;
}
bool ask(int x) {
	std::cout << "? " << x << '\n';
	std::cout.flush();
	std::string s;
	std::cin >> s;
	if(s == "Yes") return true;
	return false;
}
void solve() {
	std::cin >> n;
	int re = (3 * n) / 4, cnt = 0;
	for(int i = 1; i <= n / 2; i++) {
		if(ask(i)) {
			vis[i] = true;
			cnt++;
		}
		re--;
	}
	int sum = n / 2, maxn = n / 2;
	if(n & 1) maxn++;
	if(!(n & 1) && vis[n / 2]) sum--;
	if(sum >= maxn) {
		print(2);
		return;
	}
	if(cnt <= re) {
		for(int i = 1; i <= n / 2; i++) {
			if(!vis[i] || n - i == i) continue;
			if(!re) break;
			if(ask(n - i)) {
				print(2);
				return;
			}
			re--;
		}
	}
	else {
		for(int i = 1; i <= n / 2; i++) {
			if(vis[i] || n - i == i) continue;
			if(!re) break;
			if(!ask(n - i)) {
				print(2);
				return;
			}
			re--;
		}
	}
	for(int i = 1; i < n; i++) {
		if(!vis[i] && i != n - i) vis[n - i] = true;
	}
	std::bitset<N + 2> bs;
	bs[0] = 1;
	for(int i = 1; i < n; i++) {
		if(!vis[i]) continue;
		if(bs.test(n - i)) {
			print(3);
			return;
		}
		bs |= (bs << i);
	}
	print(-1);
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
