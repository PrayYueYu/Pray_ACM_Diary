#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int w, b;
double f[N][N][2], ans;
void solve() {
	ans = 0;
	std::cin >> w >> b;
	if(!w) {
		std::cout << 0;
		return;
	}
	if(!b) {
		std::cout << "1.0000000";
		return;
	}
	f[w - 1][b][0] = (double)w / (double)(w + b);
	f[w][b - 1][1] = (double)b / (double)(w + b);
	ans += f[w - 1][b][0];
	for(int i = w; i >= 0; i--) {
		for(int j = b; j >= 0; j--) {
			if((w + b - i - j) % 3 == 2) {
				f[i][j][1] = f[i][j + 1][1] * (double)(j + 1) / (i + j + 1);
			}
			else if((w + b - i - j) % 3 == 1){
				if((i == w - 1 && j == b) || (i == w && j == b - 1)) continue;
				f[i][j][0] = f[i + 2][j][1] * (double)(i + 2) / (i + j + 2) * (i + 1) / (i + j + 1);
				f[i][j][0] += f[i + 1][j + 1][1] * (double)(j + 1) / (i + j + 2) * (i + 1) / (i + j + 1);
				
				f[i][j][1] = f[i][j + 2][1] * (double)(j + 2) / (i + j + 2) * (j + 1) / (i + j + 1);
				f[i][j][1] += f[i + 1][j + 1][1] * (double)(i + 1) / (i + j + 2) * (j + 1) / (i + j + 1);
				ans += f[i][j][0];
			}
		}
	}
	printf("%.11lf\n", ans);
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
