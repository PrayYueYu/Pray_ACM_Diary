#include<bits/stdc++.h>
#define int __int128
const int N = 2e5 + 10;
int n, A, B, C;
struct S {
	int a, b, pos;
} s[N];
bool cmp(S x, S y) {return x.pos < y.pos;}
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
void solve() {
	n = read(); A = read(), B = read(), C = read();
	for(int i = 1; i <= n; i++) {
		s[i].a = read(), s[i].b = read();
		s[i].pos = A * B - C * s[i].b;
	}
	std::sort(s + 1, s + n + 1, cmp);
	int suma = 0;
	std::priority_queue<int> q;
	for(int i = 1; i <= n; i++) {
		if(s[i].b > B) continue;
		q.push(s[i].a);
		suma += B * s[i].a;
		if(suma > s[i].pos) {
			suma -= B * q.top();
			q.pop();
			continue;
		}
	}
	long long ans = q.size();
	std::cout << ans << '\n';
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
test:
*/
