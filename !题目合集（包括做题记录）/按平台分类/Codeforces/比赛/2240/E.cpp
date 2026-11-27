#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, tr[N], ans[N];
std::vector<std::pair<int, int>> v;
void init() {
	for(int i = 0; i <= n + 2; i++) {
		ans[i] = tr[i] = 0;
	}
	v.clear();
}
int lowbit(int x) {return x & (-x);}
int kth(int k) {
    int pos = 0;
    int mask = 1ll << (std::__lg(n));
    for (; mask; mask >>= 1) {
        int nxt = pos + mask;
        if (nxt <= n && tr[nxt] < k) {
            pos = nxt;
            k -= tr[nxt];
        }
    }
    return pos + 1;
}
int query(int x) {
	int ans = 0;
	while(x) {
		ans += tr[x];
		x -= lowbit(x);
	}
	return ans;
}
void add(int x, int y) {
	while(x <= n) {
		tr[x] += y;
		x += lowbit(x);
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		char c; int x;
		std::cin >> c >> x;
		add(i, 1);
		if(c == 'p') {
			ans[i] = x;
			continue;
		}
		else v.push_back({i, i * (i - 1) / 2 - x});
	}
	if(v.size()) {
		for(int i = v[v.size() - 1].first + 1; i <= n; i++) {
			add(ans[i], -1);
		}
		for(int i = v.size() - 1; i >= 0; i--) {
			if(!i) {
				for(int j = v[i].first - 1; j >= 1; j--) add(ans[j], -1);
				ans[v[i].first] = kth(1);
			}
			else {
				int now = 0;
				for(int j = v[i].first - 1; j >= v[i - 1].first + 1; j--) {
					now += query(ans[j] - 1);
					add(ans[j], -1);
				}
				for(int j = v[i].first - 1; j >= v[i - 1].first + 1; j--) {
					add(ans[j], 2);
				}
				int t = v[i].second - v[i - 1].second - now + v[i].first - v[i - 1].first - 1;
				ans[v[i].first] = kth(t + 1);
				add(ans[v[i].first], -1);
				for(int j = v[i].first - 1; j >= v[i - 1].first + 1; j--) {
					add(ans[j], -2);
				}
			}
		}
	}
	for(int i = 1; i <= n; i++) std::cout << ans[i] << ' ';
	std::cout << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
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
