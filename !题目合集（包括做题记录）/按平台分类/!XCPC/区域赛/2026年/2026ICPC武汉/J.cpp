#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], b[N], cnt[N], f;
std::map<int, int> cnta;
void init() {
	for(int i = 0; i <= n + 5; i++) cnt[i] = 0;
	cnta.clear();
}
void solve() {
	f = true;
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		cnta[a[i]]++;
	}
	for(int i = 1; i <= n; i++) {
		std::cin >> b[i];
		if(b[i] <= n) cnt[b[i]]++;
	}
	std::sort(b + 1, b + n + 1);
	for(int i = n; i >= 1; i--) {
		if(b[i] > n) {
			if(!cnta[b[i]]) {
				std::cout << "NO\n";
				return;
			}
			cnta[b[i]]--;
		}
		else break;
	}
	int pre = 0;
	std::vector<std::pair<int, int>> v;
	for(int i = n; i >= 0; i--) {
		if(cnt[i] >= i) {
			for(int j = i; j >= 0; j--) pre += cnt[j];
			break;
		}
		if(!cnt[i]) continue;
		v.push_back({i - cnt[i], i});
	}
	std::sort(v.begin(), v.end());
	for(int i = 0; i < v.size(); i++) {
		if(v[i].first <= pre) pre += cnt[v[i].second];
		else {
			if(cnta[v[i].second] < cnt[v[i].second]) f = false;
		}
	}
	if(f) std::cout << "YES\n";
	else std::cout << "NO\n";
}
signed main() {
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
