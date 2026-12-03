#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, tr[N][2], q, f[N], sum[N][2];
std::string s;
void init() {
	for(int i = 0; i <= n + 1; i++) {
		tr[i][0] = tr[i][1] = 0;
		sum[i][0] = sum[i][1] = 0;
		f[i] = 0;
	}
}
int lowbit(int x) {
	return x & (-x);
}
int query(int x, int t) {
	int ans = 0;
	while(x) {
		ans += tr[x][t];
		x -= lowbit(x);
	}
	return ans;
}
void add(int x, int y, int t) {
	while(x <= n) {
		tr[x][t] += y;
		x += lowbit(x);
	}
}
int re(int x) {
	int ans = query(x - 1, s[x] - '0');
	if(s[x] != s[x - 1]) {
		ans += x - 1;
	}
	return ans;
}
void addx(int x, int y, int t) {
	while(x <= n) {
		sum[x][t] += y;
		x += lowbit(x);
	}
}
int queryx(int x, int t) {
	int ans = 0;
	while(x) {
		ans += sum[x][t];
		x -= lowbit(x);
	}
	return ans;	
}
int calc(int x, int t) {
	if(x >= n) return 0;
	return queryx(n, t) - queryx(x, t);
}
void solve() {
	std::cin >> n >> q;
	std::cin >> s; s = "a" + s + "a";
	int ans = 0;
	for(int i = 1; i <= n; i++) {
		if(s[i] != s[i - 1]) {
			f[i] = query(i - 1, s[i] - '0') + i - 1;
			add(i, i - 1, s[i] - '0');
		}
		else f[i] = f[i - 1];
		ans += f[i];
		addx(i, 1, s[i] - '0');
	}
	std::cout << ans << ' ';
	for(int x = 1; x <= q; x++) {
		int i; std::cin >> i;
		ans -= re(i);
		int t1 = s[i] - '0'; int t2 = 1 ^ t1;
		if(s[i - 1] != s[i]) {
			if(s[i + 1] != s[i]) {
				ans -= calc(i, t2) * i;
				ans -= calc(i, t1) * (i - 1);
				add(i, -(i - 1), t1); add(i + 1, -i, t2);
				s[i] = t2 + '0';
			}
			else {
				ans += calc(i, t1);
				add(i, -(i - 1), t1);
				add(i + 1, i, t1);
				s[i] = t2 + '0';
			}
		}
		else {
			if(s[i + 1] == s[i]) {
				ans += calc(i, t1) * i;
				ans += calc(i, t2) * (i - 1);
				add(i, i - 1, t2);
				add(i + 1, i, t1);
				s[i] = t2 + '0';
			}
			else {
				ans -= calc(i, t2);
				add(i, i - 1, t2);
				add(i + 1, -i, t2);
				s[i] = t2 + '0';
			}
		}
		addx(i, -1, t1); addx(i, 1, t2);
		ans += re(i);
		std::cout << ans << ' ';
	}
	std::cout << '\n';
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
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
