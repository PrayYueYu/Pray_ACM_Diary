#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int sum[N], mon[100] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
bool check(int y) {
	if(y % 400 == 0) return true;
	if(y % 4 == 0 && y % 100 != 0) return true;
	return false;
}
void pre() {
	int yr = 1900, mo1 = 1, da1 = 1;
	int f1 = 0, f2 = 0;
	int da2 = 1, f = 1;
	while(true) {
		if(yr > 200000) break;
		
		if((da1 == 6 && mo1 <= 6) || (da1 == 8 && mo1 >= 7)) f1++;
		if((da1 == 21 && mo1 <= 6) || (da1 == 23 && mo1 >= 7)) f2++;
		
		da2++;
		if((da2 == 31 && f) || (da2 == 30 && !f)) {
			if(f1 && !f2) sum[yr]++;
			f ^= 1;
			da2 = 1;
			f1 = f2 = 0;
		}
		da1++;
		if((mo1 == 2 && ((check(yr) && da1 == 30) || (!check(yr) && da1 == 29))) || (mo1 != 2 && da1 == mon[mo1] + 1)) {
			da1 = 1;
			mo1++;
		}
		if(mo1 == 13) {
			mo1 = 1;
			yr++;
			sum[yr] = sum[yr - 1];
		}
	}
}
void solve() {
	int l, r;
	std::cin >> l >> r;
	std::cout << sum[r] - sum[l - 1] << '\n';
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
