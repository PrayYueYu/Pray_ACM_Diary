#include<bits/stdc++.h>
#define int long long
const int N = 1e7 + 10, mod = 998244353, INF = 1e18;
bool vis[N];
int n, p[N];
void pre() {
	int cnt = 0;
	for(int i = 2; i <= N - 10; i++) {
		if(!vis[i]) p[++cnt] = i;
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] > N - 10) break;
			vis[i * p[j]] = true;
			if(i % p[j] == 0) break;
		}
	}
//	for(int i = 1; i <= 100; i++) {
//		int f = false;
//		for(int j = 1; j < i; j++) {
//			if(vis[p[i] % p[j]]) f = true;
//		}
//		if(f) std::cout << p[i] << ": YES\n";
//		else std::cout << p[i] << ": NO\n";
//	}
}
void solve() {
	std::cin >> n;
	int f = true, sum = 0;
	for(int i = 1; i <= n; i++) {
		int a;
		std::cin >> a;
		if(!a) continue;
		if(a == 1 || (!vis[a] && a <= 7)) f = false;
		else {
			if(!vis[a]) sum += 2;
			else sum++;
		}
	}
	if(!f) std::cout << -1 << '\n';
	else std::cout << sum << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	pre();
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
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
