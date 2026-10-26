#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;

int n, a[N], b[N];

signed main(int argc, char *argv[]) {
    int id = argc > 1 ? atoi(argv[1]) : 0;
    if(id == 0) {
    	std::cin >> n;
    	for(int i = 1; i <= n; i++) {
    		std::cin >> a[i];
		}
		std::sort(a + 1, a + n + 1);
		std::cout << n << '\n'; std::cout.flush();
		for(int i = 1; i <= n; i++) {
			std::cout << a[i] << ' ';
		}
		std::cout << '\n';
		std::cout.flush();
		int f;
		std::cin >> f;
		std::cout << f << '\n';
		std::cout.flush();
		return 0;
	}
	
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> b[i];
	}
	std::sort(b + 1, b + n + 1);
	int nx;
	std::cin >> nx;
	for(int i = 1; i <= nx; i++) {
		std::cin >> a[i];
	}
	int f = true;
	for(int i = 1; i <= n; i++) {
		if(a[i] != b[i]) f = false;
	}
	if(nx != n) f = false;
	std::cout << f << '\n';
	std::cout.flush();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
