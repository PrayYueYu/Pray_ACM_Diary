#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, l[10], maxn, S;
std::vector<int> v;
int calc(int x) {
	return x * (x + 1) / 2;
}

void solve() {
	std::cin >> n;
	v.clear();
	maxn = calc(n); v.push_back(n);
	
	for(int i = 0; i <= n; i += 2) {
		if(n - 3 - i * 2 < 0) break;
		l[2] = l[4] = i;
		int t = (n - 3 - i * 2);
		for(int j = -3; j <= 3; j++) {
			l[3] = t / 2 + j;
			l[1] = t - l[3];
			if(l[3] < 0 || l[1] < 0) continue;
			if(l[3] % 2 == 0) continue;
			int now = calc(l[1]) + calc(l[2]) + calc(l[3]) + calc(l[4]);
			now += (l[1] + 1) * (l[3] + 1);
			if(now < maxn) {
				maxn = now; v.clear();
				for(int k = 1; k <= 4; k++) v.push_back(l[k]);
			}
		}
	}
	
	for(int i = 1; i <= n; i += 2) {
		if(n - 3 - i * 2 < 0) break;
		l[2] = l[3] = i;
		int t = (n - 3 - i * 2);
		for(int j = -3; j <= 3; j++) {
			l[1] = t / 2 + j;
			l[4] = t - l[1];
			if(l[1] < 0 || l[4] < 0) continue;
			int now = calc(l[1]) + calc(l[2]) + calc(l[3]) + calc(l[4]);
			now += (l[1] + 1) * (l[4] + 1);	
			if(now < maxn) {
				maxn = now; v.clear();
				for(int k = 1; k <= 4; k++) v.push_back(l[k]);
			}		
		}
	}
	
	for(int i = 0; i <= n; i++) {
		if(n - 2 - i < 0) break;
		l[2] = i;
		int t = n - 2 - i;
		l[1] = t / 2, l[3] = t - l[1];
		int now = calc(l[1]) + calc(l[2]) + calc(l[3]);
		if(l[2] % 2 == 0) now += (l[1] + 1) * (l[3] + 1);
		if(now < maxn) {
			maxn = now; v.clear();
			for(int k = 1; k <= 3; k++) v.push_back(l[k]);
		}
	}
	
	for(int i = 1; i <= n; i++) {
		int now = calc(i - 1) + calc(n - i);
		if(now < maxn) {
			maxn = now;
			v.clear();
			v.push_back(i - 1);
			v.push_back(n - i);
		}
	}
	for(int i = 0; i < v.size(); i++) {
		for(int j = 1; j <= v[i]; j++) std::cout << 0;
		if(i != v.size() - 1) std::cout << 1;
	}
	std::cout << '\n';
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
*/
