#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[10];
std::vector<std::pair<int, int>> v;
void solve() {
	std::cin >> n >> a[1] >> a[2] >> a[3];
	v.clear();
	if(a[1] == 1 && a[2] == 1 && a[3] == 5) {
		v.push_back({2, 6});
		v.push_back({2, 4});
		v.push_back({2, 8});
		v.push_back({2, 1});
		v.push_back({1, 5});
		v.push_back({1, 3});
		v.push_back({1, 7});
	}
	else if(a[3] >= 7) {
		v.push_back({1, 8});
		v.push_back({7, 4});
		v.push_back({4, 1});
		v.push_back({1, 6});
		v.push_back({8, 3});
		v.push_back({8, 5});
		v.push_back({5, 2});
		int f = 1, ed = 1;
		for(int i = 9; i <= a[3] + 1; i++) {
			if(f) v.push_back({i, 6}), ed = 6;
			else v.push_back({i, 1}), ed = 1;
			f = f ^ 1;
		}
		for(int i = a[3] + 2; i <= a[3] + a[2] + 1; i++) {
			v.push_back({i, ed});
		}
		for(int i = a[3] + a[2] + 1; i < n; i++) {
			v.push_back({i, i + 1});
		} 
	}
	else if(a[2] >= 2 && a[3]) {
		v.push_back({2, 4});
		v.push_back({4, 1});
		v.push_back({1, 3});
		int f = 1, ed = 1;
		for(int i = 5; i <= a[3] + 3; i++) {
			if(f) v.push_back({i, 3}), ed = 3;
			else v.push_back({i, 1}), ed = 1;
			f ^= 1;
		}
		for(int i = a[3] + 4; i <= a[3] + a[2] + 1; i++) {
			v.push_back({i, ed});
		}
		for(int i = a[2] + a[3] + 1; i < n; i++) {
			v.push_back({i, i + 1});
		}
	}
	else if(a[1] == 0 && a[2] == 1 && a[3] == 6) {
		v.push_back({1, 5});
		v.push_back({1, 3});
		v.push_back({1, 7});
		v.push_back({7, 4});
		v.push_back({3, 6});
		v.push_back({5, 2});
		v.push_back({5, 8});
	}
	else if(a[1]){
//		std::cout << "Y\n";
		if(a[1] == 1 && !a[2]) {
			v.push_back({4, 1});
			v.push_back({1, 6});
			v.push_back({6, 3});
			v.push_back({6, 5});
			v.push_back({5, 8});
			v.push_back({5, 2});
			v.push_back({2, 7});
		}
		else {
			for(int i = 1; i <= a[1]; i++) {
				v.push_back({i, i + 1});
			}
			for(int i = a[1] + 2; i <= a[1] + a[2] + 1; i++) {
				v.push_back({a[1], i});
			}
			int f = 1;
			for(int i = a[1] + a[2] + 2; i <= n; i++) {
				if(f) v.push_back({a[1] - 1, i});
				else v.push_back({a[1], i});
				f ^= 1;
			}
		}
	}
	else {
		std::cout << -1 << '\n';
		return;
	}
	for(auto x: v) {
		std::cout << x.first << ' ' << x.second << '\n';
	}
	for(int i = 1; i <= n; i++) std::cout << i << ' ';
	std::cout << '\n';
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
3
8 0 7 0
8 7 0 0
8 2 2 3
*/
