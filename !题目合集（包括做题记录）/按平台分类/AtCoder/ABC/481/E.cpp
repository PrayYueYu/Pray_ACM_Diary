#include<bits/stdc++.h>
#define int long long
#define double long double
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, cnt1, cnt2, cnt3, cnt4, cnt5, cnt6, cnt7, cnt8;
double s1[N], s2[N], s3[N], s4[N];
void init() {cnt1 = cnt2 = cnt3 = cnt4 = cnt5 = cnt6 = cnt7 = cnt8 = 0;}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		int x, y;
		std::cin >> x >> y;
		if(x > 0 && y > 0) s1[++cnt1] = (double)y / x;
		else if(x < 0 && y > 0) s2[++cnt2] = (double)y / x;
		else if(x < 0 && y < 0) s3[++cnt3] = (double)y / x;
		else if(x > 0 && y < 0) s4[++cnt4] = (double)y / x;
		else if(!x) {
			if(y > 0) cnt7++;
			else cnt8++;
		}
		else {
			if(x > 0) cnt5++;
			else cnt6++;
		}
	}
	std::sort(s1 + 1, s1 + cnt1 + 1);
	std::sort(s2 + 1, s2 + cnt2 + 1);
	std::sort(s3 + 1, s3 + cnt3 + 1);
	std::sort(s4 + 1, s4 + cnt4 + 1);
	s1[0] = s2[0] = s3[0] = s4[0] = 2000000000;
	int ans = 0;
	double lask = 0;
	for(int i = 1; i <= cnt1 + 1; i++) {
		double nowk = s1[i];
		if(i == cnt1 + 1) nowk = 2000000000;
		int num1 = cnt4 + cnt5 + cnt8 + i - 1;
		int num2 = cnt2 + cnt7 + cnt6 + cnt1 - (i - 1);
		int val1 = std::upper_bound(s3 + 1, s3 + cnt3 + 1, lask) - s3;
		int val2 = std::lower_bound(s3 + 1, s3 + cnt3 + 1, nowk) - s3;
		val1--, val2--;
		for(int j = val2; j >= val1; j--) {
			int t = j;
			ans = std::max({ans, num2 + t, num1 + cnt3 - t});
		}
		lask = nowk;
	}
	
	lask = -2000000000;
	for(int i = 1; i <= cnt2 + 1; i++) {
		double nowk = s2[i];
		if(i == cnt2 + 1) nowk = 0;
		int num1 = cnt7 + cnt5 + cnt1 + i - 1;
		int num2 = cnt6 + cnt8 + cnt3 + cnt2 - (i - 1);
		int val1 = std::upper_bound(s4 + 1, s4 + cnt4 + 1, lask) - s4;
		int val2 = std::lower_bound(s4 + 1, s4 + cnt4 + 1, nowk) - s4;
		val1--, val2--;
		for(int j = val2; j >= val1; j--) {
			int t = j;
			ans = std::max({ans, num2 + t, num1 + cnt4 - t});
		}
		lask = nowk;
	}
	if(!cnt5 && !cnt6) ans = std::max({ans, cnt1 + cnt2 + cnt7, cnt3 + cnt4 + cnt8});
	if(!cnt7 && !cnt8) ans = std::max({ans, cnt1 + cnt4 + cnt5, cnt2 + cnt3 + cnt6});
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
