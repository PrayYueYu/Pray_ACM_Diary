#include<bits/stdc++.h>
#define int long long
const int N = 1e7 + 10, mod = 998244353, INF = 1e18;
int cnt, p[N], l, r;
bool vis[N], F;
__int128 MAX = 1000000000000000000ll, n;
void init() {
	vis[1] = true;
	for(int i = 2; i < N; i++) {
		if(!vis[i]) {
			p[++cnt] = i;
		}
		for(int j = 1; j <= cnt; j++) {
			if(i * p[j] >= N) break;
			vis[i * p[j]] = true;
			if(i % p[j] == 0) break;
		}
	}
}
__int128 read() {
	__int128 x = 0, f = 1;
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
void print(__int128 x) {
    if (x < 0) {
        putchar('-');
        print(-x);
        return;
    }
    if (x >= 10) print(x / 10);
    putchar(x % 10 + '0');
}
std::vector<int> v;
void dfs(int t, __int128 now) {
	if(F) return;
	if(t == v.size()) {
		__int128 q = now + 1;
		if(n % q == 0) {
			F = true;
			print(std::min(q, n / q));
			std::cout << '\n';
			return;
		}
		return;
	}
	dfs(t + 1, now);
	__int128 nex = now * v[t];
	if(nex > MAX) return;
	dfs(t + 1, nex);
}
void solve() {
	v.clear();
	n = read();
	std::cin >> l >> r;
	if(n % 2 == 0) {
		std::cout << 2 << '\n';
		return;
	}
	for(int i = l; i <= r; i++) {
		if(!vis[i]) {
			v.push_back(i);
		}
	}
	F = false;
	dfs(0, 2);
}
int val;
void dfsx(int t, __int128 now) {
	if(t == v.size()) {
		int f = true;
		for(__int128 i = 2; i <= sqrt(now + 1); i++) {
			if((now + 1) % i == 0) {
				f = false;
				break;
			}
		}
//		if(f && now > 10000000000000) {
//			print(now + (__int128)1);
//			std::cout << '\n';
//		}
		val += f;
		return;
	}
	dfsx(t + 1, now);
	__int128 nex = now * (__int128)v[t];
	if(nex > MAX) return;
	dfsx(t + 1, nex);
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	init(); 
	for(int i = 3; i <= 100; i++) {
		if(!vis[i]) v.push_back(i);
	}
	dfsx(0, 2);
	std::cout << val;
	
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
