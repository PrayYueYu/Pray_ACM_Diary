#include<bits/stdc++.h>
#define int long long
const int N = 3e6 + 10, INF = 1e18;
int n, C, mod, num;
int ans[N];
int in[N], out[N], tm;
struct Trie {
	int son[26], cnt, fail, d, failx, F;
} tr[N];
void build(std::string s) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';//注意这里减的是'a'
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
		tr[u].d = i + 1;
		tr[u].cnt++;
		tr[u].F = s[0] - 'a';
	}
}
std::string s[N];
bool query(int u, int v) {
	if(!u || !v) return false;    
	if(in[u] <= in[v] && out[u] >= out[v]) return true;
    return false;
}
void dfs(int u) {
	in[u] = ++tm;
	for(int i = 0; i <= 25; i++) {
		if(!tr[u].son[i]) continue;
		dfs(tr[u].son[i]);
	}
	out[u] = ++tm;
}
void getfailx() {
	std::queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				int now = u;
				while(true) {
					if(!tr[now].failx) break;
					if(tr[tr[now].failx].son[i] && query(tr[tr[now].failx].son[i], tr[u].son[i])) break;
					now = tr[now].failx;
				}
				if(query(tr[tr[now].failx].son[i], tr[u].son[i])) {
					tr[tr[u].son[i]].failx = tr[tr[now].failx].son[i];
				}
				else {
					if(tr[u].F == i) tr[tr[u].son[i]].failx = tr[0].son[i];
				}
			}
		}
	}
}
void getfail() {
	std::queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void solve() {
	int maxn = -1;
	std::cin >> n >> C >> mod;
	for(int i = 1; i <= n; i++) {
		std::cin >> s[i];
		build(s[i]);
		int sz = s[i].size();
		maxn = std::max(maxn, sz);
	}
	dfs(0);
	getfailx(); 
	getfail();
	for(int i = 1; i <= n; i++) {
		int u = 0;
		for(int j = 0; j < s[i].size(); j++) {
			u = tr[u].son[s[i][j] - 'a'];
		}
		int las = 0;
		for(int j = u; j; j = tr[j].fail) {
			ans[tr[j].d] += tr[j].cnt;
			ans[tr[j].d] %= mod;
			int nexu = tr[j].failx;
			ans[tr[nexu].d] -= tr[j].cnt;
			ans[tr[nexu].d] = (ans[tr[nexu].d] % mod + mod) % mod;
		}
	}
	int ANS = 0, nowC = C, sum = 0;
	for(int i = 1; i <= maxn; i++) {
		ANS = (ANS + nowC * ans[i] % mod) % mod;
		nowC = nowC * C % mod;
		sum += ans[i];
	}
	ANS = (ANS + (n * n - sum) % mod + mod) % mod;
	std::cout << ANS;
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
	Writer: 月雩薇嫭 | 
----------------------
*/
