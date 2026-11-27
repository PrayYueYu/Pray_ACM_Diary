#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, x[N], y[N], cnt1, cnt0;
struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        int h1 = (y > 0 || (y == 0 && x > 0)) ? 0 : 1;
        int h2 = (other.y > 0 || (other.y == 0 && other.x > 0)) ? 0 : 1;
        if (h1 != h2) return h1 < h2;
        long long c = x * other.y - y * other.x;
        if (c != 0) return c > 0; 
        return x * x + y * y < other.x * other.x + other.y * other.y;
    }
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};
std::multiset<Point> ms;
void init() {
	cnt1 = cnt0 = 0;
	ms.clear();
}
int cross(Point a, Point b) {
	return a.x * b.y - a.y * b.x;
}
void update(Point a, Point b, int d) {
	int c = cross(a, b);
	if(c < 0) cnt1 += d;
	if(c != 0) cnt0 += d;
}
bool check() {
	if(cnt0 >= 1 && cnt1 == 0) return true;
	return false;
}
void insert(int t) {
	auto it = ms.insert({x[t], y[t]});
	auto las = it, nex = it;
	nex++;
	if(nex == ms.end()) nex = ms.begin();
	if(las == ms.begin()) las = ms.end();
	las--;
	
	if(ms.size() == 1);
	else if(ms.size() == 2) {
		update(*it, *las, 1);
		update(*las, *it, 1);
	}
	else {
		update(*it, *nex, 1);
		update(*las, *it, 1);
		update(*las, *nex, -1);
	}
}
void erase(int t) {
	auto it = ms.find({x[t], y[t]});
	auto las = it, nex = it;
	nex++;
	if(nex == ms.end()) nex = ms.begin();
	if(las == ms.begin()) las = ms.end();
	las--;
	
	if(ms.size() == 1);
	else if(ms.size() == 2) {
		update(*it, *las, -1);
		update(*las, *it, -1);
	}
	else {
		update(*it, *nex, -1);
		update(*las, *it, -1);
		update(*las, *nex, 1);
	}
	ms.erase(it);
}
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> x[i] >> y[i];
	}
	int now = 0, ans = INF;
	for(int i = 1; i <= n; i++) {
		while(true) {
			if(now == n) break;
			if(!check()) {
				now++;
				insert(now);
			}
			else break;
		}
		if(check()) ans = std::min(now - i + 1, ans);
		erase(i);
	}
	if(ans == INF) std::cout << -1 << '\n';
	else std::cout << ans << '\n';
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
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
test:
*/
