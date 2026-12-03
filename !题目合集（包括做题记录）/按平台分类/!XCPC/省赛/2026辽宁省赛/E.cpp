#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10;
int maxn, n, a[N], tr[N];
int lowbit(int x) {return x & (-x);}
int query(int x) {
	int ans = 0;
	while(x) {
		ans += tr[x];
		x -= lowbit(x);
	}
	return ans;
}
void add(int x, int y) {
	while(x <= maxn) {
		tr[x] += y;
		x += lowbit(x);
	}
}
void solve() {
	std::vector<int> v;
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		a[i] += i;
		v.push_back(a[i]);
	}
	std::sort(v.begin(), v.end());
	v.erase(std::unique(v.begin(), v.end()), v.end());
	maxn = (int)v.size();
	for(int i = 1; i <= n; i++) {
		a[i] = (std::lower_bound(v.begin(), v.end(), a[i]) - v.begin()) + 1;
	}
	int sum = 0;
	for(int i = 1;  i <= n; i++) {
		add(a[i], 1);
		sum += i - query(a[i]);
	}
	if(sum & 1) std::cout << "Shion\n";
	else std::cout << "Kanon\n";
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
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
