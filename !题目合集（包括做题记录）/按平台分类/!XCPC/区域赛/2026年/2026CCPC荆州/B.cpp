#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, a[N], b[N], c[N], d[N], f[N], vis[N];
std::multiset<int> s;
void erase(int x) {
	auto it = s.find(x);
	s.erase(it);
}
void add(int x) {s.insert(x);}
void solve() {
	std::cin >> n >> m;
	for(int i = 1; i <= m; i++) {
		std::cin >> a[i] >> b[i] >> c[i] >> d[i];
		vis[d[i]] = true;
	}
	for(int i = 1; i <= n - m; i++) s.insert(0);
	int sum = 0;
	for(int i = m; i >= 1; i--) {
		int minn = 0;
		minn = (*s.begin());
		f[d[i]] = minn;
		add(f[d[i]]);
		erase(f[a[i]]);
		erase(f[b[i]]);
		if(c[i] == 1) {
			sum++;
			f[a[i]]--;
			f[b[i]]--;
			add(f[a[i]]);
			add(f[b[i]]);
		}
		else {
			f[a[i]]++;
			f[b[i]]++;
			add(f[a[i]]);
			add(f[b[i]]);
		}
	}
	int ans = INF;
	for(int i = 1; i <= n; i++) {
		ans = std::min(ans, f[i] + sum);
	}
	std::cout << ans << '\n';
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
