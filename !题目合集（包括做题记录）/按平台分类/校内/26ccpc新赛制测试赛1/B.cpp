#include<bits/stdc++.h>
#define int __int128
const int N = 2e6 + 10, INF = 1e18;
int p, y;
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
void print(int x) {
    if (x < 0) {
        putchar('-');
        print(-x);
        return;
    }
    if (x >= 10) print(x / 10);
    putchar(x % 10 + '0');
}
int ksm(int x, int y, int mod) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		x = x * x % mod;
		y >>= 1;
	}
	return ans;
}
int query(int x) {
	std::cout << "? ";
	print(x);
	std::cout << '\n';
	std::cout.flush();
	int r; r = read();
	return r;
}
void solve() {
	p = read(), y = read();
	int n = query(p - 1);
	int b = query(0);
	int a = ((n - b) % p + p) % p * ksm(p - 1, p - 2, p);
	a %= p;
	int ans = ((y - b) % p + p) % p;
	ans = ans * ksm(a, p - 2, p) % p;
	std::cout << "! ";
	print(ans);
	std::cout << '\n';
	std::cout.flush();
}
signed main() {
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
*/
