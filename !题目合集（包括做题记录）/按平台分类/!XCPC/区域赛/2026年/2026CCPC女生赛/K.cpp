#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
int p2[100];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n, ka, kb;
    cin >> n >> ka >> kb;
    
    p2[0] = 1;
    for(int i = 1; i <= 60; i++) p2[i] = p2[i - 1] * 2ll;

    std::vector t(n + 1, 0ll);
    vector x(n + 1, 0ll), y(n + 1, 0ll), r(n + 1, 0ll), a(n + 1, 0ll);
    for (int i = 1; i <= n; i++) {
        cin >> t[i] >> x[i] >> y[i] >> r[i] >> a[i];
    }

    auto dist = [&](int pi, int pj) -> ll {
        return (x[pi] - x[pj]) * (x[pi] - x[pj]) + (y[pi] - y[pj]) * (y[pi] - y[pj]);
    };
    
    std::vector<std::pair<int, int>> dss[100];
	for(int i = 1; i <= n; i++) {
		for(int j = 1; j <= n; j++) {
			dss[i].push_back({dist(i, j), j});
		}
		std::sort(dss[i].begin(), dss[i].end());
	}
    ll ans = 0;
    for (int msk = 0; msk < (1 << n); msk++) {
        int cntA = 0, cntB = 0;
        vector<int> pa, pb;
        for (int i = 0; i < n; i++) {
            if ((msk >> i) & 1) {
                if (t[i + 1] == 1) {
                    pa.push_back(i + 1);
                    cntA++;
                } else {
                    pb.push_back(i + 1);
                    cntB++;
                }
            }
        }
        if (cntA != ka || cntB != kb) {
            continue;
        }

        do {
            vector totA(n + 1, 0);
            vector totB(n + 1, 0);
            for (int i = 0; i < cntA; i++) {
                ll cr = r[pa[i]] * p2[totA[pa[i]]];
                cr *= cr;
                for(auto now: dss[pa[i]]) {
                	if(cr >= dist(pa[i], now.second)) {
                		totA[now.second]++;
					}
					else break;
				}
            }
            int f = false;
            for(int i = 0; i < n; i++) {
            	if(lastotA[i] != totA[i]) f = true;
			}
			if(!f) continue;
			for(int i = 0; i < n; i++) {
				lastotA[i] = totA[i];
			}
            for (int i = 0; i < cntB; i++) {
                ll cr = r[pb[i]] * p2[totA[pb[i]]];
                cr *= cr;
                for(auto now: dss[pb[i]]) {
                	if(cr >= dist(pb[i], now.second)) {
                		totB[now.second]++;
					}
					else break;
				}
            }
            ll res = 0;
            for (int i = 1; i <= n; i++) {
                res += r[i] * r[i] * p2[(2 * totA[i])] * a[i] * p2[totB[i]];
            }
            ans = max(ans, res);
        } while (next_permutation(pa.begin(), pa.end()));
    }

    cout << ans << '\n';
    return 0;
}
