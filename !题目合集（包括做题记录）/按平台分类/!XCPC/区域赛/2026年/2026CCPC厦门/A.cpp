#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, a[N], b[N], y, to[N];
std::string s;
int nex(int x) {
	if(x == n) return 1;
	return x + 1;
}
int check(int cnt1) {
	for(int i = 1; i <= n; i++) {
		b[i] = a[i];
		if(cnt1 == 1) b[i] = 0;
		to[i] = i;
	}
	int now = 0, sum = 0, id = 1;
	while(true) {
		if(now >= y) break;
		if(!b[id]) {
			if(to[id] == n) {
				sum += std::min(3ll, y - now);
			}
			now += 3;
			id = nex(id);
			continue;
		}
		int ne = nex(id);
		while(true) {
			if(b[ne]) break;
			ne = nex(ne);
		}
		if(to[ne] == n || to[id] == n) {
			sum += std::min(4ll, y - now);
		}
		now += 4;
		std::swap(b[nex(id)], b[ne]);
		std::swap(to[nex(id)], to[ne]);
		id = nex(nex(id));
	}
	return sum;
}
void solve() {
	std::cin >> n >> y >> s;
	int cnt1 = 0;
	for(int i = 0; i < n - 1; i++) {
		if(s[i] == 'E') {
			a[i + 1] = 1;
			cnt1++;
		}
		else a[i + 1] = 0;
	}
	y = std::min(y, 200000ll);
	int sum1 = 0, sum2 = 0;
	a[n] = 0;
	sum1 = check(cnt1);
	a[n] = 1;
	sum2 = check(cnt1 + 1);
	if(sum1 == sum2) {
		std::cout << "Same\n";
		return;
	}
	if(sum1 > sum2) {
		std::cout << "I\n";
		return;
	}
	std::cout << "E\n";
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
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
test:
*/
