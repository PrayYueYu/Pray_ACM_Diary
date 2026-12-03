#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, a[N], d, f = true;
std::queue<int> q;
std::map<int, int> vis;
std::set<int> s[3];
void init() {
	f = true;
	s[0].clear();
	s[1].clear();
	s[2].clear();
	vis.clear();
}
bool check(int co, int l, int r) {
	if(!s[co].size()) return false;
	auto it = s[co].lower_bound(l);
	if(it == s[co].end()) return false;
	int t = (*it);
	if(t >= l && t <= r) return true;
	return false;
}
void update(int co, int l, int r, int tt) {
	if(!s[0].size()) return;
	auto it1 = s[0].lower_bound(l);
	if(it1 == s[0].end()) return;
	auto it2 = s[0].upper_bound(r);
	std::vector<int> v;
	for(auto it = it1; it != it2; it++) {
		int t = (*it);
		s[co].insert(t);
		vis[t] = co;
		q.push(t);
		v.push_back(t);
	}
	for(auto x: v) s[0].erase(x);
}
void bfs(int sx) {
	while(!q.empty()) q.pop();
	vis[sx] = 1;
	q.push(sx);
	s[0].erase(sx);
	while(!q.empty()) {
		int x = q.front();
		q.pop();
		int c1 = vis[x], c2 = 2;
		if(c1 == 2) c2 = 1;
		if(check(c1, x - 2 * d + 1, x - d) || check(c1, x + d, x + 2 * d - 1)) {
			f = false;
			return;
		}
		update(c2, x - 2 * d + 1, x - d, x);
		update(c2, x + d, x + 2 * d - 1, x);
	}
}
void solve() {
	std::cin >> n >> d;
	for(int i = 1; i <= n; i++) std::cin >> a[i];	
	for(int i = 1; i <= n; i++) {s[0].insert(a[i]);}
	f = false;
	for(int i = 2; i <= n; i++) {
		if(check(0, a[i] - 2 * d + 1, a[i] - d)) {
			f = true;
			break;
		}
	}
	if(!f) {
		std::cout << 1 << '\n';
		return;
	}
	f = true;

	for(int i = 1; i <= n; i++) {
		if(!vis[a[i]]) bfs(a[i]);
		if(!f) break;
	}
	if(f) std::cout << 2 << '\n';
	else std::cout << 3 << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1;
	std::cin >> T;
	while(T--) {
		solve();
		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
