#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, fa[N], u[N], v[N], mr;
void Read() {
	for(int i = 1; i <= mr; i++) {
		std::cin >> u[i] >> v[i];
	}
}
void Print() {
	std::cout << mr << std::endl;
	for(int i = 1; i <= mr; i++) {
		std::cout << u[i] << ' ' << v[i] << std::endl;
	}
}
int getfa(int x) {
	if(fa[x] == x) return fa[x];
	return fa[x] = getfa(fa[x]);
}
void merge(int u, int v) {
	int fau = getfa(u), fav = getfa(v);
	if(fau == fav) return;
	fa[fau] = fav;
}
signed main(int argc, char *argv[]) {
    int id = argc > 1 ? atoi(argv[1]) : 0;
    std::cin >> n >> mr;
    for(int i = 1; i <= n; i++) fa[i] = i;
    Read(); Print();
    if(id == 0) {
    	for(int i = 1; i <= mr; i++) {
    		merge(u[i], v[i]);
		}
		for(int j = 1; j <= 3; j++) {
			std::cin >> mr;
			for(int i = 1; i <= mr; i++) {
				std::cin >> u[i] >> v[i];
				merge(u[i], v[i]);
			}
		}
		int ans = 0;
		for(int i = 1; i <= n; i++) {
			if(getfa(i) == i) ans++;
		}
		std::cout << ans << std::endl;
		return 0;
	}
	else {
		int ans;
		std::cin >> ans;
		std::cout << ans << std::endl;
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
