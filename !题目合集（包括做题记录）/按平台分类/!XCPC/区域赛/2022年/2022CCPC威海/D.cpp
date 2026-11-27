#include<bits/stdc++.h>
const int N = 1e6 + 10, mod = 998244353;
int a[200], f[N], p2[20], g1[100], g2[100], g3[100];
std::vector<int> num[N];
std::vector<std::pair<int, int>> v[20];
void solve() {
	int cnt = 0, now = 0;
	for(int i = 1; i <= 5; i++) {
		std::string s = "";
		std::cin >> s;
		for(int j = 0; j < s.size(); j++) {
			if(s[j] == '#') {
				now = now + p2[cnt];
			}
			cnt++;
		}
	}
	std::cout << f[now] << '\n';
}
bool check(int t1, int t2, int x) {
	if(t1 < 0 || t1 > 18 || t2 < 0 || t2 > 18) return false;
	if(std::abs(g3[t1] - g3[t2]) == 2 && std::abs(g3[t1] - g3[x]) == 1 && std::abs(g3[t2] - g3[x]) == 1) return true;
	if(g3[x] == g3[t1] && g3[x] == g3[t2]) return true;
	return false;
}
signed main() {
	for(int i = 0; i <= 18; i++) std::cin >> a[i];
	p2[0] = 1;
	for(int i = 1; i <= 19; i++) p2[i] = p2[i - 1] * 2;
	
	for(int i = 0; i <= 2; i++) {
		g1[i] = 1000;
		g2[i] = 3;
		g3[i] = 1;
	}
	for(int i = 3; i <= 6; i++) {
		g1[i] = 4;
		g2[i] = 4;
		g3[i] = 2;
	}
	for(int i = 7; i <= 11; i++) {
		g1[i] = 5;
		g2[i] = 4;
		g3[i] = 3;
	}
	for(int i = 12; i <= 15; i++) {
		g1[i] = 5;
		g2[i] = 3;
		g3[i] = 4;
	}
	for(int i = 16; i <= 18; i++) {
		g1[i] = 4;
		g2[i] = 1000;
		g3[i] = 5;
	}
	
	for(int i = 0; i <= 18; i++) {
		int t1 = i - g1[i], t2 = i - g1[i] + 1;
		int t3 = i - 1, t4 = i + 1;
		int t5 =  i + g2[i], t6 = i + g2[i] + 1;
		if(check(t1, t6, i)) {
			v[i].push_back({t1, t6});
			v[i].push_back({t6, t1});
		}
		if(check(t2, t5, i)) {
			v[i].push_back({t2, t5});
			v[i].push_back({t5, t2});
		}
		if(check(t3, t4, i)) {
			v[i].push_back({t3, t4});
			v[i].push_back({t4, t3});
		}
	}
	
	for(int i = 0; i < (1ll << 19); i++) {
		int cnt = 0;
		for(int j = 0; j <= 18; j++) {
			if((i >> j & 1)) cnt++;
		}
		num[cnt].push_back(i);
	}
	f[0] = 0;
	for(int t = 1; t <= 19; t++) {
		for(auto i: num[t]) {
			for(int j = 0; j <= 18; j++) {
				if(!(i >> j & 1)) continue;
				int las = (i ^ p2[j]);
				f[i] = std::max(f[i], f[las]);
				for(auto x: v[j]) {
					int fr = x.first, to = x.second;
					if((i >> fr & 1) && !(i >> to & 1)) {
						las = (((i ^ p2[j]) ^ p2[fr]) ^ p2[to]);
						f[i] = std::max(f[i], f[las] + a[j]);
					}
				}
			}
		}
	}
	
	
	int T = 1; 
	std::cin >> T;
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
