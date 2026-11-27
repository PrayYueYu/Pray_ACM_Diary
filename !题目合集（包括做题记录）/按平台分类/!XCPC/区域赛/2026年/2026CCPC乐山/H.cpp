#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, s, sum[N], a[N];
int l[N], r[N];
std::string sx;
void pre() {
	int val = 0;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		sum[i] = sum[i - 1] + a[i];
	}
	for(int d = n; d >= 1; d--) {
		for(int i = 1; i <= n; i++) {
			if(i + d - 1 > n) break;
			l[++val] = i, r[val] = i + d - 1;
			if(val >= n) break;
		}
	}
}
void solve() {
	if(sx == "cat") {
		std::cin >> n >> m;
		pre();
		std::set<std::pair<int, int>> ans;
		std::map<std::pair<int, int>, bool> mp;
		int now = 1, cnt = 0, sumx = 0;
		while(true) {
			if(cnt + r[now] - l[now] + 1 >= m) {
				int rx = l[now] + m - cnt - 1;
				sumx += sum[rx] - sum[l[now] - 1];
				ans.insert({l[now], rx});
				break;
			}
			sumx += sum[r[now]] - sum[l[now] - 1];
			cnt += r[now] - l[now] + 1;
			ans.insert({l[now], r[now]});
			now++;
		}
		int sz = ans.size(), f = false;
		if(ans.size() >= 2) {
			for(auto t: ans) {
				int x = t.first, y = t.second;
				if(x == 1 && y == n) continue;
				mp[{x, y}] = true;
			}
		}
		now = 1;
		while(true) {
			if(sz == n||now>=n) break;
			
			if(mp[{now, now}]) {
				if(mp[{now+2,n}]){
					now+=2;
					continue;
				}
			
				auto it = ans.find({now, n});
				ans.erase(it);
				ans.insert({now, now + 1});
				ans.insert({now + 2, n});
				sz++;
				now += 2;
				continue;
			}
			if(mp[{now + 1, n}]) {
				now++;
				continue;
			}
			auto it = ans.find({now, n});
			ans.erase(it);
			ans.insert({now, now});
			ans.insert({now + 1, n});
			now++; sz++;
		}
		for(auto t: ans) {
			int x = t.first, y = t.second;
			std::cout << x << ' ' << y << '\n';
		}
		std::cout.flush();
		return;
	}
	std::cin >> n >> s;
	pre();
	int now = 1, ans = 0, sumx = 0;
	while(true) {
		if(sumx + sum[r[now]] - sum[l[now] - 1] >= s) {
			for(int i = r[now]; i >= l[now]; i--) {
				if(sumx + sum[i] - sum[l[now] - 1] == s) {
					ans += i - l[now] + 1;
					break;
				}
			}
			break;
		}
		ans += r[now] - l[now] + 1;
		sumx += sum[r[now]] - sum[l[now] - 1];
		now++;
	}
	std::cout << ans << '\n';
	std::cout.flush();
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T = 1;
	std::cin >> sx >> T;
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
