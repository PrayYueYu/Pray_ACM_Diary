#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<long long> a(n);
        int zeroCnt = 0;

        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            if (a[i] == 0) ++zeroCnt;
        }

        // 如果至少有两种药都是 0 瓶，它们都只能对应“没有老鼠死亡”，无法区分
        if (zeroCnt >= 2) {
            cout << -1 << '\n';
            continue;
        }

        sort(a.begin(), a.end());

        auto check = [&](int m) -> bool {
            // pref[k] = sum_{j=0}^{k} C(m, j)，但最多截断到 n
            vector<int> pref(m + 1, 0);
            pref[0] = 1;

            if (pref[0] >= n) {
                for (int j = 1; j <= m; ++j) pref[j] = n;
            } else {
                long long c = 1; // C(m, 0)
                for (int j = 1; j <= m; ++j) {
                    // c <- C(m, j)
                    __int128 cur = (__int128)c * (m - j + 1) / j;

                    if (cur > n) c = n + 1LL;
                    else c = (long long)cur;

                    pref[j] = pref[j - 1] + (int)min<long long>(c, n);

                    if (pref[j] >= n) {
                        pref[j] = n;
                        for (int t = j + 1; t <= m; ++t) pref[t] = n;
                        break;
                    }
                }
            }

            // 排序后，第 i 种药（1-indexed）必须能分到一个大小 <= a[i-1] 的集合
            for (int i = 1; i <= n; ++i) {
                int k = (int)min<long long>(a[i - 1], m);
                if (pref[k] < i) return false;
            }
            return true;
        };

        int l = 0, r = n;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (check(mid)) r = mid;
            else l = mid + 1;
        }

        cout << l << '\n';
    }

    return 0;
}
