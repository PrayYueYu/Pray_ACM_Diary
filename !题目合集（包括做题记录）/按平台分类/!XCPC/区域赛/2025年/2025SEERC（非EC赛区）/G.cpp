#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n;
struct S {
	int l, r, id;
} s[N];
bool cmp(S x, S y) {
	return x.r < y.r;
}
void solve() {
	std::cin >> n;
	int cnt = 0;
	for(int i = 1; i <= n; i++) {
		int a, b, c;
		std::cin >> a >> b >> c;
		s[++cnt].l = a, s[cnt].r = b, s[cnt].id = i;
		s[++cnt].l = b, s[cnt].r = c, s[cnt].id = i;
	}
	std::sort(s + 1, s + cnt + 1, cmp);
	std::vector<std::pair<std::pair<int, int>, std::pair<int, int>>> v;
	for(int i = 1; i <= cnt; i++) {
		if(!v.size()) {
			v.push_back({{s[i].r - s[i].l, s[i].r}, {1, s[i].id}});
			continue;
		}
		int l = 0, r = v.size() - 1;
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			if(v[mid].first.second > s[i].l) r = mid - 1;
			else l = mid;
		}
		if(v[l].first.second > s[i].l) {
			if(v[v.size() - 1].second.first > 1) continue;
			else {
				if(s[i].r - s[i].l >= v[v.size() - 1].first.first) {
					v.push_back({{s[i].r - s[i].l, s[i].r}, {1, s[i].id}});
				}
			}
			continue;
		}
		int num = v[l].second.first;
		
		if(l && s[i].id == v[l].second.second && (v[l - 1].second.first == num || (v[l - 1].second.first == num - 1 && v[l - 1].first.first > v[l].first.first))) l--;	
		num = v[l].second.first;
		std::cout << s[i].l << ' ' << s[i].r << ' ' << l << '\n';	
		for(auto x: v) {
			std::cout << x.first.first << ' ' << x.first.second << ' ' << x.second.first << ' ' << x.second.second << '\n';
		}
		std::cout << '\n';
		int id = v[l].second.second;
		if(id != s[i].id) num++;
		if(num > v[v.size() - 1].second.first) {
			v.push_back({{v[l].first.first + s[i].r - s[i].l, s[i].r}, {num, s[i].id}});
		}
		else if(num == v[v.size() - 1].second.first && v[l].first.first + s[i].r - s[i].l >= v[v.size() - 1].first.first) {
			v.push_back({{v[l].first.first + s[i].r - s[i].l, s[i].r}, {num, s[i].id}});
		}
	}
	int ans = -1;
	for(auto x: v) {
		if(x.second.first == n) ans = std::max(ans, x.first.first);
	}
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
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
