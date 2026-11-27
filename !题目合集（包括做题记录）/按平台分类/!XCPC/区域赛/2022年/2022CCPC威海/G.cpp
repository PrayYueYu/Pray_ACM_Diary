#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int val[N], vis[N], suf[N], pre[N], cnt, P;
int x, l, r;

void solve() {
	std::cin >> l >> r;
	int ans = 0;
	int t1 = (l * x) & P, t2 = (r * x) & P;
	if(cnt - val[t1] + l >= r) {
		ans = pre[val[t2]] - pre[val[t1] - 1];
		std::cout << ans << '\n';
		return;
	}
	ans = suf[val[t1]] + pre[val[t2]];
	l = l + cnt - val[t1] + 1;
	r = r - val[t2];
	ans += pre[cnt] * ((r - l + 1) / cnt);
	std::cout << ans << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
	std::cin >> x >> T;
	int f = 0;
	for(int i = 22; i >= 0; i--) {
		if(x >> i & 1) {
			P = P + (1ll << i);
			f = true;
		}
		else if(f) P += (1ll << i);
	}
	int now = x;
	while(true) {
		if(val[now]) break;
		val[now] = ++cnt;
		if(std::abs(std::__gcd((now ^ x) - now, x)) == 1) {
			vis[cnt] = 1;
		}
		now = now + x;
		now &= P;
	}
	for(int i = 1; i <= cnt; i++) pre[i] = pre[i - 1] + vis[i];
	
	for(int i = cnt; i >= 1; i--) suf[i] = suf[i + 1] + vis[i];

	while(T--) {
		solve();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
