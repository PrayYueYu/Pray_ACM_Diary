#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], las[N], nex[N];
struct S {
	int a, b, c;
};
std::vector<S> ans;
void solve() {
	std::cin >> n;
	std::priority_queue<std::pair<int, int>> q;
	ans.clear();
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		las[i] = i - 1;
		nex[i] = i + 1;
		if(i == 1) las[i] = n;
		if(i == n) nex[i] = 1;
		q.push({-a[i], i});
	}
	int ansx = 0, cnt = 0;
	while(!q.empty()) {
		int x = -q.top().first;
		int id = q.top().second;
		q.pop();
		ansx += x;
		cnt++;
		int t1 = las[id], t2 = nex[id];
		las[t2] = t1;
		nex[t1] = t2;
		ans.push_back({id, las[id], nex[id]});
		if(cnt == n - 2) break;
	}
	std::cout << ansx << '\n';
	for(auto t: ans) {
		std::cout << t.a << ' ' << t.b << ' ' << t.c << '\n';
	}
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
