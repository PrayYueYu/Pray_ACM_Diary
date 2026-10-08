#include<bits/stdc++.h>
#define int long long
const int N = 1000 + 10, mod = 998244353, INF = 1e18;
int n, fa[N], f[N][N];
std::vector<int> v[N];
int query(int x, int y) {
	std::cout << "? " << x << ' ' << y << '\n';
	std::cout.flush();
	int ans = 0; std::cin >> ans;
	return ans;
}
void solve() {
	std::cin >> n;
	int A = 0, maxn = -1;
	for(int i = 1; i <= n; i++) {
		f[1][i] = f[i][1] = query(1, i);
		if(maxn < f[1][i]) {
			maxn = f[1][i];
			A = i;
		}
	}
	for(int i = 1; i <= n; i++) {
		f[A][i] = f[i][A] = query(A, i);
		v[f[A][i]].push_back(i);
	}
	int fl = true;
	for(int i = 1; i <= n; i++) {
		if(v[i].size() == 2) fl = false;
	}
	if(fl) {
		int las = A;
		std::cout << "!\n";
		std::cout.flush();
		for(int i = 1; i <= n; i++) {
			if(v[i].size()) {
				std::cout << las << ' ' << v[i][0] << '\n';
				las = v[i][0];
				std::cout.flush();
			}
		}
		return;
	}
	int las = A;
	for(int i = 1; i <= n; i++) {
		if(!v[i].size()) break;
		if(v[i - 1].size() == 2) {
			int a = v[i - 1][0], b = v[i - 1][1];
			for(auto x: v[i]) {
				if(query(a, x) == 1) {
					fa[x] = a;
				}
				else fa[x] = b;
			}
		}
		else {
			for(auto x: v[i]) fa[x] = las;
		}
		if(v[i].size() == 1) las = v[i][0];
	}
	std::cout << "!\n";
	std::cout.flush();
	for(int i = 1; i <= n; i++) {
		if(i == A) continue;
		std::cout << i << ' ' << fa[i] << '\n';
		std::cout.flush();
	}
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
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
