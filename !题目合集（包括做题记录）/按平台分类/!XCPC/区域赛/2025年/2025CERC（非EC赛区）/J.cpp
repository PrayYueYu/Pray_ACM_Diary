#include <bits/stdc++.h>

using namespace std;
typedef pair<int, int> pii;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int n, m;
    cin >> n >> m;
    vector G(n + 1, vector<int>());
    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }

    unordered_set<int> st;
    vector clr(n + 1, 1);
    
    auto chk = [&](int x) -> bool {
        int cnt = 0;
        for (auto v : G[x]) {
            if (clr[v] == clr[x]) {
                cnt++;
            }
        }
        return cnt <= 1;
    };

    for (int i = 1; i <= n; i++) {
        if (!chk(i)) {
            st.insert(i);
        }
    }

    while (!st.empty()) {
        int u = *st.begin();
        vector cnt(5, 0);
        for (auto v : G[u]) {
            cnt[clr[v]]++;
        }

        int curc = 100;
        for (int i = 1; i <= 4; i++) {
            if (cnt[i] < curc) {
                clr[u] = i;
                curc = cnt[i];
            }
        }

        st.erase(u);
        for (auto v : G[u]) {
            if (!chk(v)) {
                st.insert(v);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << clr[i] << " \n"[i == n];
    }

    return 0;
}
