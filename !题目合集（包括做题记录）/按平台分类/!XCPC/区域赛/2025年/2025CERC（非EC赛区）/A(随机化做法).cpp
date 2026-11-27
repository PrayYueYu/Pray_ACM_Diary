#include<bits/stdc++.h>
#define int long long
const int N = 2e3 + 10, mod = 998244353, INF = 1e18;
int n, fa[N], a[N], anscnt, vis[N], b[N], visa[N];
std::vector<int> ans[N];
int RandLL(int L, int R) {
    static thread_local std::mt19937_64 rng{
        (std::uint64_t)std::chrono::steady_clock::now().time_since_epoch().count()
        ^ (std::uint64_t)std::random_device{}()
        ^ (std::uint64_t)std::hash<std::thread::id>{}(std::this_thread::get_id())
    };
    static thread_local std::uniform_int_distribution<long long> dist;
    return dist(rng, decltype(dist)::param_type(L, R));
}
int add(int f, int x) {
	int s = 0;
	if(f == 1) {
		std::cout << "+ " << x << '\n';
		std::cout.flush();
		std::cin >> s;
		return s;
	}
	std::cout << "-" << '\n';
	std::cout.flush();
	std::cin >> s;
	return s;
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
}
void New(int cnt) {
	for(int i = 1; i <= cnt; i++) visa[i] = false;
	for(int i = 1; i <= cnt; i++) {
		while(true) {
			int t = RandLL(1, cnt);
			if(visa[t]) continue;
			a[i] = b[t];
			visa[t] = true;
			break;
		}
	}
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) fa[i] = i;
	int re = n;
	while(re > 1) {
		std::vector<int> v;
		std::queue<int> q;
		int cnt = 0;
		for(int i = 1; i <= n; i++) {
			if(vis[i]) continue;
			b[++cnt] = i;
		}
		New(cnt);
		for(int i = 1; i <= cnt; i++) v.push_back(a[i]);
		
		int id1 = 0, id2 = 0;
		for(auto x: v) {
			int t = add(1, x);
			q.push(x);
			if(t == q.size()) continue;
			id1 = x; break;
		}
		if(!id1) break;
		while(!q.empty()) {
			int x = q.front();
			q.pop();
			int t = add(2, x);
			if(q.size() == t && !id2) id2 = x;
		}
//		std::cout << "| " << a[id1] << ' ' << a[id2] << " |\n";
		merge(id1, id2);
		vis[id1] = true;
		re--;
	}
	for(int i = 1; i <= n; i++) {
		int fai = getfa(i);
		ans[fai].push_back(i);
	}
	for(int i = 1; i <= n; i++) {
		if(fa[i] == i) anscnt++;
	}
	std::cout << "! " << anscnt << '\n';
	for(int i = 1; i <= n; i++) {
		int fai = getfa(i);
		if(fai == i) {
			std::cout << ans[i].size() << ' ';
			for(auto x: ans[i]) std::cout << x << ' ';
			std::cout << '\n';
		}
	}
	std::cout.flush();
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
