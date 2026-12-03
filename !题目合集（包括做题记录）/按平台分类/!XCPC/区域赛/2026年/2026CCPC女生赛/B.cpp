#include<bits/stdc++.h>
#define int __int128
const int N = 2e6 + 10;
int n, a[N], sum[N];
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
__int128 read() {
	__int128 x = 0, f = 1;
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
long long check(int a, int b, int x, int y) {
	if(a * y < b * x) return 1;
	if(a * y > b * x) return 2;
	return 0;
}
std::pair<int, int> calc1() {
	std::pair<int, int> ans;
	ans.first = 0, ans.second = 1;
	for(int i = 2; i <= n; i++) {
		int l = i, r = n;
		if(a[i] == a[1]) continue;
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			if(a[i] * (mid - i + 2) > sum[mid] - sum[i - 1] + a[1]) l = mid;
			else r = mid - 1;
		}
		if(check(ans.first, ans.second, l - i + 1, l - i + 2) == 1) ans.first = l - i + 1, ans.second = l - i + 2;
	}
	for(int i = 2; i <= n; i++) {
		int l = 1, r = i;
		if(a[i] == a[n]) continue;
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			if(a[mid] * i <= sum[i]) l = mid;
			else r = mid - 1;
		}
		if(check(ans.first, ans.second, i - l, i) == 1) ans.first = i - l, ans.second = i;
	}
	return ans;
}
std::pair<int, int> calc2() {
	std::pair<int, int> ans;
	ans.first = 1, ans.second = 2;
	for(int i = n - 1; i >= 1; i--) {
		int l = 1, r = i;
		while(l < r) {
			int mid = (l + r) >> 1;
			if(a[i] * (i - mid + 2) <= sum[i] - sum[mid - 1] + a[n]) r = mid;
			else l = mid + 1;
		}
		if(check(ans.first, ans.second, 1, i - l + 2) == 2) ans.first = 1, ans.second = i - l + 2;
	}
	for(int i = n - 1; i >= 1; i--) {
		int l = i, r = n;
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			if(a[mid] * (n - i + 1) <= sum[n] - sum[i - 1]) l = mid;
			else r = mid - 1;
		}
		if(check(ans.first, ans.second, n - l, n - i + 1) == 2) ans.first = n - l, ans.second = n - i + 1;
	}
	return ans;
}

void printx(std::pair<int, int> ans) {
	int g = std::__gcd(ans.first, ans.second);
	print(ans.first / g); std::cout << '/';
	print(ans.second / g);
}
void solve() {
	n = read(); 
	for(int i = 1; i <= n; i++) a[i] = read();
	std::sort(a + 1, a + n + 1);
	bool f = false;
	for(int i = 2; i <= n; i++) {
		if(a[i] == a[i - 1]) f = true;
	}
	for(int i = 1; i <= n; i++) sum[i] = sum[i - 1] + a[i];
	std::pair<int, int> ans;
	ans = calc1();
	printx(ans);
	std::cout << ' ';
	ans = calc2();
	if(f) ans.first = 0, ans.second = 1;
	printx(ans); std::cout << '\n';
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1;
	T = read();
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Ş±‹¬ | 
-------------------
test:
*/
