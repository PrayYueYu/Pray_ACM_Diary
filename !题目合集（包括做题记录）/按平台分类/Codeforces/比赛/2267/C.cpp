#include<bits/stdc++.h>
#define int long long
const int N = 3e5 + 10, mod = 998244353, INF = 1e18;
std::vector<int> v[N];
int n, a[N], x, vis[N], cnt, p[N];
void pre() {
	vis[1] = 1;
	for(int i = 2; i <= N - 10; i++) {
	    if(!vis[i]) {
	        p[++cnt] = i;
	        for(int j = 2; j <= N - 10; j++) {
	            if(i * j > N - 10) break;
	            vis[i * j] = i;
	        }
	        vis[i] = i;
	    }
	}
}
void solve() {
	std::cin >> n >> x;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		int y = a[i];
		while(true) {
			if(y == 1) break;
			if(vis[y] != vis[y / vis[y]])
				v[vis[y]].push_back(a[i]);
			y /= vis[y];
		}
	}
	int maxn = 0;
	while(true) {
		if(x == 1) break;
		int now = 0;
		for(auto y: v[vis[x]]) {
			now += y;
		}
		x /= vis[x];
		maxn = std::max(maxn, now);
	}
	std::cout << maxn << '\n';
	for(int i = 1; i <= n; i++) {
		while(true) {
			if(a[i] == 1) break;
			v[vis[a[i]]].clear();
			a[i] /= vis[a[i]];
		}
	}	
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
*/
