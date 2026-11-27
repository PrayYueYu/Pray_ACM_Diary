#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int n, fa[N], anscnt;
std::vector<int> ans[N];
std::queue<int> q;
int add(int x) {
	std::cout << "+ " << x << '\n';
	std::cout.flush();
	q.push(x);
	int sum; std::cin >> sum;
	return sum;
}
int sub() {
	std::cout << "-\n";
	std::cout.flush();
	q.pop();
	int sum; std::cin >> sum;
	return sum;
}
void Clear() {
	while(!q.empty()) sub();
}
int getfa(int x) {
	if(x == fa[x]) return x;
	return fa[x] = getfa(fa[x]);
}
void merge(int x, int y) {
	int fax = getfa(x);
	int fay = getfa(y);
	if(fax == fay) return;
	fa[fax] = fay;
//	std::cout << fa[fax] << ' ' << fa[fay] << '\n';
}
void dfs(std::vector<int>& v1, std::vector<int>& v2) {
//	std::cout << v1.size() << ' ' << v2.size() << '\n';
	if(v1.size() == 0) return;
	if(v2.size() == 1) {
//		std::cout << "Y\n";
		for(auto x: v1) merge(x, v2[0]);
		return;
	}
	int mid = v1.size() / 2, las = 0;
	std::vector<int> v3, v4;
	for(int i = 0; i < mid; i++) {
		las = add(v1[i]);
		v3.push_back(v1[i]);
	}
	for(int i = 0; i < v2.size(); i++) {
		int t = add(v2[i]);
		if(t == las) v4.push_back(v2[i]);
		las = t;
	}
	Clear();
	dfs(v3, v4);
	las = 0;
	v3.clear(); v4.clear();
	for(int i = mid; i < v1.size(); i++) {
		las = add(v1[i]);
		v3.push_back(v1[i]);
	}
	for(int i = 0; i < v2.size(); i++) {
		int t = add(v2[i]);
		if(t == las) v4.push_back(v2[i]);
		las = t;
	}
	Clear();
	dfs(v3, v4);
}
void solve() {
	std::cin >> n;
	std::vector<int> v1, v2;
	int las = 0;
	for(int i = 1; i <= n; i++) {
		fa[i] = i;
		int t = add(i);
		if(las == t) {
			v1.push_back(i); 
			continue;
		}
		las = t;
		v2.push_back(i);
	}
	Clear();
	dfs(v1, v2);
	for(int i = 1; i <= n; i++) {
		int fai = getfa(i);
		if(fai == i) anscnt++;
		ans[fai].push_back(i);
	}
	std::cout << "! " << anscnt << '\n';
	for(int i = 1; i <= n; i++) {
		if(getfa(i) == i) {
			std::cout << ans[i].size();
			for(auto x: ans[i]) std::cout << " " << x;
			std::cout << '\n';
		}
	}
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
