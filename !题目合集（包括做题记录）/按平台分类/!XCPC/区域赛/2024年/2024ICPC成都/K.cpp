#include<bits/stdc++.h>
#define int long long
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int num = 1, ne[N], to[N], fi[N], w[N], c[N], n, m;
int s, t, pre[N], dis[N], inq[N], cntx, r[N], a[N], vis[N], h[N], vis_dfs[N], cur[N];
std::vector<int> p;
void add(int u, int v, int val, int cost) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = val;    //正向边剩余流量
	c[num] = cost;   //正向边单位费用
	
	std::swap(u, v);      //记录反向边
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = 0;
	c[num] = -cost;
}

std::unordered_map<int, int> mp;
void addx(int x, int y, int w1, int w2) {
	int fx = false;
	if(!mp[y]) mp[y] = ++cntx;
	int now = 0;
	if(y <= 40000) now = r[y];
	else now = w2 - r[a[x - 1] / y];
	add(x, mp[y], w1, -(w2 - now));
}

std::queue<int> q;
void SPFA_init() {
	//第一次用SPFA求初始势能h[]
	//目的：把残量网络里由负权边造成的问题，一次性预处理掉
	for(int i = 1; i <= cntx + 1; i++) {
		h[i] = INF;
		inq[i] = 0;
	}
	h[s] = 0;
	inq[s] = 1;
	q.push(s);
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		inq[u] = 0;
		for(int i = fi[u]; i; i = ne[i]) {
			int v = to[i];
			if(w[i] <= 0) continue;
			if(h[v] > h[u] + c[i]) {
				h[v] = h[u] + c[i];
				if(!inq[v]) {
					inq[v] = 1;
					q.push(v);
				}
			}
		}
	}
	for(int i = 1; i <= cntx + 1; i++) {
		if(h[i] == INF) h[i] = 0; //初始不可达点，势能置0即可
	}
}
std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, std::greater<std::pair<int,int>>> pq;
bool Dijkstra() {
	//每一轮用重赋权后的非负边权跑Dijkstra
	for(int i = 1; i <= cntx + 1; i++) {
		dis[i] = INF;
		pre[i] = -1;
	}
	dis[s] = 0;
	pq.push({0, s});
	while(!pq.empty()) {
		int d = pq.top().first, u = pq.top().second;
		pq.pop();
		if(d > dis[u]) continue;
		for(int i = fi[u]; i; i = ne[i]) {
			int v = to[i];
			if(w[i] <= 0) continue;
			int nd = d + c[i] + h[u] - h[v]; //重赋权后的边权
			if(dis[v] > nd) {
				dis[v] = nd;
				pre[v] = i;
				pq.push({nd, v});
			}
		}
	}
	return dis[t] != INF; //汇点可达则有增广路
}
int dfs(int u, int flow) {
    if(u == t) return flow;
    vis_dfs[u] = true;
    int used = 0;
    for(int &i = cur[u]; i; i = ne[i]) {
        int v = to[i];
        if(!vis_dfs[v] && w[i] > 0 && dis[v] == dis[u] + c[i] + h[u] - h[v]) {
            int f = dfs(v, std::min(flow - used, w[i]));
            if(f > 0) {
                w[i] -= f;
                w[i^1] += f;
                used += f;
                if(used == flow) break;
            }
        }
    }
    vis_dfs[u] = false;
    return used;
}
void solve() {
	std::cin >> n;
	cntx = n + 1;
	for(int i = 1; i <= n; i++) {
		add(1, i + 1, 1, 0);
		std::cin >> a[i];
		int ALL = 0, now = a[i];
		for(auto x: p) {
			while(true) {
				if(now % x == 0) {
					now /= x;
					ALL++;
				}
				else break;
			}
		}
		if(now >= 2) ALL++;
		for(int j = 1; j <= sqrt(a[i]); j++) {
			if(a[i] % j != 0) continue;
			addx(i + 1, j, 1, ALL);
			if(j * j != a[i]) addx(i + 1, a[i] / j, 1, ALL);
		}
	}
	s = 1, t = cntx + 1;
	for(int i = n + 2; i <= cntx; i++) add(i, t, 1, 0);
	
	SPFA_init();
	
	
	int maxflow = 0, mincost = 0;//最大流&最小费用
	while(Dijkstra()) {
	    for(int i = 1; i <= cntx + 1; i++) cur[i] = fi[i];
	    int f = dfs(s, INF);
	    if(!f) break;
	    for(int i = 1; i <= cntx + 1; i++)
	        if(dis[i] != INF) h[i] += dis[i];
	    mincost += f * h[t];
	}
	std::cout << -mincost;
}
void prex() {
	vis[1] = 1;
	for(int i = 2; i <= 40000; i++) {
		if(!vis[i]) {
			p.push_back(i);
			vis[i] = i;
		}
		for(auto x: p) {
			if(i * x > 40000) break;
			vis[i * x] = x;
			if(i % x == 0) break;
		}
	}
}
signed main() {
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(0);
//	std::cout.tie(0);
	prex();
	r[1] = 0;
	for(int i = 2; i <= 40000; i++) {
		r[i] = r[i / vis[i]] + 1;
	}
	solve();
	return 0;
}
/*
----------------------
	Writer: 月雩薇嫭 | 
----------------------
test:
*/
