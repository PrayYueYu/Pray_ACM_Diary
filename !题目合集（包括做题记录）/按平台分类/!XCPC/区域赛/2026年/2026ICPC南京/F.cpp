#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int a[10], b[10], c[10] = {0, 1000, 200, 300, 400, 500, 600};
void solve() {
	for(int i = 1; i <= 6; i++) {
		std::cin >> a[i];
//		sum[i] = sum[i - 1] + a[i];
	}
	int ans = -1;
	for(int i = 0; i <= 2; i++) { // 1
		for(int j = 0; j <= 2; j++) { //5
			for(int k = 0; k <= 2; k++) { //1~5
				for(int y = 1; y <= 6; y++) b[y] = a[y];
				b[1] -= i;
				b[5] -= j;
				for(int y = 1; y <= 5; y++) b[y] -= k;
				bool f = true;
				for(int y = 1; y <= 6; y++) {
					if(b[y] < 0) {
						f = false;
						break;
					}
				}
				if(!f) continue;
				int now = 0;
				now += i * 100 + j * 50 + 500 * k;
				int minn = std::min({b[1], b[2], b[3], b[4], b[5], b[6]});
				for(int y = minn; y >= std::max(0ll, minn - 2); y--) {
					for(int z = 1; z <= 6; z++) {
						b[z] -= y;
					}
					int mx = std::min({b[2], b[3], b[4], b[5], b[6]});
					for(int x = mx; x >= std::max(0ll, mx - 2); x--) {
						int nowx = now + 750 * x + y * 1500;
						for(int z = 1; z <= 6; z++) {
							int t = x;
							if(z == 1) t = 0;
							nowx += ((b[z] - t)) / 3 * c[z];
						}
						ans = std::max(ans, nowx);
					}
					
					for(int z = 1; z <= 6; z++) {
						b[z] += y;
					}
					
				}
			}
		}
	}
	std::cout << ans << '\n';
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
