#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int n, maxn[120], minn[120], a[N][110], q;
void init() {
	for(int j = 0; j <= 100; j++) {
		maxn[j] = 0;
		minn[j] = INF;
	}
}
std::multiset<int> s;
void solve() {
	std::cin >> n >> q;
	init();
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i][0];
		maxn[0] = std::max(maxn[0], a[i][0]);
		minn[0] = std::min(minn[0], a[i][0]);
	}
	for(int i = 1; i <= 100; i++) {
		s.clear();
		for(int j = 1; j <= n; j++) {
			for(int k = j + 1; k <= n; k++) {
				int t = (a[j][i - 1] ^ a[k][i - 1]);
				if(s.size() < n) s.insert(t);
				else {
					auto it = s.end(); it--;
					int maxx = *it;
					if(t >= maxx) continue;
					it = s.find(maxx); s.erase(it);
					s.insert(t);
				}
			}
		}
		int cnt = 0;
		for(auto x: s) {
			a[++cnt][i] = x;
			maxn[i] = std::max(maxn[i], a[cnt][i]);
			minn[i] = std::min(minn[i], a[cnt][i]);
		}
	}
	for(int i = 1; i <= q; i++) {
		int x;
		std::cin >> x;
		x = std::min(x, 100ll);
		std::cout << maxn[x] - minn[x] << '\n';
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
