#include<bits/stdc++.h>
#define int long long
const int N = 3e5 + 10;
const double pi = acos(-1.0);
int f[N], Max = 1, cnt;
int Nx, ans[N];
std::string s;
std::complex<double> a[N], b[N];
void init() {
	for(int i = 0; i < Max; i++) {
		a[i].real(0);
		b[i].real(0);
		a[i].imag(0);
		b[i].imag(0);
	}
}
void FFT(std::complex<double> *a, int type) {
	for (int i = 0; i < Max; i++) {
        if(i < f[i]) swap(a[i], a[f[i]]);
    }
    for(int mid = 1; mid < Max; mid <<= 1) { 
    	double wx = pi / (double)mid;
    	std::complex<double> W(cos(wx), type * sin(wx));
    	int len = mid << 1;
    	for(int j = 0; j < Max; j += len) {
    		std::complex<double> w(1, 0);
    		for(int k = 0; k < mid; k++, w = w * W) {
    			std::complex<double> u = a[j + k];
    			std::complex<double> v = w * a[j + k + mid];
    			a[j + k] = u + v;
    			a[j + k + mid] = u - v;
			}
		}
	}
}
void solve() {
	std::cin >> Nx >> s;
	s = " " + s;
	for(int i = 'a'; i <= 'z'; i++) {
		init();
		int now = 0;
		for(int j = Nx; j >= 1; j--) {
			if(s[j] == i) now++;
			a[j - 1] = now;
			if(j < Nx) b[j] = (s[Nx - j] == i);
		}
		b[0] = (s[Nx] == i);
		if(!now) continue;
		Max = 1, cnt = 0;
		while(Max <= (Nx - 1) * 2) Max <<= 1, cnt++;
		for(int j = 0; j < Max; j++)
			f[j] = (f[j >> 1] >> 1) | ((j & 1) << (cnt - 1));
		FFT(a, 1); 
		FFT(b, 1);
		for(int j = 0; j < Max; j++) a[j] = a[j] * b[j];
		FFT(a, -1);
		for(int j = 1; j <= Nx; j++) {
			int t = (int)(a[Nx - j].real() / Max + 0.5);
			ans[j] += t;
		}
	}
	for(int i = 1; i <= Nx; i++) std::cout << ans[i] << '\n';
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
