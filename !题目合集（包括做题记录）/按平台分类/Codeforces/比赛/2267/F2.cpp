#include<bits/stdc++.h>
#define int long long
const int N = 3e6 + 10, mod = 998244353, INF = 1e18;
int maxn[120], minn[120], n, q, a[N], num, cnt[N], p2[40];
void init() {
	for(int i = 0; i <= 65; i++) {
		maxn[i] = 0;
		minn[i] = INF;
	}
}
struct Trie {
	int son[2], cnt;
} tr[N];

void build(int x) {
	int u = 0;
	for(int i = 29; i >= 0; i--) {
		int v = (x >> i & 1);
		if(!tr[u].son[v]) tr[u].son[v] = ++num;
		u = tr[u].son[v];
		tr[u].cnt++;
	}
}
int getkth(int x, int k) {
	x = a[x];
	int u = 0, now = 0, ans = 0;
	for(int i = 29; i >= 0; i--) {
		int t = (x >> i & 1);
		if(t) {
			if(tr[tr[u].son[1]].cnt + now >= k) {
				u = tr[u].son[1];
				ans += p2[i];
			}
			else {
				now += tr[tr[u].son[1]].cnt;
				u = tr[u].son[0];
				
			}
		}
		else {
			if(tr[tr[u].son[0]].cnt + now >= k) {
				u = tr[u].son[0];
			}
			else {
				now += tr[tr[u].son[0]].cnt;
				u = tr[u].son[1];
				ans += p2[i];
				
			}
		}
	}
	return ans;
}
void solve() {
	std::cin >> n >> q;
	init();
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		maxn[0] = std::max(maxn[0], a[i]);
		minn[0] = std::min(minn[0], a[i]);
	}
	int maxT = 35;
	if(n == 5) maxT = 65;
	for(int i = 1; i <= maxT; i++) {
		std::priority_queue<std::pair<int, int>> q;
		std::vector<int> v;
		for(int j = 0; j <= num; j++) {
			tr[j].son[0] = tr[j].son[1] = 0;
			tr[j].cnt = 0;
		} num = 0;
		for(int j = 1; j <= n; j++) build(a[j]);
		for(int j = 1; j <= n; j++) {
			cnt[j] = 1;
			int t = getkth(j, cnt[j]); t = (t ^ a[j]);
			q.push({-t, j});
		}
		
		for(int j = 1; j <= 3 * n; j++) {
			int x = -q.top().first;
			int id = q.top().second;
			q.pop();
			v.push_back(x);
			cnt[id]++;
			if(cnt[id] > n) continue;
			int t = getkth(id, cnt[id]); t = (t ^ a[id]);
			q.push({-t, id});
		}
		int t = 0;
		for(int j = n; j < 3 * n; j++) {
			if(j & 1) a[++t] = v[j];
		}
		maxn[i] = a[n];
		minn[i] = a[1];
	}
	for(int i = 1; i <= q; i++) {
		int x; std::cin >> x;
		x = std::min(maxT, x);
		std::cout << maxn[x] - minn[x] << '\n';
	}
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	p2[0] = 1;
	for(int i = 1; i <= 29; i++) p2[i] = p2[i - 1] * 2ll;
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
*/
