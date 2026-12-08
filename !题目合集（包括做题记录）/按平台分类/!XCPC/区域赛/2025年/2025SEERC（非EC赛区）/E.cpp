#include<bits/stdc++.h>
int k;
std::vector<int> ans[2010];
signed main() {
	std::cin >> k;
	std::cout << 2 * k + 1 << '\n';
	for(int i = 1; i <= 2 * k + 1; i++) {
		for(int j = i + 1; j <= 2 * k + 1; j++) {
			if(ans[i].size() >= k) ans[j].push_back(i);
			else ans[i].push_back(j);
		}
	}
	for(int i = 1; i <= 2 * k + 1; i++) {
		for(auto x: ans[i]) std::cout << x << ' ';
		std::cout << '\n';
	}
	return 0;
}
/*
 -------------------
| Writer: ÔÂö§Þ±‹¬ | 
-------------------
test:
*/
