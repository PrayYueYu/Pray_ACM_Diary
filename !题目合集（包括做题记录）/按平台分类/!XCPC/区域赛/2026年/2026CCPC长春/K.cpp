#include<bits/stdc++.h>
#define re register
const int N = 5e5 + 10, mod = 998244353;
int n, op[N], x[N], m, q, cnt1, cnt2, r[N];
std::map<int, int> mp;
int trx[N], ans[N];
std::vector<int> v[N];
std::priority_queue<std::pair<int, int>> q1, q2;
inline int lowbit(int x) {
	return x & (-x);
}
inline void add(int x, int y) {
	while(x <= m + 1) {
		trx[x] += y;
		x += lowbit(x);
	}
}
inline int ask(int x) {
	int ans = 0;
	while(x) {
		ans += trx[x];
		x -= lowbit(x);
	}
	return ans;
}
struct S {
	int l, r, id, x;
} s[N], a[N], b[N];
bool cmp(S x, S y) {
	return x.r < y.r;
}
void solve() {
	std::cin >> n >> m >> q;
	int cnt = 0;
	for(re int i = 1; i <= m; i++) {
		std::cin >> op[i] >> x[i];
		if(op[i] == 0) {
			a[++cnt1].x = x[i];
			a[cnt1].id = i;
		}
		else {
			b[++cnt2].x = x[i];
			b[cnt2].id = i;
		}
		r[i] = m + 1;
	}
	std::stack<int> st;
	for(int i = cnt1; i >= 1; i--) {
	    while(!st.empty() && a[st.top()].x < a[i].x) {
	        st.pop();
	    }
	    if(!st.empty()) r[a[i].id] = a[st.top()].id;
	    st.push(i);
	}
	while(!st.empty()) st.pop();
	for(int i = cnt2; i >= 1; i--) {
	    while(!st.empty() && b[st.top()].x > b[i].x) {
	        st.pop();
	    }
	    if(!st.empty()) r[b[i].id] = b[st.top()].id;
	    st.push(i);
	}
	
	int now = 0;
	
	for(int i = 1; i <= m; i++) {
		while(true) {
			if(now >= i) break;
			now++;
			if(!op[now]) q1.push({x[now], now});
			else q2.push({-x[now], now});
		}
		while(!q1.empty()) {
			int id = q1.top().second;
			if(id <= i) q1.pop();
			else break;
		}
		while(!q2.empty()) {
			int id = q2.top().second;
			if(id <= i) q2.pop();
			else break;
		}
		int f = 0;
		while(true) {
			if(!q1.empty() && !q2.empty()) {
				int x1 = q1.top().first;
				int x2 = -q2.top().first;
				if(x1 >= x2 - 1) {
					f = 1;
					break;
				}
			}
			if(!q1.empty()) {
				if(q1.top().first == n) {
					f = 2;
					break;
				}
			}
			if(!q2.empty()) {
				if(-q2.top().first == 1) {
					f = 3;
					break;
				}
			}
			if(now == m) break;
			now++;
			if(!op[now]) q1.push({x[now], now});
			else q2.push({-x[now], now});
		}
		if(!f) {
			v[r[i]].push_back(i);
			continue;
		}
		int id1 = 0, id2 = 0;
		if(f == 1) id1 = q1.top().second, id2 = q2.top().second;
		if(f == 2) id1 = q1.top().second;
		if(f == 3) id2 = q2.top().second;
		r[i] = std::min(r[i], std::max(id1, id2));
		v[r[i]].push_back(i);
	}
	for(re int i = 1; i <= q; i++) {
		std::cin >> s[i].l >> s[i].r;
		s[i].id = i;
	}
	
	std::sort(s + 1, s + q + 1, cmp);
	int nowr = 0;
	cnt = 0;
	for(re int i = 1; i <= q; i++) {
		while(true) {
			if(nowr == s[i].r) break;
			nowr++;
			for(re auto x: v[nowr]) {
				add(x, 1);
				cnt++;
			}
		}
		ans[s[i].id] = s[i].r - s[i].l + 1 - (cnt - ask(s[i].l - 1));
	}
	for(re int i = 1; i <= q; i++) {
		std::cout << ans[i] << '\n';
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
