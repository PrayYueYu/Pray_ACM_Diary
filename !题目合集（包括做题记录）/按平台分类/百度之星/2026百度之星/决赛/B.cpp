#include<bits/stdc++.h>
#define int long long 
const int N = 2e6 + 10, mod = 998244353;
int n, a[N], b[N], vis[N];
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
void init() {
	for(int i = 0; i <= n + 1; i++) {
		vis[i] = false;
	}
}
void solve() {
	n = read();
	int S = 1;
	for(int i = 1; i <= n; i++) {
		a[i] = read(), b[i] = read();
	}
	int sumb = 0, ans = 0, id = 0;
	for(int i = n; i >= 1; i--) {
		if(b[i]) {
			id = i;
			break;
		}
	}
	if(!id) {
		std::cout << 0 << '\n';
		return;
	}
	vis[id] = true;
	sumb = b[id];
	int las = id, F = false;
	for(int i = id - 1; i >= 1; i--) {
		if(a[i] <= 1) {
			vis[i] = true;
			sumb += b[i];
			las = i;
			continue;
		}
		int now = sumb;
		int f = true;
		if(now >= b[i]) f = false;
		now = now * (a[i] - 1);
		if(now >= b[i]) f = false;
		if(f) {
			vis[i] = true;
			sumb += b[i];
			las = i;
		}
		else {
			sumb = sumb * a[i];
			if(sumb > 1000000000ll) break;
		}
	}
	for(int i = 1; i <= id; i++) {
		if(vis[i] || a[i] <= 1) {
			ans = (ans + S * b[i] % mod) % mod;
		}
		else S = S * a[i] % mod;
	}
	std::cout << ans << '\n';
}
signed main() {
	int T = 1;
	T = read();
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
1
10
2 10
2 10
2 10
2 10
2 10
2 81
2 10
2 10
2 10
2 10
*/
