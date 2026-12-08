#include <bits/stdc++.h>

using namespace std;

#define bctz(x) __builtin_ctz(x)
#define bppc(x) __builtin_popcount(x)
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n, ka, kb;
    cin >> n >> ka >> kb;

    vector t(n + 1, 0);
    vector x(n + 1, 0ll), y(n + 1, 0ll), r(n + 1, 0ll), a(n + 1, 0ll);
    int cnta = 0, cntb = 0;
    for (int i = 1; i <= n; i++) {
        cin >> t[i] >> x[i] >> y[i] >> r[i] >> a[i];
        cnta += (t[i] == 1);
        cntb += (t[i] == 2);
    }
    ka = min(ka, cnta);
    kb = min(kb, cntb);

    auto dist = [&](int pi, int pj) -> ll {
        return (x[pi] - x[pj]) * (x[pi] - x[pj]) + (y[pi] - y[pj]) * (y[pi] - y[pj]);
    };

    vector cov(n + 1, vector(6, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            for (int k = 0; k <= 5; k++) {
                ll cr = r[i] * (1ll << k);
                if (cr * cr >= dist(i, j)) {
                    cov[i][k] |= 1 << (j - 1);
                }
            }
        }
    }

    vector<int> p0, p1;
    for (int i = 1; i <= n; i++) {
        if (t[i] == 1) {
            p0.push_back(i);
        } else {
            p1.push_back(i);
        }
    }
    int sz0 = p0.size(), sz1 = p1.size();

    ll ans = 0;
    for (int msk = 0; msk < (1 << sz0); msk++) {
        int cntA = 0;
        vector<int> pa;
        for (int i = 0; i < sz0; i++) {
            if ((msk >> i) & 1) {
                pa.push_back(p0[i]);
                cntA++;
            }
        }
        if (cntA != ka) {
            continue;
        }

        do {
            vector totA(n + 1, 0);
            for (int i = 0; i < cntA; i++) {
                int curs = cov[pa[i]][totA[pa[i]]];
                for (int s = curs; s; s &= (s - 1)) {
                    int x = bctz(s) + 1;
                    totA[x]++;
                }
            }

            vector m(n + 1, 0);
            for (int i = 1; i <= n; i++) {
                for (int j = 0; j < sz1; j++) {
                    int x = p1[j];
                    if ((cov[x][totA[x]] >> (i - 1)) & 1) {
                        m[i] |= (1 << j);
                    }
                }
            }

            for (int msk1 = 0; msk1 < (1 << sz1); msk1++) {
                int cntB = bppc(msk1);
                if (cntB != kb) {
                    continue;
                }

                ll res = 0;
                for (int i = 1; i <= n; i++) {
                    res += r[i] * r[i] * (1ll << (2 * totA[i])) * a[i] * (1ll << bppc(m[i] & msk1));
                }
                ans = max(ans, res);
            }
            
        } while (next_permutation(pa.begin(), pa.end()));
    }

    cout << ans << '\n';
    return 0;
}
