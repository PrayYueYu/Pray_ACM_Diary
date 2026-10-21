#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
constexpr int MOD = 1'000'000'007;

int norm(int64 x) {
    x %= MOD;
    if (x < 0) x += MOD;
    return static_cast<int>(x);
}

int addMod(int a, int b) {
    int sum = a + b;
    if (sum >= MOD) sum -= MOD;
    return sum;
}

int subMod(int a, int b) {
    int diff = a - b;
    if (diff < 0) diff += MOD;
    return diff;
}

int mulMod(int64 a, int64 b) {
    return static_cast<int>(a * b % MOD);
}

void solve() {
    int n, m;
    cin >> n >> m;

    // prev[j]：上一行的二维前缀和
    // 其余数组分别维护展开式中需要的列累计量
    vector<int> prev(m + 1, 0);
    vector<int> colA(m + 1, 0), colA2(m + 1, 0);
    vector<int> colZ(m + 1, 0), colZ2(m + 1, 0);
    vector<int> colG(m + 1, 0);

    int ans = 0;

    for (int i = 1; i <= n; ++i) {
        int ti = (i & 1) ? MOD - 1 : 1; // (-1)^i
        int tl = (i & 1) ? MOD - 1 : 0; // sum_{l=1..i} (-1)^l

        int left = 0;       // 当前行前缀和 s[i][j-1]
        int diag = 0;       // 上一行前缀和 s[i-1][j-1]
        int h = 0;           // sum_{r<=j} (-1)^r * s[i-1][r-1]
        int ySum = 0;        // sum_{r<=j} (-1)^r * s[i][r-1]
        int y2Sum = 0;
        int f2 = 0, f3 = 0, f6 = 0;

        for (int j = 1; j <= m; ++j) {
            int64 value;
            cin >> value;

            int tj = (j & 1) ? MOD - 1 : 1; // (-1)^j
            int tr = (j & 1) ? MOD - 1 : 0; // sum_{r=1..j} (-1)^r

            int z = prev[j]; // s[i-1][j]
            int a = diag;    // s[i-1][j-1]
            int y = left;    // s[i][j-1]
            int x = norm((int64)z + y - a + norm(value)); // s[i][j]

            colA[j] = addMod(colA[j], mulMod(ti, a));
            colA2[j] = addMod(colA2[j], mulMod(ti, mulMod(a, a)));
            colZ[j] = addMod(colZ[j], mulMod(ti, z));
            colZ2[j] = addMod(colZ2[j], mulMod(ti, mulMod(z, z)));

            h = addMod(h, mulMod(tj, a));
            colG[j] = addMod(colG[j], mulMod(mulMod(ti, z), h));

            f2 = addMod(f2, mulMod(tj, colA[j]));
            f3 = addMod(f3, mulMod(tj, colA2[j]));
            f6 = addMod(f6, mulMod(tj, mulMod(y, colA[j])));
            ySum = addMod(ySum, mulMod(tj, y));
            y2Sum = addMod(y2Sum, mulMod(tj, mulMod(y, y)));

            int f1 = mulMod(tl, tr);
            int f4 = mulMod(tl, ySum);
            int f5 = mulMod(tr, colZ[j]);
            int f7 = colG[j];
            int f8 = mulMod(tl, y2Sum);
            int f9 = mulMod(tr, colZ2[j]);
            int f10 = mulMod(ySum, colZ[j]);
            int t = mulMod(ti, tj);

            int now = 0;
            now = addMod(now, mulMod(f1, mulMod(x, x)));
            now = addMod(now, mulMod(2, mulMod(x, f2)));
            now = addMod(now, f3);
            now = subMod(now, mulMod(2, mulMod(x, f4)));
            now = subMod(now, mulMod(2, mulMod(x, f5)));
            now = subMod(now, mulMod(2, f6));
            now = subMod(now, mulMod(2, f7));
            now = addMod(now, f8);
            now = addMod(now, f9);
            now = addMod(now, mulMod(2, f10));

            ans = addMod(ans, mulMod(t, now));

            diag = z;
            prev[j] = x;
            left = x;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
}
