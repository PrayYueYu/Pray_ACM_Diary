#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
std::set<std::pair<std::set<int>, int>> s;
std::vector<int> v;
int n, a[N];
std::string nowx;
std::map<std::string, int> mp;
int query(std::string now) {
	std::cout << "? " << now << '\n';
	std::cout.flush();
	int ans = 0; std::cin >> ans;
	return ans;
}
int ask(int l, int r, int t) {
	std::string now = "";
	for(int i = 0; i < n; i++) now += "0";
	int cnt = 0;
	for(auto it = s.begin(); ; it++) {
		if(it == s.end()) break;
		cnt++;
		if(l <= cnt && cnt <= r) {
			for(auto x: ((*it).first)) {
				now[x - 1] = '1';
			}
		}
	}
	now[t - 1] = '1';
	return query(now);
}
int calc(int l, int r) {
	int cnt = 0, ans = 0;
	for(auto it = s.begin(); ; it++) {
		if(it == s.end()) break;
		cnt++;
		if(l <= cnt && cnt <= r) ans += (*it).second;
	}
	return ans;
}
void dfs(int l, int r, int t) {
	if(l > r) return;
	int mid = (l + r) >> 1;
	int cnt = ask(l, mid, t);
	if(cnt != a[t] + calc(l, mid)) {
		if(l == r) {
			v.push_back(l);
			return;
		}
		dfs(l, mid, t);
	}
	if(mid + 1 > r) return;
	cnt = ask(mid + 1, r, t);
	if(cnt != a[t] + calc(mid + 1, r)) dfs(mid + 1, r, t);
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::string now = "";
		for(int j = 1; j <= n; j++) {
			if(i != j) now += "0";
			else now += "1";
		}
		a[i] = query(now);
	}
	std::set<int> sx; sx.insert(1);
	s.insert({sx, a[1]});
	for(int i = 2; i <= n; i++) {
		v.clear(); sx.clear();
		nowx.clear();
		for(int j = 0; j < n; j++) nowx += '0';
		nowx[i - 1] = '1';
		dfs(1, s.size(), i);
		sx.insert(i);
		
		for(int j = v.size() - 1; j >= 0; j--) {
			int cnt = 0;
			for(auto it = s.begin(); ; it++) {
				if(it == s.end()) break;
				cnt++;
				if(cnt == v[j]) {
					for(auto x: (*it).first) {
						sx.insert(x);
						nowx[x - 1] = '1';
					}
					s.erase(it);
					break;
				}
			}
		}
		s.insert({sx, query(nowx)});
	}
	if(s.size() != 1) std::cout << "! 0\n";
	else std::cout << "! 1\n";
	std::cout.flush();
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
