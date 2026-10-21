#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod1 = 998244353, mod2 = 1000000007, INF = 1e18;
int n, a[N], r[N];
void init() {
	for(int i = 0; i <= 2 * n + 1; i++) r[i] = 0;
}
struct S {
	int a, d, now, st;
	
};
struct cmp {
  bool operator()(const S& x, const S& y) {
		if(x.d == y.d) return x.a > y.a;
		return x.d < y.d;
  }  
};
std::priority_queue<S, std::vector<S>, cmp> q;
void solve() {
	std::cin >> n;
	int minn = INF;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		a[i + n] = a[i];
		minn = std::min(minn, a[i]);
	}
	std::stack<int> st;
	for(int i = 2 * n; i >= 1; i--) {
	    while(!st.empty() && a[st.top()] <= a[i]) {
	        st.pop();
	    }
	    if(!st.empty()) r[i] = st.top();
	    st.push(i);
	    if(i <= n && a[i] == minn && r[i]) q.push({a[r[i]], r[i] - i, i, i});
	}
	int s = 1;
	while(!q.empty()) {
		auto x = q.top();
		s = x.st;
//		std::cout << q.size() << ' ' << x.a << ' ' << x.d << ' ' << x.now << ' ' << x.st << '\n';
		std::vector<std::pair<int, int>> v;
		while(!q.empty()) {
			auto y = q.top(); 
			if(y.a == x.a && y.d == x.d) {
				v.push_back({r[y.now], y.st});
				q.pop();
			}
			else break;
		}
		while(!q.empty()) q.pop();
		for(auto y: v) {
			if(r[y.first]) {
				q.push({a[r[y.first]], r[y.first] - y.first, y.first, y.second});
//				std::cout << y.second << ' ' << q.top().st << '\n';
			}
		}
	}
	
	int maxn = -1;
	for(int i = s; i < s + n; i++) {
		maxn = std::max(maxn, a[i]);
		std::cout << maxn << ' ';
	}
	std::cout << '\n';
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
1
10
2 1 2 2 3 1 2 2 2 1

1
8
1 2 1 5 1 2 2 2

1
8
1 1 1 5 1 1 4 1
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
