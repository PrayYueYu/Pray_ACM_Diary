#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int pl, cl, p[10], c[10], ps, cs;
std::string fo, dr;

void solve() {
	for(int i = 1; i <= 4; i++) {
		std::cin >> p[i];
	}
	for(int i = 1; i <= 4; i++) {
		std::cin >> c[i];
	}
	std::cin >> pl >> cl;
	std::cin >> fo >> dr;
	if(fo == "ZhuJiaoFan") ps += p[1], cs += c[1];
	else ps += p[2], cs += c[2];
	if(dr == "NaiCha") ps += p[3], cs += c[3];
	else ps += p[4], cs += c[4];
	if(ps <= pl && cs <= cl) {
		std::cout << "Piggy Good";
	}
	else if(ps > pl && cs <= cl) {
		std::cout << "Piggy Poor";
	}
	else if(ps <= pl && cs > cl) {
		std::cout << "Piggy Fat";
	}
	else std::cout << "Piggy Bad";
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
*/
