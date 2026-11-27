#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, vis[N], p2[100];
std::string s[N];
void init() {
	for(int i = 0; i <= n + 2; i++) {
		vis[i] = false;
	}
}
std::string rev(std::string x) {
	std::string ans = "";
	for(int i = x.size() - 1; i >= 0; i--) ans += x[i];
	return ans;
}
void solve() {
	std::cin >> n;
	int maxx = -1;
	for(int i = 1; i <= n; i++) {
		std::cin >> s[i];
		s[i] = rev(s[i]);
		maxx = std::max(maxx, (int)s[i].size());
	}
	int now = std::max(0ll, maxx - 30);
	while(true) {
		if(now == maxx + 1) break;
		
		int cnt = 0;
		for(int i = 1; i <= n; i++) {
			for(int j = s[i].size() - 1; j >= now; j--) {
				if(s[i][j] == '0') continue;
				cnt += p2[j - now];
				vis[i] = true;
			}
			if(vis[i]) cnt--;
		}
		if(cnt > n) {
			for(int i = 1; i <= n; i++) vis[i] = false;
			now++;
			continue;
		}
		
		int maxn = -1, ansx = -1, ansy = -1;
		std::map<std::pair<int, int>, int> ump;
		for(int i = 1; i <= n; i++) {
			int las = -1;
			if(vis[i]) las = now;
			int st = std::min((int)s[i].size() - 1, now - 1);
			for(int j = st; j >= 0; j--) {
				if(s[i][j] == '0') continue;
				if(las == -1) {
					las = j;
					continue;
				}
				ump[{las, j}]++;
				int t = ump[{las, j}];
				if(t > maxn) {
					maxn = t;
					ansx = las, ansy = j;
				}
				else if(t == maxn) {
					if(ansx > las || (ansx == las && ansy > j)) {
						ansx = las, ansy = j;
					}
				}
				las = j;
			}
		}
		if(maxn >= cnt) {
			std::cout << now << ' ' << ansx << ' ' << ansy << ' ' << maxn << '\n';
			return;
		}
		for(int i = 1; i <= n; i++) vis[i] = false;
		now++;
	}
	std::cout << -1 << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	p2[0] = 1;
	for(int i = 1; i <= 62; i++) p2[i] = p2[i - 1] * 2ll;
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
