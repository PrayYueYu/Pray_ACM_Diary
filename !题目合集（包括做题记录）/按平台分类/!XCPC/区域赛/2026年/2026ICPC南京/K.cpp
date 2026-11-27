#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, ans[N], a[N];
std::string s;
std::vector<int> v[N];
void solve() {
	std::cin >> n >> s;
	int now = 1, r = 1, t = 1, ba = 10, f = false;
	for(int i = 0; i < s.size(); i++) {
		if(s[i] == 'X') a[i] = 10;
		if(s[i] <= '9' && s[i] >= '0') a[i] = s[i] - '0'; 
		if(s[i] == '/') a[i] = ba;
		if(r <= 9) {
			if(s[i] == 'X') {
				ans[now] += a[i];
				v[i + 1].push_back(now);
				v[i + 2].push_back(now);
				ba = 10;
				r++, t = 1;
			}
			else if(s[i] == '/') {
				ans[now] += a[i];
				v[i + 1].push_back(now);
				ba = 10;
				r++, t = 1;
			}
			else {
				ans[now] += a[i];
				t++;
				ba -= a[i];
			}
			if(t == 3) {
				r++, t = 1;
				ba = 10;
			}
		}
		else {
			if(t <= 2) {
				if(s[i] == 'X') {
					ans[now] += a[i];
					f = true;
					t++;
					ba = 10;
				}
				else if(s[i] == '/') {
					ans[now] += a[i];
					f = true;
					t++;
					ba = 10;
				}
				else {
					ans[now] += a[i];
					ba -= a[i];
					t++;
				}
				if(t == 3 && !f) {
					now++, r = t = 1;
					ba = 10;
				}
			}
			else {
				ans[now] += a[i];
				now++, r = t = 1;
				ba = 10;
				f = false;
			}
		}
		
		for(auto x: v[i]) ans[x] += a[i];
	}
	for(int i = 1; i <= n; i++) {
		std::cout << ans[i] << ' ';
		ans[i] = 0;
	}
	std::cout << '\n';
	for(int i = 0; i < s.size(); i++) v[i].clear();
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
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
