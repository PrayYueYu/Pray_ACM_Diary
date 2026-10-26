#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int a, b;
signed main() {
	std::cin >> a >> b;
	while(true) {
		int A = a / 10, B = a % 10;
		int C = b / 10, D = b % 10;
		int nea = A * 10 + C, neb = B * 10 + D;
		if(nea < 24 && neb < 60) {
			std::cout << a << ' ' << b;
			return 0;
		}
		b++;
		if(b == 60) {
			a++; b = 0;
			if(a == 24) a = 0;
		}
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
