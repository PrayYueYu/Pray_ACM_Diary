#include<bits/stdc++.h>
#define int long long
const int N = 50 + 10, mod = 998244353, INF = 1e18;
int n, a[N];
int b, k, cnt;
int calc() {
	int ans = 0;
	for(int i = 1; i <= cnt; i++) {
		ans += (a[i] * (a[i] - 1)) / 2;
	}
	return ans;
}
std::vector<int> v[N * N][N];
void solve() {
	std::cin >> n >> b >> k;
	for(int i = 1; i <= n; i++) v[0][n].push_back(1);
	for(int i = n - 1; i >= b; i--) {
		for(int j = 0; j <= n * (n - 1) / 2; j++) {
			if(v[j][i + 1].size() == 0) continue;
			for(int k = 1; k < v[j][i + 1].size(); k++) {
				cnt = 0;
				for(int t = 0; t < v[j][i + 1].size(); t++) {
					if(t == k) {
						a[cnt] += v[j][i + 1][t];
						continue;
					}
					a[++cnt] = v[j][i + 1][t];
				}
				int c = calc();
				v[c][i].clear();
				for(int t = 0; t < v[j][i + 1].size(); t++) {
					if(t == k) {
						v[c][i][t - 1] += v[j][i + 1][t];
						continue;
					}
					v[c][i].push_back(v[j][i + 1][t]);
				}
			}
		}
	}
	if(v[k][b].size()) {
		for(auto x: v[k][b]) {
			std::cout << x << ' ';
		}
		std::cout << '\n';
		int now = 1;
		for(auto x: v[k][b]) {
			int t = now + x - 1;
			for(int i = 1; i <= x; i++) {
				std::cout << t << ' ';
				t--;
			}
			now = now + x;
		}
		return;
	}
	std::cout << "IMPOSSIBLE";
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
