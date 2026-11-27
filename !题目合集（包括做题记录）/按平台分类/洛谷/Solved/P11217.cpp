#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int tr[N][2], n, a[N], ans[N], q, H;
int lowbit(int x) {
	return x & (-x);
}
int queryx(int x) {
	int ans1 = 0, ans2 = 0, t = x + 1;
	while(x) {
		ans1 += tr[x][0];
        ans2 += tr[x][1];
		x -= lowbit(x);
	}
	return t * ans1 - ans2;
}
void addx(int x, int y1, int y2) {
	while(x <= n) {
		tr[x][0] += y1;
        tr[x][1] += y2;
		x += lowbit(x);
	}
}
void add(int l, int r, int x) {//分别对两个tr单点修改
	addx(l, x, x * l);
    addx(r + 1, -x, -x * (r + 1));
}
int query(int l, int r) {//区间查询
	return queryx(r) - queryx(l - 1);
}
int calc(int w, int k) {
    int mul = 1ll << (w - 1);

    int idx = 0;
    int b0 = 0, b1 = 0;

    int mask = 1ll << (std::__lg(n)); // 树状数组下标值域

    for (; mask; mask >>= 1) {
        int nxt = idx + mask;
        if (nxt > n) continue;

        int nb0 = b0 + tr[nxt][0];
        int nb1 = b1 + tr[nxt][1];

        // query(1, nxt)
        int S = (nxt + 1) * nb0 - nb1;

        if (S * mul < k) {
            idx = nxt;
            b0 = nb0;
            b1 = nb1;
        }
    }
    return idx;
}
void solve() {
	int sum = 0;
	std::cin >> n >> q >> H;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
		add(i, i, a[i]);
		sum += a[i]; 
	}
	for(int i = 1; i <= q; i++) {
		int l, r, d;
		std::cin >> l >> r >> d;
		add(l, r, d);
		sum += (r - l + 1) * d;
		double t = ((double)H / sum) + 1.0;
		t = std::log2(t) + 1;
		int w = t; w = std::max(0ll, w);
		if(((1ll << (w - 1)) - 1) * sum >= H) w--;
		int ans = (w - 1) * n + calc(w, H - ((1ll << (w - 1)) - 1) * sum);
		std::cout << ans << '\n';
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
	Writer: 月雩薇嫭 | 
----------------------
test:
*/
