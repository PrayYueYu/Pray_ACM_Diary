#include<bits/stdc++.h>
#define int long long
const int N = 2e5 + 10, mod = 998244353, INF = 1e18;
int n, f[N][20], g[N][20], a[N];
std::stack<int> st;
void solve() {
	std::cin >> n;
	for(int i = 1; i <= n; i++) {
		std::cin >> a[i];
	}
	f[n][0] = g[n][0] = n + 1;
	st.push(n);
	for(int i = n - 1; i >= 1; i--) {
	    while(!st.empty() && a[st.top()] >= a[i]) {
	        st.pop();
	    }
	    if(!st.empty()) g[i][0] = st.top();
	    else g[i][0] = n + 1;
	    st.push(i);
	}
	
	while(!st.empty()) st.pop();
	st.push(n);
	for(int i = n - 1; i >= 1; i--) {
	    while(!st.empty() && a[st.top()] <= a[i]) {
	        st.pop();
	    }
	    
	    if(!st.empty()) f[i][0] = st.top();
	    else f[i][0] = n + 1;
	    st.push(i);
	}
	for(int j = 0; j <= 19; j++) {
		f[n + 1][j] = g[n + 1][j] = n + 1;
	}
	for(int j = 1; j <= 19; j++) {
		for(int i = 1; i <= n; i++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
			g[i][j] = g[g[i][j - 1]][j - 1];
		}
	}
	
	
	int ans = 1;
	for(int i = 1; i < n; i++) {
		ans++;
		if(a[i + 1] > a[i]) {
			int l = 0, r = n;
			while(l < r) {
				int mid = (l + r + 1) >> 1;
				int nex = i;
				for(int j = 19; j >= 0; j--) {
					if(mid >> j & 1) {
						nex = f[nex][j];
						if(nex > n) break;
					}
				}
				if(nex >= g[i][0]) r = mid - 1;
				else l = mid;
			}
			ans += l;
		}
		else {
			int l = 0, r = n;
			while(l < r) {
				int mid = (l + r + 1) >> 1;
				int nex = i;
				for(int j = 19; j >= 0; j--) {
					if(mid >> j & 1) {
						nex = g[nex][j];
						if(nex > n) break;
					}
				}
				if(nex >= f[i][0]) r = mid - 1;
				else l = mid;
			}
			ans += l;			
		}
	}
	std::cout << ans;
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	int T = 1; 
//	std::cin >> T;
	while(T--) {
		solve();
//		init();
	}
	return 0;
}
/*
----------------------
	Writer: ÔÂö§Þ±‹¬ | 
----------------------
4
2 3 1 4
ans = 7
*/
