#include<bits/stdc++.h>
#define int __int128
const int N = 4e6 + 10, mod = 998244353, INF = 1e18;
int n, x[N], y[N], a[N];
struct S {
	int r1, r2;
	int f, t;
};
struct T {
	int r1, r2;
};
std::vector<S> v;
std::vector<T> vx, vy;
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
void print(__int128 x) {
    if(x < 0) {
        putchar('-');
        if(x <= -10) print(-(x / 10));
        putchar('0' - x % 10);
        return;
    }
    if(x >= 10) print(x / 10);
    putchar(x % 10 + '0');
}
int check(int c1, int cx1, int c2, int cx2) {
	if(c1 * cx2 == c2 * cx1) return false;
	if(c1 * cx2 > c2 * cx1) return 1;
	return 2;
}
bool cmp(T x, T y) {
	return check(x.r1, x.r2, y.r1, y.r2) == 2;
}

void init() {
	vx.clear();
	vy.clear();
	v.clear();
}
int calc(int x, int y) {
	return x * x + y * y;
}
void add(int x1, int y1, int x2, int y2) {
	int c = x1 * y2 - x2 * y1; c *= c;
	int cx = calc(y1 - y2, x1 - x2);
	int r1 = calc(x1, y1), r2 = calc(x2, y2);
	if(r1 > r2) std::swap(r1, r2);
	double p1 = 0, p2 = 0, p3 = 0;
	double dot1 = (x2 - x1) * (0 - x1) + (y2 - y1) * (0 - y1);
	double dot2 = (x1 - x2) * (0 - x2) + (y1 - y2) * (0 - y2); 
	bool foot_on_segment = (dot1 >= 0 && dot2 >= 0);
	if(!foot_on_segment) {
		v.push_back({r1, 1, 1, 1});
		v.push_back({r2, 1, 2, -1});
		vx.push_back({r1, 1});
		vx.push_back({r2, 1});		
	}
	else {
		v.push_back({c, cx, 1, 1});
		v.push_back({c, cx, 2, -1});
		vx.push_back({c, cx}); 
		v.push_back({c, cx, 2, 1});
		v.push_back({r1, 1, 2, -1});
		vx.push_back({r1, 1});
		v.push_back({c, cx, 2, 1});
		v.push_back({r2, 1, 2, -1});
		vx.push_back({r2, 1});
		
	}
	
}
void solve() {
	n = read();
	for(int i = 1; i <= n; i++) {
		x[i] = read(); y[i] = read();
		int p1 = calc(x[i], y[i]);
		v.push_back({p1, 1, 1, -1});
		v.push_back({p1, 1, 2, 1});
		vx.push_back({p1, 1});
	}

	for(int i = 1; i <= n; i++) {
		int t = i + 1;
		if(t > n) t = 1;
		add(x[i], y[i], x[t], y[t]);
	}
	std::sort(vx.begin(), vx.end(), cmp);
	int lasc = -1, lascx = 1;
	for(auto t: vx) {
		if(!check(t.r1, t.r2, lasc, lascx)) {
			continue;
		}
		lasc = t.r1;
		lascx = t.r2;
		vy.push_back({t.r1, t.r2});
	}
	std::swap(vx, vy);
	for(auto t: v) {
		int l = 0, r = vx.size() - 1;
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			if(check(vx[mid].r1, vx[mid].r2, t.r1, t.r2) == 1) r = mid - 1;
			else l = mid;
		}
		int xx = l + 1;
		xx = xx * 2 - 1;
		if(t.f == 2) xx++;
		a[xx] += t.t;
	}
	int sum = 0, ans = 0;
	for(int i = 1; i <= vx.size() * 2; i++) {
		sum += a[i];
		a[i] = 0;
		ans = std::max(ans, sum);
	}
	print(ans);
	putchar('\n');
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0);
	std::cout.tie(0);
	int T = read();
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
