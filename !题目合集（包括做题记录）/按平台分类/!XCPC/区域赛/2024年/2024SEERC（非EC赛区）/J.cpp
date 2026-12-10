#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], cnt[N], f[N];
std::pair<int, int> calc(int t) {
	if(t <= 0) t += n;
	if(t > n) t -= n;
	int la = t - 1, ne = t + 1;
	if(la == 0) la = n;
	if(ne == n + 1) ne = 1;
	return {std::max({a[la], a[t], a[ne]}), std::min({a[la], a[t], a[ne]})};
} 
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		cnt[a[i]]++;
	}
	for(int i = 1; i <= n; i++) {
		int la = i - 1, ne = i + 1;
		if(i == 1) la = n;
		if(i == n) ne = 1;
		for(int j = i - 2; j <= i + 2; j++) {
			auto now = calc(j);
			if(a[i] == now.first || a[i] == now.second) f[a[i]] = true;
		}
	}
	for(int i = 1; i <= n; i++) {
		if(f[a[i]]) std::cout << n - cnt[a[i]] << ' ';
		else std::cout << n - cnt[a[i]] + 1 << ' ';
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
