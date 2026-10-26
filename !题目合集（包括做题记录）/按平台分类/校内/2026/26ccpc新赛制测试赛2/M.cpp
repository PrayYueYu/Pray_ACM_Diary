#include<bits/stdc++.h>
#define int long long
const int N = 2e4 + 10, mod = 998244353;
int b[22], cnt, p[22], a[N], p2[N];
void insert(int x) {
	for(int i = 20; i >= 0; i--) {
		int f = (x >> i) & 1;
		if(!f) continue;
		if(!p[i]) {
			p[i] = x;
			return;
		}
		x = x ^ p[i];
	}
}
void rebuild() {
	cnt = 0;
    for(int i = 20; i >= 0; i--) {
        for(int j = i - 1; j >= 0; j--) {
            if((p[i] >> j) & 1) p[i] ^= p[j];
        }
    }
    for(int i = 0; i <= 20; i++) 
		if(p[i]) b[cnt++] = p[i];
}
void init() {
	for(int i = 0; i <= 20; i++) {
		p[i] = 0;
		b[i] = 0;
	}
}
int calc(int k) {
    int lowCnt[22] = {};
    int cnt = 0;
    for (int i = 0; i <= 20; ++i) {
        lowCnt[i] = cnt;
        if(p[i]) cnt++;
    }
    int ans = 0;
    int cur = 0;
    for(int i = 20; i >= 0; i--) {
    	int t1 = k >> i & 1;
    	int t2 = cur >> i & 1;
    	if(p[i]) {
    		if(t1) ans += 1ll << lowCnt[i];
    		if(t1 != t2) cur ^= p[i];
		}
		else {
			if(t2 < t1) {
				ans += 1ll << lowCnt[i];
				return ans;
			}
			if(t2 > t1) return ans;
		}
	}
    return ans;
}
std::set<int> s;
void solve() {
	int q;
	std::cin >> q;
	int id = 0;
	for(int i = 1; i <= q; i++) {
		int op, x;
		std::cin >> op >> x;
		if(op == 1) {
			a[++id] = x;
			s.insert(id);
		}
		if(op == 2) {
			s.erase(x);
		}
		if(op == 3) {
			init();
			for(auto y: s) insert(a[y]);
			rebuild();
			int ans = calc(x);
			ans = ans * p2[s.size() - cnt] % mod;
			std::cout << ans << '\n';
		}
	}	
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	p2[0] = 1;
	for(int i = 1; i <= 5000; i++) p2[i] = p2[i - 1] * 2ll % mod;
	solve();
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Ş±‹¬ | 
----------------------
*/
