#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, p[N];
struct S {
	int a, b, c;
} s[N];
bool cmp1(int x, int y) {return s[x].a < s[y].a;}
bool cmp2(int x, int y) {return s[x].b < s[y].b;}
bool cmp3(int x, int y) {return s[x].c < s[y].c;}
std::vector<int> getD(std::vector<int>& v, int t1, int t2) {
	std::vector<int> ans;
	int cnt = 0;
	for(auto x: v) p[++cnt] = x;
	if(t1 == 1) std::sort(p + 1, p + cnt + 1, cmp1);
	if(t1 == 2) std::sort(p + 1, p + cnt + 1, cmp2);
	if(t1 == 3) std::sort(p + 1, p + cnt + 1, cmp3);
	if(t2 == 0) {
		for(int i = 1; i <= cnt / 2; i++) 
			ans.push_back(p[i]);
	}
	else {
		for(int i = cnt / 2 + 1; i <= cnt; i++)
			ans.push_back(p[i]);
	}
	return ans;
}
std::string ask(int a, int b, int c) {
	std::cout << "? " << a << ' ' << b << ' ' << c << '\n';
	std::cout.flush();
	std::string ans;
	std::cin >> ans;
	return ans;
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> s[i].a >> s[i].b >> s[i].c;
	}
	std::vector<int> s0;
	for(int i = 1; i <= n; i++) s0.push_back(i);
	while(true) {
		if(s0.size() == 1) break;
		std::vector<int> s1, s2, s3, s4;
		int a = 0, b = 0, c = 0;
		s1 = getD(s0, 1, 0);
		s3 = getD(s0, 1, 1);
		a = s[s3[0]].a;
		
		s2 = getD(s1, 2, 1);
		s1 = getD(s1, 2, 0);
		b = s[s2[0]].b;
		
		s4 = getD(s3, 3, 1);
		s3 = getD(s3, 3, 0);
		c = s[s4[0]].c;
		
		std::string sx = ask(a, b, c);
		if(sx == "000" || sx == "010") s0 = s4;
		if(sx == "001" || sx == "011") s0 = s3;
		if(sx == "100" || sx == "101") s0 = s2;
		if(sx == "110" || sx == "111") s0 = s1;
	}
	std::cout << "! " << s[s0[0]].a << ' ' << s[s0[0]].b << ' ' << s[s0[0]].c << '\n';
	std::cout.flush();
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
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
test:
*/
