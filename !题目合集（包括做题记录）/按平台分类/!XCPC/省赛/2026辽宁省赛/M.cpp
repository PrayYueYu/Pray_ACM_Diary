#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, fa[N], a[N], h[N], son[N]; 
std::string s;
void init() {
	for(int i = 0; i <= n + 1; i++) son[i] = h[i] = 0;
}
void solve() {
	std::vector<int> ans;
	if(s == "first") {
		std::cin >> n;
		for(int i = 2; i <= n; i++) {
			std::cin >> fa[i];
			if(fa[i] == 1) h[i] = 2;
			else son[fa[i]]++;
		}
		fa[n] = -1;
		int sum = 0;
		for(int i = 2; i <= n; i++) {
			if(h[i] != 2) break;
			sum += son[i] + 1;
			ans.push_back(sum);
		}
		std::cout << ans.size() << '\n';
		for(auto x: ans) std::cout << x << ' ';
		std::cout << '\n';
		std::cout.flush();
	}
	else {
		std::cin >> n;
		for(int i = 1; i <= n; i++) std::cin >> a[i];
		std::sort(a + 1, a + n + 1);
		for(int i = 1; i <= n; i++) ans.push_back(1);
		for(int i = 1; i <= n; i++) {
			for(int j = 1; j <= a[i] - a[i - 1] - 1; j++) ans.push_back(i + 1);
		}
		std::cout << ans.size() + 1 << '\n';
		for(auto x: ans) std::cout << x << ' ';
		std::cout.flush();
	}
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	std::cin >> s;
	int T; std::cin >> T;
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
