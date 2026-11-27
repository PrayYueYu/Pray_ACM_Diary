#include<bits/stdc++.h>
#define int long long
const int N = 5e5 + 10, mod = 998244353, INF = 1e18;
int a[N], b[N], n, f[N], to[N][22], minna[N][22], minnb[N][22], r[N];
int fac[N], invfac[N];
std::vector<int> v[N];
void init() {
	for(int i = 0; i <= n + 1; i++) {
		v[i].clear();
		r[i] = 0;
	}
}
int ksm(int x, int y) {
	int ans = 1;
	while(y) {
		if(y & 1) ans = ans * x % mod;
		x = x * x % mod;
		y >>= 1;
	}
	return ans;
}
void pre() {
	fac[0] = 1;
	for(int i = 1; i <= N - 10; i++) fac[i] = fac[i - 1] * i % mod;
	invfac[N - 10] = ksm(fac[N - 10], mod - 2);
	for(int i = N - 11; i >= 0; i--) {
		invfac[i] = invfac[i + 1] * (i + 1) % mod;
	}
}
int C(int x, int y) {
	if(y > x) return 0;
	int ans = fac[x] * invfac[y] % mod;
	ans = ans * invfac[x - y] % mod;
	return ans;
}
int calc(std::vector<std::pair<int, int>> &p) {
	int ans = 1, sumL = 0;
	for(auto x: p) {
		sumL += x.second;
		ans = ans * x.first % mod;
	}
	for(auto x: p) {
		ans = ans * C(sumL, x.second) % mod;
		sumL -= x.second;
	}
	return ans;
}
std::pair<int, int> dfs(int u) {
	std::vector<std::pair<int, int>> p;
	int sumL = 0;
	for(auto vx: v[u]) {
		auto x = dfs(vx);
		p.push_back(x);
		sumL += x.second;
	}
	return {calc(p), sumL + 1};
}
void solve() {
	std::cin >> n;
	for(int i = 2; i <= n; i++) std::cin >> f[i];
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		to[i][0] = f[i];
	}
	for(int i = 1; i <= n; i++) {
		std::cin >> b[i];
		minna[i][0] = a[f[i]];
		minnb[i][0] = b[f[i]];
	}
	
	for(int j = 1; j <= 20; j++) {
		for(int i = 1; i <= n; i++) {
			minna[i][j] = std::min(minna[i][j - 1], minna[to[i][j - 1]][j - 1]);
			minnb[i][j] = std::min(minnb[i][j - 1], minnb[to[i][j - 1]][j - 1]);
			to[i][j] = to[to[i][j - 1]][j - 1];
		}
	}
	
	for(int i = 1; i <= n; i++) {
		int nowa = i, nowb = i;
		for(int j = 20; j >= 0; j--) {
			if(minna[nowa][j] >= b[i]) nowa = to[nowa][j];
			if(minnb[nowb][j] >= a[i]) nowb = to[nowb][j];
		}
		nowa = f[nowa];
		nowb = f[nowb];
		if(nowa) {
			v[nowa].push_back(i);
			r[i]++;
		}
		if(nowb) {
			v[nowb].push_back(i);
			r[i]++;
		}
	}
	int ans = 1;
	std::vector<std::pair<int, int>> p;
	for(int i = 1; i <= n; i++) {
		if(!r[i]) {
			auto x = dfs(i);
			p.push_back(x);
		}
	}
	ans = calc(p);
	std::cout << ans << '\n';
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	pre();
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
1
8
1 1 1 2 5 5 3
6 4 3 5 4 3 4 2
9 5 7 7 2 1 1 5
*/
