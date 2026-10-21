# $ACM$ 算法大全__$By$​​ 月雩

[TOC]

## 一. 基础

GNU C++17，统一使用：

```cpp
#include <bits/stdc++.h>
#define int long long

signed main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    return 0;
}
```

---

### 1. 复杂度与数据范围

| 数据范围 | 优先考虑 |
| --- | --- |
| $n\le10$ | 排列、搜索 |
| $n\le20$ | 状压、子集枚举、折半搜索 |
| $n\le500$ | $O(n^3)$，注意常数 |
| $n\le5000$ | $O(n^2)$ |
| $n\le2\times10^5$ | $O(n\log n)$、部分 $O(n\sqrt n)$ |
| $n\ge10^6$ | 线性、常数较小的 $O(n\log n)$ |

仅供选型，实际看时限、常数与总数据量。多测分别计算 $\sum n_i$、$\sum n_i^2$，不能只看单组。

- 双指针各移动一遍：$O(n)$。
- 枚举每个数的倍数：$\sum_{i=1}^n\lfloor n/i\rfloor=O(n\log n)$。
- 全部子集：$O(2^n)$；全部集合及其子集：$O(3^n)$。
- `vector::push_back` 均摊 $O(1)$；哈希查询通常期望 $O(1)$，含义不同。

`int` 数组每项 $8$ 字节，$10^7$ 项约 $76.3\,\mathrm{MiB}$。

---

### 2. 一些定义

- 子数组、子串：连续的一段。
- 子序列：保持相对顺序，不要求连续。
- 逆序对：$i<j$ 且 $a_i>a_j$。
- 非降允许相等，严格递增不允许；题面中的“递增”要看具体定义。

---

### 3. 基础操作

#### 3.1 输入输出与快读

关闭同步后不混用 C/C++ IO；普通换行用 `'\n'`，交互询问后主动刷新。

输入数量已知，数值绝对值不超过 `LLONG_MAX`。

```cpp
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
```

#### 3.2 __int128 输入输出

`read` 与上节二选一；`print` 兼容最小负数。

```cpp
__int128 read() {
    __int128 x = 0;
    int f = 1, ch = getchar();
    while(ch != EOF && (ch < '0' || ch > '9')) {
        if(ch == '-') f = -1;
        ch = getchar();
    }
    if(ch == EOF) return 0;
    while(ch >= '0' && ch <= '9') {
        x = x * 10 - (ch - '0');
        ch = getchar();
    }
    return f == 1 ? -x : x;
}

void print(__int128 x) {
    if(x < 0) {
        putchar('-');
        if(x <= -10) print(-(x / 10));
        putchar('0' - x % 10);
        return;
    }
    if(x >= 10) print(x / 10);
    putchar(x % 10 + '0');
}
```

#### 3.3 向上、向下取整

C++ 整数除法向 $0$ 截断。$a\ge0,b>0$ 时，向上取整可写 `a / b + (a % b != 0)`，避免 `a+b-1` 溢出。

以下要求除数非零，且排除 `LLONG_MIN / -1`。

```cpp
int calc_up(int x, int y) {
    if(x % y == 0) return x / y;
    if((x < 0) == (y < 0)) return x / y + 1;
    return x / y;
}

int calc_down(int x, int y) {
    if(x % y == 0) return x / y;
    if((x < 0) != (y < 0)) return x / y - 1;
    return x / y;
}
```

$[L,R]$ 中 $d>0$ 的倍数个数为 $\lfloor R/d\rfloor-\lfloor(L-1)/d\rfloor$，负端点使用数学向下取整；$L-1$ 也要检查溢出。

#### 3.4 浮点与四舍五入

```cpp
double x;
int L;
std::cin >> x >> L;
double p = 1;
for(int i = 1; i <= L; i++) p *= 10;
x = std::round(x * p) / p;
std::cout << std::fixed << std::setprecision(L) << x;
```

只控制输出时，直接 `fixed + setprecision`。`round` 的半数向远离 $0$ 方向取整，但十进制输入仍可能有表示误差。

**精确整数幂不用 `pow`；精确大整数直接写整数字面量。**如 `10000000000000001LL` 转成 `double` 后不能保持原值。误差比较按题目规模设置，浮点排序不要随意加 `eps`。

#### 3.5 负进制转换

要求 $-36\le p\le-2$。负余数通过商加 $1$、余数减 $p$ 修正：

```cpp
std::string neg_base(int n, int p) {
    const std::string dig = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string ans;
     while(true) {
        int x = n % p;
        n /= p;
        if(x < 0) x -= p, n++;
        ans += dig[x];
        if(!n) break;
    }
    std::reverse(ans.begin(), ans.end());
    return ans;
}
```

因为 $pq+r=p(q+1)+(r-p)$，修正后每位位于 $[0,-p-1]$。例如 $2=(110)_{-2}$。

---

### 4. STL

#### 4.1 vector、string、pair

```cpp
std::vector<int> v;
v.reserve(100);                  // 只预留容量，size 不变

v.push_back(7);                  // 继续追加到下标 5
v.clear();                      // 清元素，通常保留容量
std::vector<std::vector<int>> a(3, std::vector<int>(4, 0));
sort(a.begin(), a.end(), greater<int>());//从大到小排序
vector<vector<int>> v;
v.assign(n + 1, vector<int>(m + 1, 0))//注意，是用assign而不是resize！！一定要纠正错误！！！

std::string s = "abcde";
std::string t = s.substr(1, 3);   // "bcd"，第二个参数是长度
auto pos = s.find("cd");
if(pos != std::string::npos) std::cout << pos << '\n';

std::pair<int, int> p = {2, 3};  // 先比较 first，再比较 second
```

- 扩容会使原迭代器、指针、引用失效；`shrink_to_fit` 不保证释放空间。
- 中间插删通常 $O(n)$；`substr` 按长度复制。

#### 4.2 stack、queue、deque

| 容器 | 插入 | 删除 | 访问 |
| --- | --- | --- | --- |
| `stack` | `push` | `pop` | `top` |
| `queue` | `push` | `pop` | `front/back` |
| `deque` | `push_front/back` | `pop_front/back` | `front/back`、下标 |

`pop` 不返回元素。端点操作为常数级；`deque` 支持随机访问，**但内存不整体连续**。

#### 4.3 priority_queue

```cpp
std::priority_queue<int> q1; // 大根堆
std::priority_queue<int, std::vector<int>, std::greater<int>> q2; // 小根堆
```

时间大的优先，时间相同时编号小的优先：

```cpp
struct Time {
    int id, time;
};
struct cmp {
    bool operator()(const Time &x, const Time &y) const {
        if(x.time == y.time) return x.id > y.id;
        return x.time < y.time;
    }
};
std::priority_queue<Time, std::vector<Time>, cmp> q;
```

插入、弹出 $O(\log n)$，堆顶 $O(1)$。不支持直接删除任意元素或修改键，需要懒删除或换结构。

#### 4.4 set、multiset

```cpp
std::multiset<int> ms;
ms.insert(2);
ms.insert(2);
auto it = ms.find(2);
if(it != ms.end()) ms.erase(it); // 删一个
ms.erase(2);                      // 删所有 2
it = ms.lower_bound(4);          // 第一个 >=4
if(it != ms.end()) std::cout << *it << '\n';
if(!ms.empty()) std::cout << *ms.rbegin() << '\n'; // 最大值
```

`set` 去重，`multiset` 保留重复值；查找、插入与成员二分 $O(\log n)$。`count(x)`、按值删除全部 $x$ 为 $O(\log n+k)$，$k$ 为重复次数。

**用 `s.lower_bound(x)`，不要在 `set` 上用泛型二分，后者迭代器移动可达 $O(n)$。**`end()` 不能解引用；`--end()` 要求非空。

#### 4.5 map、unordered_map

```cpp
std::map<int, int> mp;
mp[2] = 100;
mp[5] = 103;
mp[3] = 109;
auto it = mp.lower_bound(4);
if(it != mp.end()) std::cout << it->first << ' ' << it->second; // 5 103
```

`map` 按键排序，操作 $O(\log n)$；`mp[x]` 不存在时会插入，纯查询用 `find`。

`unordered_map` 无序，通常期望 $O(1)$，最坏 $O(n)$，不支持 `lower_bound`。已知规模可先 `reserve`，但不能消除恶意冲突；两者不存在无条件的优劣。

#### 4.6 bitset

```cpp
const int N = 1001;
std::bitset<N> bs1, bs2;
bs1[1] = bs1[100] = 1;
bs2[1] = bs2[5] = 1;
std::bitset<N> bs3 = bs1 & bs2;
bs3 |= bs1 << 1;
std::cout << bs3.count() << '\n';
bs1.set(4);
bs1.test(4);
bs1.flip(4);
bs1.reset();
```

长度为编译期常量；整体位运算、移位等约 $O(N/w)$，常见 $w=64$。越过最高位的内容会丢失。

**判断任意子集求和构成的答案集合：**$a_i\ge0$，每个数至多取一次，保留 $0\sim S$。

```cpp
const int S = 100000;
std::bitset<S + 1> bs;
bs[0] = 1;
for(int i = 1; i <= n; i++) bs |= bs << a[i];
std::cout << bs.count() << '\n'; // 不同子集和的个数，包含空集贡献的 0
```

左移对应“选”，原集合对应“不选”。完整集合要求 $S\ge\sum a_i$；只问目标 $T$ 时可截到 $T$。时间约 $O(nS/w)$。

普通 DP：$f_j$ 表示能否组合得到 $j$，倒序枚举保证每个数最多用一次。原模板的 `j+a[i]` 可能越界，改为从目标位置转移：

```cpp
const int S = 100000;
bool f[S + 1] = {};
f[0] = 1;
for(int i = 1; i <= n; i++)
    for(int j = S; j >= a[i]; j--)
        f[j] |= f[j - a[i]];
int ans = 0;
for(int j = 0; j <= S; j++) ans += f[j];
std::cout << ans << '\n';
```

时间 $O(nS)$，空间 $O(S)$。若不允许空集，只有不存在 $0$ 元素时才应从集合大小中减 $1$。

#### 4.7 complex

```cpp
std::complex<double> a(0, 1), b(2, 3);
auto c = a * b;
std::cout << c.real() << ' ' << c.imag();
a.real(5);
a.imag(2);
double pi = std::acos(-1.0);
```

FFT 常用。`abs(a)` 是模长，`norm(a)` 是模长平方；按“实部、虚部”两个数输入时分别读后构造。

#### 4.8 常用算法

```cpp
std::sort(v.begin(), v.end());
v.erase(std::unique(v.begin(), v.end()), v.end()); // 排序去重
std::sort(v.begin(), v.end(), std::greater<int>());
std::reverse(v.begin(), v.end());
int sum = std::accumulate(v.begin(), v.end(), 0LL);
```

- `unique` 只压缩相邻重复项，不自动缩容。
- `nth_element` 平均 $O(n)$ 找第 $k$ 小，两边内部不保证有序。
- `next_permutation` 单次 $O(n)$；先升序，使用 `do...while` 枚举，重复值不会产生重复序列。
- 比较器满足严格弱序，不能用 `<=`。交叉相乘检查溢出；浮点比较器不能随意掺 `eps`。

---

### 5. 二分与三分

#### 5.1 有序数组二分

`lower_bound` 找第一个 $\ge x$，`upper_bound` 找第一个 $>x$；不存在则返回尾后位置，两者之差是出现次数。

```cpp
auto l = std::lower_bound(v.begin(), v.end(), x);
auto r = std::upper_bound(v.begin(), v.end(), x);
std::cout << r - l;
```

手写第一个 $\ge x$，使用 $[l,r)$：

```cpp
int lower(const std::vector<int> &a, int x) {
    int l = 0, r = a.size();
    while(l < r) {
        int mid = l + (r - l) / 2;
        if(a[mid] >= x) r = mid;
        else l = mid + 1;
    }
    return l;
}
```

#### 5.2 答案二分

二分要求判定单调。

```cpp
// 最小可行值：[l,r] 内有解，check 从 false 变 true
while(l < r) {
    int mid = l + (r - l) / 2;
    if(check(mid)) r = mid;
    else l = mid + 1;
}
```

```cpp
// 最大可行值：[l,r] 内有解，check 从 true 变 false
while(l < r) {
    int mid = l + (r - l) / 2 + (r - l) % 2;
    if(check(mid)) l = mid;
    else r = mid - 1;
}
```

以上要求 $r-l$ 不溢出。时间为 $O(T_{check}\log(R-L+1))$。

例如非负数组分成至多 $k$ 段，最小化最大段和：二分上限，逐段尽量装满，统计段数是否 $\le k$。上限变大时原划分仍合法；非负性保证贪心段数最少。有负数时不能照搬。

#### 5.3 浮点二分

```cpp
for(int t = 1; t <= 150; t++) {
    double mid = l + (r - l) / 2;
    if(check(mid)) r = mid;
    else l = mid;
}
```

固定次数防止精度停滞导致死循环；理想区间长度为 $(R-L)/2^T$，迭代次数按初始范围和误差要求选。

#### 5.4 整点三分

求先增后减的最大值，要求最优平台外严格单调，或有离散凹性保证；**非最优处有平坦区时，相等分支可能误删答案。**

```cpp
int calc(int x) {
    return 100 - (x - 37) * (x - 37); // 替换为目标函数
}

int ternary(int l, int r) {
    while(r - l > 2) {
        int lmid = l + (r - l) / 3;
        int rmid = r - (r - l) / 3;
        if(calc(lmid) > calc(rmid)) r = rmid;
        else l = lmid;
    }
    int ans = calc(l);
    for(int i = l + 1; i <= r; i++) ans = std::max(ans, calc(i));
    return ans;
}
```

$f(lmid)>f(rmid)$ 时，峰值不能在 $rmid$ 右侧，反之类似。剩余点直接枚举；端点及函数值不溢出。

#### 5.5 浮点三分与黄金分割

```cpp
double calc(double x) {
    return 100 - (x - 37) * (x - 37);
}

double ternary(double l, double r) {
    for(int t = 1; t <= 150; t++) {
        double lmid = l + (r - l) / 3;
        double rmid = r - (r - l) / 3;
        if(calc(lmid) > calc(rmid)) r = rmid;
        else l = lmid;
    }
    return (l + r) / 2; // 返回位置；函数值再调用 calc
}
```

函数计算贵时用黄金分割，每轮复用一个函数值：

```cpp
double golden(double l, double r) {
    const double phi = (std::sqrt(5.0) - 1) / 2;
    double lmid = phi * l + (1 - phi) * r;
    double rmid = (1 - phi) * l + phi * r;
    double lval = calc(lmid), rval = calc(rmid);
    for(int t = 1; t <= 150; t++) {
        if(lval > rval) {
            r = rmid;
            rmid = lmid, rval = lval;
            lmid = phi * l + (1 - phi) * r;
            lval = calc(lmid);
        } else {
            l = lmid;
            lmid = rmid, lval = rval;
            rmid = (1 - phi) * l + phi * r;
            rval = calc(rmid);
        }
    }
    return (l + r) / 2;
}
```

$\phi^2=1-\phi$，所以缩区间后旧内点能复用。前提与浮点三分相同，`l/r` 必须是浮点类型。

---

### 6. 前缀和与差分

下标从 $1$ 开始，零边界初始化为 $0$。前缀和用于静态区间查询；差分用于离线区间加。

#### 6.1 一维

```cpp
for(int i = 1; i <= n; i++) sum[i] = sum[i - 1] + a[i];
int ans = sum[r] - sum[l - 1]; // [l,r] 的和
```

差分 $d_i=a_i-a_{i-1}$，区间加只改变两端：

```cpp
for(int i = 1; i <= n; i++) dif[i] = a[i] - a[i - 1];
dif[l] += x;
dif[r + 1] -= x; // 数组开到 n+1
for(int i = 1; i <= n; i++) a[i] = a[i - 1] + dif[i];
```

#### 6.2 二维

```cpp
for(int i = 1; i <= n; i++)
    for(int j = 1; j <= m; j++)
        sum[i][j] = f[i][j] + sum[i - 1][j] + sum[i][j - 1]
                    - sum[i - 1][j - 1];

// 左上 (x1,y1)，右下 (x2,y2)，均为闭区间
int ans = sum[x2][y2] - sum[x1 - 1][y2] - sum[x2][y1 - 1]
          + sum[x1 - 1][y1 - 1];
```

矩形加 $v$（统计覆盖次数时 $v=1$）：

```cpp
dif[x1][y1] += v;
dif[x2 + 1][y2 + 1] += v;
dif[x1][y2 + 1] -= v;
dif[x2 + 1][y1] -= v;
// 所有修改结束后还原；外边界多开一格
for(int i = 1; i <= n; i++)
    for(int j = 1; j <= m; j++)
        dif[i][j] += dif[i - 1][j] + dif[i][j - 1] - dif[i - 1][j - 1];
```

#### 6.3 三维

```cpp
for(int i = 1; i <= n; i++)
    for(int j = 1; j <= m; j++)
        for(int k = 1; k <= h; k++)
            sum[i][j][k] = f[i][j][k]
                + sum[i - 1][j][k] + sum[i][j - 1][k] + sum[i][j][k - 1]
                - sum[i - 1][j - 1][k] - sum[i - 1][j][k - 1]
                - sum[i][j - 1][k - 1] + sum[i - 1][j - 1][k - 1];

int ans = sum[x2][y2][z2]
    - sum[x1 - 1][y2][z2] - sum[x2][y1 - 1][z2] - sum[x2][y2][z1 - 1]
    + sum[x1 - 1][y1 - 1][z2] + sum[x1 - 1][y2][z1 - 1]
    + sum[x2][y1 - 1][z1 - 1] - sum[x1 - 1][y1 - 1][z1 - 1];
```

原理均为容斥：单面加、交线减、交点加。预处理与空间为网格大小，单次查询 $O(1)$；三维尤其注意空间。

---

### 7. 双指针

**边界不回退时，考虑把重复二分改为双指针。**总复杂度看指针移动次数及窗口维护代价。

#### 7.1 非负数组：区间和不超过 $K$

要求 $a_i\ge0,K\ge0$。同时求最长长度、合法非空区间数：

```cpp
int l = 1, s = 0, len = 0, cnt = 0;
for(int r = 1; r <= n; r++) {
    s += a[r];
    while(l <= r && s > K) s -= a[l++];
    len = std::max(len, r - l + 1);
    cnt += r - l + 1;
}
```

固定右端点，合法左端点恰为 $[l,r]$；左右指针各移动 $O(n)$ 次。有负数时，删左端不保证和减小，不能照搬。

#### 7.2 最多 $K$ 种元素

离散化后用数组计数，时间 $O(n)$（不含离散化）。计数数组初始为 $0$，要求 $K\ge0$。

```cpp
int l = 1, kinds = 0, ans = 0;
for(int r = 1; r <= n; r++) {
    if(++cnt[a[r]] == 1) kinds++;
    while(kinds > K) {
        if(--cnt[a[l]] == 0) kinds--;
        l++;
    }
    ans += r - l + 1;
}
```

恰好 $K$ 种 $=$ 至多 $K$ 种 $-$ 至多 $K-1$ 种；至多负数种定义为 $0$。

有序数组找两数和也可对向移动：和偏小移动左端，偏大移动右端，$O(n)$；统计方案数时另算重复值。

---

### 8. 离散化、位运算与枚举

#### 8.1 离散化

```cpp
std::vector<int> v(a + 1, a + n + 1);
std::sort(v.begin(), v.end());
v.erase(std::unique(v.begin(), v.end()), v.end());
for(int i = 1; i <= n; i++)
    a[i] = std::lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
```

$O(n\log n)$，保持相等关系与大小顺序，**不保持距离、差值、相邻性**。面积、长度仍用原坐标差。

#### 8.2 位运算

```cpp
unsigned long long x = 13;
int k = 2; // 0<=k<64
bool bit = (x >> k) & 1;
x |= 1ULL << k;   // 置 1
x &= ~(1ULL << k);// 置 0
x ^= 1ULL << k;   // 翻转
int ones = __builtin_popcountll(x);
if(x) {
    int low = __builtin_ctzll(x);       // 最低 1 的位置
    int high = 63 - __builtin_clzll(x); // 最高 1 的位置
}
```

`1 << k` 的 `1` 仍是 32 位字面量；位集统一用无符号类型。`ctz/clz(0)` 未定义，移位量必须小于类型位宽。

#### 8.3 子掩码

```cpp
for(int sub = mask; ; sub = (sub - 1) & mask) {
    // 处理 sub，包含空集 0；mask 为非负位掩码
    if(sub == 0) break;
}
```

单个集合 $O(2^{\operatorname{popcount}(mask)})$；枚举全部集合及其子集为 $O(3^n)$，因为每位有“不在全集、仅在全集、也在子集”三种状态。

#### 8.4 $n$ 个位置取 $k$ 个

枚举第 $t$ 个位置：

```cpp
int n, k;
std::vector<int> path;
void dfs(int t, int now) { // 已选 t 个，下一个从 now 开始
    if(t == k) {
        for(int x : path) std::cout << x << ' ';
        std::cout << '\n';
        return;
    }
    for(int i = now; i <= n - (k - t) + 1; i++) {
        path.push_back(i);
        dfs(t + 1, i + 1);
        path.pop_back();
    }
}
// 0<=k<=n，调用 dfs(0,1)
```

剩余位置至少要够选 $k-t$ 个。输出全部组合需要 $O(k\binom nk)$，$k=0$ 时输出一个空组合。

---

### 9. ST 表

静态区间最值、gcd、按位与/或等。要求运算可结合且可重复覆盖（幂等）；**区间和不能用两个重叠区间拼**。

令 $st_{i,j}$ 表示从 $i$ 开始、长度 $2^j$ 的区间信息。查询长度 $len$，取 $k=\lfloor\log_2 len\rfloor$，首尾两个长度 $2^k$ 的区间覆盖整个查询。

```cpp
const int N = 200005, LOG = 18;
int a[N], st[N][LOG], lg[N];

void build(int n) {
    lg[1] = 0;
    for(int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    for(int i = 1; i <= n; i++) st[i][0] = a[i];
    for(int j = 1; (1LL << j) <= n; j++)
        for(int i = 1; i + (1LL << j) - 1 <= n; i++)
            st[i][j] = std::max(st[i][j - 1], st[i + (1LL << (j - 1))][j - 1]);
}

int query(int l, int r) { // 1<=l<=r<=n
    int k = lg[r - l + 1];
    return std::max(st[l][k], st[r - (1LL << k) + 1][k]);
}
```

预处理与空间 $O(n\log n)$，查询 $O(1)$；上述容量支持 $n\le2\times10^5$。单点修改通常换线段树。

---

### 10. 模运算、快速幂与逆元

#### 10.1 基本结论

- 本节模数 $M>0$；逆元部分要求 $M>1$。负数归一化用 `x %= M; if(x < 0) x += M;`，避免 `x+M` 溢出。
- 以下模乘默认中间结果不超 `long long`；大模数改用龟速乘。
- $\gcd(a,b)=\gcd(b,a\bmod b)$；$\operatorname{lcm}(a,b)=a/\gcd(a,b)\times b$。先除后乘，仍须检查溢出；有一个为 $0$ 时 lcm 为 $0$。
- `std::gcd/std::lcm` 要求相关绝对值、结果在类型范围内，不能直接处理 `LLONG_MIN` 的绝对值。

#### 10.2 快速幂

```cpp
int M;
int ksm(int x, int y) { // y>=0
    int ans = 1 % M;
    x %= M;
    if(x < 0) x += M;
    while(y) {
        if(y & 1) ans = ans * x % M;
        x = x * x % M;
        y >>= 1;
    }
    return ans;
}
```

按指数二进制拆分，时间 $O(\log(y+1))$。模板中 $x^0=1$（包括 $0^0$）；**指数取模后为 $0$，不代表原指数为 $0$**，降幂条件放在数学章。

#### 10.3 龟速乘

加倍累加，要求 $p>0$。加法用下述写法避免溢出：

```cpp
int add_mod(int a, int b, int p) { // 0<=a,b<p
    return a >= p - b ? a - (p - b) : a + b;
}

int fast_multiply(int a, int b, int p) {
    int res = 0;
    a %= p, b %= p;
    if(a < 0) a += p;
    if(b < 0) b += p;
    while(b > 0) {
        if(b & 1) res = add_mod(res, a, p);
        a = add_mod(a, a, p);
        b >>= 1;
    }
    return res;
}
```

时间 $O(\log p)$，用于直接相乘会溢出的模乘。

#### 10.4 单个逆元

$a^{-1}$ 存在当且仅当 $\gcd(a,M)=1$，此时 $a/a\equiv1\pmod M$。

- $M$ 为质数且 $a\not\equiv0$：`ksm(a, M - 2)`，由费马小定理。
- 一般模数：扩欧求 $ax+My=1$，$x\bmod M$ 即逆元。
- 已知 $\varphi(M)$ 时也可用 $a^{\varphi(M)-1}$，仍要求互质。

```cpp
int ExGcd(int a, int b, int &x, int &y) { // a,b>=0
    if(b == 0) {
        x = 1, y = 0;
        return a;
    }
    int x1, y1;
    int g = ExGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int GetInv(int a, int Mod) { // Mod>1；无逆元返回 -1
    a %= Mod;
    if(a < 0) a += Mod;
    int x, y;
    if(ExGcd(a, Mod, x, y) != 1) return -1;
    x %= Mod;
    if(x < 0) x += Mod;
    return x;
}
```

递归返回的 $bx_1+(a\bmod b)y_1=g$，代入 $a\bmod b=a-\lfloor a/b\rfloor b$ 得上述系数。复杂度 $O(\log M)$。

#### 10.5 线性求 $1\sim n$ 的逆元

**$M$ 为质数，$1\le n<M$。**由 $M=qi+r$ 得 $i^{-1}\equiv-q\,r^{-1}\pmod M$，时间 $O(n)$。

```cpp
inv[1] = 1;
for(int i = 2; i <= n; i++)
    inv[i] = (M - M / i) * inv[M % i] % M;
```

#### 10.6 阶乘逆元与幂的逆元

阶乘逆元：$M$ 为质数，$0\le n<M$。

```cpp
fac[0] = 1;
for(int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % M;
inv_fac[n] = ksm(fac[n], M - 2);
for(int i = n - 1; i >= 0; i--)
    inv_fac[i] = inv_fac[i + 1] * (i + 1) % M;
```

$\binom nr=fac_n\,inv\_fac_r\,inv\_fac_{n-r}$，$r<0$ 或 $r>n$ 时为 $0$。时间 $O(n+\log M)$。

求 $a^0,a^1,\dots,a^n$ 的逆元，只需求一次 $a^{-1}$ 后递推；要求 $\gcd(a,M)=1$：

```cpp
inv[0] = 1;
int inva = GetInv(a, M);
for(int i = 1; i <= n; i++) inv[i] = inv[i - 1] * inva % M;
```

#### 10.7 批量逆元

**所有 $a_i$ 均与 $M$ 互质**，合数模数也可用。

```cpp
s[0] = 1;
for(int i = 1; i <= n; i++) {
    a[i] %= M;
    if(a[i] < 0) a[i] += M;
    s[i] = s[i - 1] * a[i] % M;
}
sv[n] = GetInv(s[n], M); // 若为 -1，则至少一个数不可逆，不能继续
for(int i = n; i >= 1; i--) sv[i - 1] = sv[i] * a[i] % M;
for(int i = 1; i <= n; i++) inva[i] = sv[i] * s[i - 1] % M;
```

$sv_i=s_i^{-1}$，因此 $sv_{i-1}=sv_i a_i$，$a_i^{-1}=sv_i s_{i-1}$。时间 $O(n+\log M)$，空间 $O(n)$。

#### 10.8 分母不可逆与等比和

整数式 $A/B$ 已知整除，但 $\gcd(B,M)\ne1$ 时不能乘逆元。若 $A\bmod(BM)$ 可求，则

$$
\frac AB\bmod M=\frac{A\bmod(BM)}B\qquad(B>0).
$$

因为 $A=qBM+r$ 且 $B\mid A$，所以 $B\mid r$；计算 $BM$ 时检查范围。

等比和也不必除 $a-1$。返回 $(a^n,\sum_{i=0}^{n-1}a^i)$，要求 $M>0,n\ge0$：

```cpp
std::pair<int, int> power_sum(int a, int n) {
    if(n == 0) return {1 % M, 0};
    a %= M;
    if(a < 0) a += M;
    auto [p, s] = power_sum(a, n / 2);
    int p2 = p * p % M;
    int s2 = (s + p * s) % M;
    if(n & 1) return {p2 * a % M, (s2 + p2) % M};
    return {p2, s2};
}
```

$S_{2k}=S_k+a^kS_k$，奇数时再加末项。时间 $O(\log(n+1))$，对合数模数同样成立。

---

### 11. 常用结论与套路

| **1. 二分的优化**，把 $\geq mid$ 的看成 $1$，$< mid$ 的看成 $0$（或者其他数也行），最后只需要计算这个 $01$ 序列即可（或者 $>mid$ 看成 $1$，$\le mid$ 看成 $0$）。即：**遇到二分的时候，如果无法直接求，那大概率把 $\geq mid$ 的看成某个数，再把 $< mid$ 的看成某个数，这样便能化简** |
| ------------------------------------------------------------ |
| 2. 遇到 **异或** 相关的问题，$80\%$ 和 **线性基** 有关       |
| 3. 遇到 **中位数** 相关的问题，**99%和二分** 有关（见第一条），$\geq mid$ 看作 $1$，$< mid$ 看作 $-1$，中位数条件：$\sum > 0$（具体条件具体分析） |
| 4. 经典问题：把数组变成相同元素，**最优方案为把所有数变为中位数**，如果是遇到 **$a_{i+1}-a_i=1\to a_{i+1}-(i+1)=a_i-i$**，即令 $b_i=a_i-i$，变为把数组 $b$ 变为相同元素 |
| 5. 对于一个问题，**如果求的是最大长度，如果用二分会 $TLE$**，不妨考虑能否 **用双指针** |
| 6. 计算答案数的题，或许可以用猜猜法？猜答案是 $C_{x}^{y}$    |
| 7. 对于一个变化的量，找到不变的东西或许能优化。比如数组 $a_i=b_i+x$（$x$不定），那么不变量就是差分 $d_i=a_i-a_{i-1}=b_i-b_{i-1}$，再根据不变量找关系。<br />同样的，把答案的式子退出来后，可以试着补全某一部分让它变为定值，这样不变的就少一部分。比如$\sum_1^l a_i+\sum_{l+1}^n b_i=\sum_1^n a_i+\sum_{l+1}^n (b_i-a_i)$ |
| 8. 对于数组的操作，如果与数的个数相关，那可以考虑拆分为两部分：一部分$num_x\leq \sqrt{n}$，另一部分$num_x\geq \sqrt{n}$，不同部分进行不同操作。被称为：$sqrt-trick$ |
| 9. 使用并查集时，“删除”很困难，那就反向思维改成“添加”        |
| 10. $map$被卡$log$，就尝试用$unordered\_map$                 |
| 11. 假设有$a<b<c，$那么，$gcd(a,b,c)=gcd(a,b-a,c-b)$         |
|                                                              |

#### 11.1 中位数的 $\pm1$ 转化

二分 $mid$，令 $a_i\ge mid$ 为 $1$，否则为 $-1$：

- 下中位数 $\ge mid\iff$ 区间和 $>0$。
- 上中位数 $\ge mid\iff$ 区间和 $\ge0$。

记区间内 $\ge mid$ 的元素个数为 $cnt_1$，$<mid$ 的元素个数为 $cnt_{-1}$，则变换后的区间和为 $cnt_1-cnt_{-1}$。奇数长度时两种中位数相同，偶数长度不能混用。判定再结合前缀和、长度限制等处理，复杂度取决于具体 `check`。

#### 11.2 两个 multiset 维护中位数

`ms1` 存较小一半，`ms2` 存较大一半，保持 $|ms1|=|ms2|$ 或 $|ms1|=|ms2|+1$，且 $\max(ms1)\le\min(ms2)$。下中位数为 `*ms1.rbegin()`，要求集合非空。

```cpp
std::multiset<int> ms1, ms2;
void Balance() { // 每次单点插删后调用
    int s1 = ms1.size(), s2 = ms2.size();
    if(s1 - s2 >= 2) {
        auto it = std::prev(ms1.end());
        ms2.insert(*it);
        ms1.erase(it);
    } else if(s2 > s1) {
        auto it = ms2.begin();
        ms1.insert(*it);
        ms2.erase(it);
    }
}

void insert(int x) {
    if(ms1.empty() || x <= *ms1.rbegin()) ms1.insert(x);
    else ms2.insert(x);
    Balance();
}

bool erase(int x) { // 只删一次；重复值优先从 ms1 删除
    auto it = ms1.find(x);
    if(it != ms1.end()) ms1.erase(it);
    else {
        it = ms2.find(x);
        if(it == ms2.end()) return false;
        ms2.erase(it);
    }
    Balance();
    return true;
}
```

每次 $O(\log n)$。原 `Balance` 一次搬一个即可，因为一次只插删一个；不能批量修改后只调用一次。

#### 11.3 绝对值距离和

$$
\min_x\sum_i|a_i-x|
$$

取中位数最优；偶数个数时，两中位数之间任意位置都最优。排序后首尾配对，每对的距离和在两端之间取最小，所有区间的交集就是中位数区间。

若目标是 $a_{i+1}-a_i=1$，令 $b_i=a_i-i$，转成把 $b_i$ 全改成同一个数。**仅适用于固定顺序、单位修改代价的距离和模型。**

#### 11.4 贪心与交换论证

原来“按 $a+b,a-b,ab,a/b$ 排序”可作为猜测，最后要比较相邻两项交换前后的代价。

例如最小化加权完成时间 $\sum w_iC_i$，$t_i,w_i>0$：$i$ 在 $j$ 前优于反序，当且仅当 $t_iw_j\le t_jw_i$。排序按交叉乘积比较，相等不交换；相邻逆序逐个交换即可得到最优序列。

#### 11.5 不变量、倒序与根号分类

- 全局加同一个 $x$，差分不变：$a_i=b_i+x\Rightarrow a_i-a_{i-1}=b_i-b_{i-1}$。
- 消公共项：$\sum_{i=1}^l a_i+\sum_{i=l+1}^n b_i=\sum_{i=1}^n a_i+\sum_{i=l+1}^n(b_i-a_i)$。
- 删除难维护时，离线倒序改为添加，如并查集维护连通性；前提是能还原最终状态。
- 按出现次数分轻重：次数 $\le B$ 的逐次处理，次数 $>B$ 的种类至多 $n/B$。按实际代价平衡 $B$，不一定取 $\sqrt n$。
- 排成非降序的最少相邻交换次数等于逆序对数。一次相邻交换只改变这一对的逆序关系，冒泡每次减少一个逆序对可达到下界；重复值不算逆序对。

#### 11.6 快速判断树上节点 $u$ 是否为 $v$ 的祖先

##### 11.6.1 Solution

先用 $dfs$ 跑一遍整个图，记录每个点第一次访问的时间戳 $in[u]$ 和离开的时间戳 $out[u]$

假如 $in[u]\le in[v]$ 并且 $out[u]\geq out[v]$，那么 $u$ 是 $v$ 的祖先节点（相等的时候 $u=v$）

（祖先节点：$u=fa[fa[...fa[v]]]$）

##### 11.6.2 Proof

假设 $u,v$ 不是祖先关系，那么必定能找到最近公共祖先 $s$

假设 $dfs$ 的时候先从 $s$ 进入 $u$ 这一支，那么 $in[u]\le in[v]$，但肯定会先结束回溯，所以 $out[u]\le out[v]$

反之亦然

##### 11.6.3 Code

```c++
int in[N], out[N], tm;
void dfs(int u, int fa) {
    in[u] = ++tm;
    for(int i = fi[u]; i; i = ne[i]) {
        int v = to[i];
        if(v == fa) continue;
        dfs(v, u);
    }
    out[u] = ++tm;
}
bool query(int u, int v) {
    if(in[u] <= in[v] && out[u] >= out[v]) return true;
    return false;
}
```



#### 11.7 三角/向量相关

<a id="polar-angle"></a>

##### 11.7.1 求极角

极角：$xy$坐标系中一点$P(x,y)$，$\vec{OP}$与$x$正半轴的夹角

```c++
double r = atan2(y, x);//先y后x
//范围[-π，π]
```

##### 11.7.2 反三角函数

$c$++中用的**弧度制**

```c++
//求π
long double pi = acosl(-1.0);//acos()是double
```

##### 11.7.3 两个向量夹角

```c++
double angle(double x1, double y1, double x2, double y2) {
    double dot = x1 * x2 + y1 * y2;
    double det = x1 * y2 - y1 * x2;
    return std::fabs(atan2(det, dot));  // 结果在 [0, π]
}
```

##### 11.7.4 向量叉乘（叉积）

向量 **a × b**（二维叉积，即 `det = x1*y2 - y1*x2`）的正负含义：

正（>0）：从 **a** 旋转到 **b** 需要逆时针旋转（角度在 0 到 π 之间）

负（<0）：从 **a** 旋转到 **b** 需要顺时针旋转（角度在 -π 到 0 之间）

零（=0）：两向量 **共线**（同向或反向）

```c++
double cross(double x1, double y1, double x2, double y2) {
    return x1 * y2 - y1 * x2;
}
```

#### 11.8 构造**排列**$a$，有$(\Pi_{i=1}^xa_i) \%\ n$在$x$不同时互不相同

##### 11.8.1 构造条件

$n$为质数（或者$n=1或4$）

##### 11.8.2 构造方法

假设$(\Pi_{i=1}^x a_i) \%\ n=x$，那么显然有$\Pi_{i=1}^x a_i \equiv x(mod\ n)$

那么有：$a_x\cdot \Pi_{i=1}^{x-1} a_i\equiv x(mod\ n)$

可以得到$a_x\equiv x\cdot (\Pi_{i=1}^{x-1}a_i)^{-1}(mod\ n)$

可以验证发现$a_i$​恰为一个排列





---

### 12. 搜索与二叉树还原

#### 12.1 搜索

- DFS/回溯：记录状态、选择、递归、撤销；全局访问标记与当前路径标记不能混用。
- BFS：等权边最短路，入队时标记，避免重复入队。遍历图 $O(n+m)$。
- 深度可能达到 $n$ 时检查递归栈；改显式栈或队列要保持所需的遍历顺序。

```cpp
std::vector<int> dis(n + 1, -1);
std::queue<int> q;
dis[s] = 0;
q.push(s);
while(!q.empty()) {
    int u = q.front();
    q.pop();
    for(int v : g[u]) {
        if(dis[v] != -1) continue;
        dis[v] = dis[u] + 1;
        q.push(v);
    }
}
```

#### 12.2 中序 + 后序还原二叉树

关键发现：前序的第一个/后序的最后一个是当前子树的根

所以每次判断哪些区间属于当前子树的左子树，哪些区间是右子树即可

**前序：根节点->左子树->右子树**

**中序：左子树->根节点->右子树**

**后序：左子树->右子树->根节点**

节点互异时，中序配前序/后序可唯一还原；只有前序和后序一般不行。`a` 为中序，`b` 为后序，节点编号在 $[1,n]$（否则先映射）：

```cpp
int get_tree(int l1, int r1, int l2, int r2) {//当前子树，a中[l1,r1]代表当前子树中序，b中[l2,r2]代表当前子树前/后序
	if(l1 > r1 || l2 > r2) return -1;//不合法，返回-1
	int root = b[r2], x = pos[root];//root:当前子树的根，x:当前root在a中的位置
	int y = (x - l1) + l2 - 1;//(x-l1)意思是，左子树大小，这样就能快速求出b中左右子树分界点在哪
    //b中[l2,y]是这颗子树的左子树区间，[y+1,r2-1]是右子树区间（注意r2是根节点所以不计入）
    //而a中[l1,x-1]是左子树，[x+1,r1]是右子树
	l[root] = get_tree(l1, x - 1, l2, y);
	r[root] = get_tree(x + 1, r1, y + 1, r2 - 1);
	return root;
}
int main() {
    n = read();
    for(int i = 1; i <= n; i++) {
        a[i] = read();
        pos[a[i]] = i;//位置
    }
    for(int i = 1; i <= n; i++) b[i] = read();
    return 0;
}
```

后序末项为根，中序中根的左右两段确定子树大小。每个节点只处理一次，$O(n)$；链状树递归深度 $O(n)$。

---

### 13. 随机数与对拍

#### 13.1 随机数

```cpp
std::mt19937_64 rng(123456789); // 固定种子便于复现
int RandLL(int L, int R) { // L<=R，闭区间
    return std::uniform_int_distribution<int>(L, R)(rng);
}
```

非复现用途可用时钟作种子。`rand()*rand()` 有溢出和偏差；`srand` 放函数内调用。

生成器从命令行接收种子时，入口写 `signed main(signed argc, char *argv[])`，再调用 `rng.seed(std::stoull(argv[1]))`（先检查 `argc`）。

#### 13.2 PowerShell 对拍

当前目录放 `main.cpp`（待测）、`brute.cpp`（暴力）、`gen.cpp`（生成器，接收种子），保存脚本后运行：

```powershell
foreach($name in @('main', 'brute', 'gen')) {
    & g++ -std=c++17 -O2 "$name.cpp" -o "$name.exe"
    if($LASTEXITCODE -ne 0) { throw "compile: $name" }
}
for($seed = 1; ; $seed++) {
    & cmd /c ".\gen.exe $seed > in.txt"
    if($LASTEXITCODE -ne 0) { throw "gen: seed=$seed" }
    & cmd /c '.\main.exe < in.txt > main.txt'
    if($LASTEXITCODE -ne 0) { throw "main: seed=$seed" }
    & cmd /c '.\brute.exe < in.txt > brute.txt'
    if($LASTEXITCODE -ne 0) { throw "brute: seed=$seed" }
    $a = ([IO.File]::ReadAllText("$PWD\main.txt") -replace '\s+', ' ').Trim()
    $b = ([IO.File]::ReadAllText("$PWD\brute.txt") -replace '\s+', ' ').Trim()
    if($a -cne $b) {
        Write-Host "WA: seed=$seed"
        break
    }
    if($seed % 100 -eq 0) { Write-Host "OK: $seed" }
}
```

忽略空白差异，适用于答案唯一的普通文本输出；浮点、多解题改用专门 checker。错误输入保留在 `in.txt`，种子可复现。脚本不处理超时，程序卡住时需中止并检查当前输入。

数据除了随机，还要覆盖最小规模、全相等、严格单调、重复值、无解、边界值与多测。暴力尽量用独立思路；错后缩小反例。

#### 13.3 易错点

- 多测清理数组、容器与计数器；局部变量初始化，答案范围单独估算。
- `memset(a,1,...)` 不是逐项赋值 $1$；`0x3f` 的大小随元素类型改变。
- `INF` 加法、差值、交叉乘积也要检查范围。
- `erase(value)` 与 `erase(iterator)` 不同；空容器端点和尾后迭代器不能解引用。
- 并查集查代表元调用 `find`，不能直接拿 `fa[x]` 当最终根。

## 二. 数据结构

### 1. 并查集($DSU$)

#### 1.1 普通并查集(常规题够用)

直接上操作

```c++
void GetFa(int x) {return x == fa[x]?x:fa[x] = GetFa(fa[x]);}
for(int i = 1; i <= n; i++) fa[i] = i, num[i] = 1;//num:并查集内节点数量
//合并
int fau = GetFa(u), fav = GetFa(v);
if(fau != fav) {
    fa[fau] = fav;
    num[fav] += num[fau];
}
```

**注意：** 最后求每个并查集的根节点之前需要先再 $GetFa$ 一次，因为可能并没有完全更新完成

```c++
for(int i = 1; i <= n; i++) {
    int Fa = GetFa(i);
    cout << Fa << " is " << i << "'s father\n";
}
//不能直接输出fa[i]!!!!
```

例题：[P4185 [USACO18JAN] MooTube G](https://www.luogu.com.cn/problem/P4185)

#### 1.2 启发式合并·并查集

假设你需要保存每个并查集有哪些点，那每次合并时间复杂度就会多一维，显然不行

但是如果我们每次选择$cnt$较小的那个合并到较大的那个，那么每一次合并大小都会**翻倍**

所以总时间复杂度不超过$O(nlog\ n)$​

**注意：$DSU$中常常会用到各种$STL$，一般用$vector,\ map,\ multiset$，一定要判断清楚用哪个时间复杂度才能承受！**

**$vector$： 只记录编号或者大小，不能修改，但是时间复杂度低**

**$map$：可以当桶用，常用来记录出现多少次，可以修改，但是时间复杂度$log$非常高**

**$multiset$：记录编号或大小，能修改，读取时间复杂度平均$O(1)$，修改时间复杂度$log$**

**所以一般都是混用，需要修改对时间复杂度要求不高的用$map$**

**处于启发式合并核心算法的只能用$vector$和$multiset$来遍历**

```c++
vector<int> dsu[N];//并查集内id的集合
multiset<int> val[N];//并查集内点权值的集合，用multiset更好修改，如果不需要修改就用vector即可
map<int, int> mp[N];//记录并查集内某个权值出现的次数
for(int i = 1; i <= n; i++) {
    a[i] = read();
    fa[i] = i;
    cnt[i] = 1;
    dsu[i].push_back(i);//每个并查集的点集
    val[i].insert(a[i]);//
}
//合并操作
int fau = getfa(u), fav = getfa(v);
if(fau == fav) continue;
if(cnt[fau] > cnt[fav]) swap(fau, fav);//保证较小的为fau

for(auto u: dsu[fax]) or for(auto u: val[fax])//启发式合并核心算法，遍历小并查集内元素
//这都是可行的，具体看需要哪个

for(auto u: val[fax]) val[fay].insert(u);//multiset的插入方法
dsu[fav].insert(dsu[fav].end(), dsu[fau].begin(), dsu[fau].end());//用vector的直接插入法

cnt[fav] += cnt[fau];
fa[fau] = fav;//基本操作

//如果需要高效单个查询，可以改用set进行
//s[fav].insert(s[fau].begin(), s[fau].end());//set合并方法
```

##### 1.2.1 特殊操作

如果还需要遍历某个并查集内，每个点连接的点，比如如下所示

`````c++
int fau = getfa(u), fav = getfa(v);
for(auto u: dsu[fau]) {//遍历并查集内每个点
    for(int i = fi[u]; i; i = ne[i]) {//遍历这个点连接的边
        int v = to[i];
        //一系列操作...
    }
}
`````

这样总时间复杂度是$O(\sum |A|*deg(A)=Ave(deg)*\sum |A|=Ave(deg)*nlog\ n)$，即平均度数*总和

平均度数为：$Ave=m/n$，所以平均时间复杂度为$O(mlog\ n)$，完全可行（实际上通过数学证明可以证得时间复杂度确实为$O(mlog\ n)$​​，而并不是平均时间复杂度）

#### 1.3 需要$DSU$内计数的问题

如果不仅需要并查集内有哪些点，还需要每个点的权值，可以用到$map$套$vector$

```c++
map<int, vector<int>> mp[N];
//mp[u][x]代表以u为根节点的并查集内，其中权值为x的节点编号有哪些
//注意，auto x: mp[u]，x相当于一个pair<int, vector<int>>

map<int, int> mp[N];
//mp[u][x]代表u为根节点的并查集内，权值为x的点出现过多少次
```

#### 1.4 树上$DSU$

对于树上的$DSU$，从叶子节点往上合并，肯定需要用启发式合并，时间复杂度为$O(nlogn)$​，不证明了

#### 1.5 搜寻最近的未使用坐标

假如你有一个数组，你已经使用了某些数，这些已经使用的不能再使用

那么对于$a_i$，要么它未被使用，你能使用它，要么你只能使用它右边最近的未使用的

如何加速搜寻过程？

显然用并查集。

初始状态令$fa_i=i$，假如使用了$i$，那么$merge(i,i+1)$，这样就能自动把$i$和最右侧未使用的坐标连起来



------



---

#### 1.6 带权并查集

维护 $val_v-val_u=w$ 一类关系。令 $d_x=val_x-val_{fa_x}$，路径压缩时累加到根的差。

若已经同根，检查已有差值是否等于 $w$；否则连接两棵树。模 $k$ 关系将差值统一对 $k$ 取模即可。按大小合并、路径压缩，均摊 $O(\alpha(n))$。

```cpp
struct WeightedDSU {
    std::vector<int> fa, sz, d;
    WeightedDSU(int n) : fa(n + 1), sz(n + 1, 1), d(n + 1) {
        std::iota(fa.begin(), fa.end(), 0);
    }
    int find(int x) {
        if(fa[x] == x) return x;
        int p = fa[x];
        fa[x] = find(p);
        d[x] += d[p];
        return fa[x];
    }
    bool merge(int u, int v, int w) { // val[v]-val[u]=w
        int x = find(u), y = find(v);
        if(x == y) return d[v] - d[u] == w;
        if(sz[x] < sz[y]) {
            fa[x] = y;
            d[x] = d[v] - d[u] - w;
            sz[y] += sz[x];
        } else {
            fa[y] = x;
            d[y] = w + d[u] - d[v];
            sz[x] += sz[y];
        }
        return true;
    }
};
```

#### 1.7 可撤销并查集

离线动态连通性、线段树分治。**只按大小合并，不路径压缩**，单次查找 $O(\log n)$。保存修改前的栈大小，处理完一个分支后回滚。

```cpp
struct RollbackDSU {
    std::vector<int> fa, sz;
    std::vector<std::pair<int, int>> stk;
    int cnt;
    RollbackDSU(int n) : fa(n + 1), sz(n + 1, 1), cnt(n) {
        std::iota(fa.begin(), fa.end(), 0);
    }
    int find(int x) {
        while(x != fa[x]) x = fa[x];
        return x;
    }
    int snapshot() { return stk.size(); }
    bool merge(int x, int y) {
        x = find(x); y = find(y);
        if(x == y) return false;
        if(sz[x] < sz[y]) std::swap(x, y);
        stk.push_back({y, sz[x]});
        fa[y] = x;
        sz[x] += sz[y];
        cnt--;
        return true;
    }
    void rollback(int t) {
        while((int)stk.size() > t) {
            auto [y, old] = stk.back();
            stk.pop_back();
            int x = fa[y];
            sz[x] = old;
            fa[y] = y;
            cnt++;
        }
    }
};
```


---

### 2. 树状数组

树状数组常应用于：

1. 维护差分序列
2. 前缀最大值（tr维护max即可）
3. 区间内不同元素个数
4. 求逆序对
5. 区间第k小
6. 区间维护区间修改

注意：树状数组的一次查询是查询 $1\to x$​ 的前缀查询

#### 2.1 基本结构（单点修改，区间查询）

```c++
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e6 + 100, M = 998244353, INF = 1e9 + 10;
int n, a[N], m, tr[N];
int read() {
	int x;
	scanf("%lld", &x);
	return x;
}
int lowbit(int x) {
	return x & (-x);
}
void add(int x, int y) {
	while(x <= n) {
		tr[x] += y;
		x += lowbit(x);
	}
}
int query(int x) {
	int ans = 0;
	while(x) {
		ans += tr[x];
		x -= lowbit(x);
	}
	return ans;
}
signed main() {
	n = read(); m = read();
	for(int i = 1; i <= n; i++) {
		a[i] = read();
		add(i, a[i]);
	}
	for(int i = 1; i <= m; i++) {
		int op = read();
		int x = read(), y = read();
		if(op == 1) {
			a[x] += y;
			add(x, y);
		}
		else cout << query(y) - query(x - 1) << endl;
	}
	return 0;
}
```

#### 2.2 区间内不同元素个数

假设询问你$m$个区间，求每个区间内不同元素个数，可离线处理

步骤如下：

1. 对区间排序，按照$r$从小到大排序
2. 将$[r_{i-1}+1,r_i]$区间内所有元素$a_x$进行$add(las[a_x], -1)$和$add(x,1)$，$las[a_x]$代表$a_x$上一次出现的位置

这样一来整个区间的和就只有到$r_i$为止，每个数最后出现位置有一个$1$

<<<<<<< Updated upstream
（祖先节点：$u=fa[fa[...fa[v]]]$）

### Proof

假设 $u,v$ 不是祖先关系，那么必定能找到最近公共祖先 $s$

假设 $dfs$ 的时候先从 $s$ 进入 $u$ 这一支，那么 $in[u]\le in[v]$，但肯定会先结束回溯，所以 $out[u]\le out[v]$

反之亦然

### Code

```c++
int in[N], out[N], tm;
void dfs(int u, int fa) {
    in[u] = ++tm;
    for(int i = fi[u]; i; i = ne[i]) {
        int v = to[i];
        if(v == fa) continue;
        dfs(v, u);
    }
    out[u] = ++tm;
}
bool query(int u, int v) {
    if(in[u] <= in[v] && out[u] >= out[v]) return true;
    return false;
}
```

------

## 5. 判断任意子集求和构成的答案集合

有$n$​个数，任选任意个求和，求答案集合的大小

### 方法1

用$dp$，$f_i$代表$i$​是否能被组合得到

时间复杂度$O(N*S)$

```c++
f[0] = 1;//边界
for(int i = 1; i <= n; i++) {//外层 枚举序列
    for(int j = Max; j >= 0; j--) {
        f[j + a[i]] |= f[j];
    }
}
```

### 方法2

用$bitset$优化。如果数的总和$<=1e5$左右则可以用

$bs$代表答案集合，即$bs_i=1$代表可以组合为$i$​，反之不能

时间复杂度$O(N*S/w)$

```c++
for(int i = 1; i <= n; i++) bs |= (bs << a[i]);
//bs是当前答案集合，往左移a[i]位则代表+a[i]之后的集合，再OR一下则是总集合
```

## 6.构造**排列**$a$，有$(\Pi_{i=1}^xa_i) \%\ n$在$x$不同时互不相同

### 6.1 构造条件

$n$为质数（或者$n=1或4$）

### 6.2 构造方法

假设$(\Pi_{i=1}^x a_i) \%\ n=x$，那么显然有$\Pi_{i=1}^x a_i \equiv x(mod\ n)$

那么有：$a_x\cdot \Pi_{i=1}^{x-1} a_i\equiv x(mod\ n)$

可以得到$a_x\equiv x\cdot (\Pi_{i=1}^{x-1}a_i)^{-1}(mod\ n)$

可以验证发现$a_i$​恰为一个排列

## 7. 向上取整

**注意，除数和被除数异号的时候直接除就行了**

```c++
int calc_up(int x, int y) {
	if(x % y == 0) return x / y;
	if((x <= 0 && y < 0) || (x >= 0 && y > 0))
		return x / y + 1;
	return x / y;
}
```

## 8.排列 A 变成排列 B（相邻交换）的最小次数

将 $B$ 重排为 $1,2,...n$，对应的 $A$ 也要重排

答案即为 $A$ 的逆序对数







# 三. $STL$

## 1. $BitSet$

$bitset$ 本质是一个 $01$ 串

但是 **可以进行位运算**

### 可替代场景：

记录某个数出现过没有？同时需要 $a<=1e7$

### 具体用法：

```c++
bitset<N> bs1, bs2;
bs1[1] = bs1[100] = bs1[4] = 1;
bs2[1] = bs2[5] = 1;
bitset<N> b3 = b1 & b2;
b3 = b1 | b2; b3 = b1 ^ b2;//位运算都能进行
b3 = b1 >> 1;
cout << b3.count() << endl;//1出现的数量
b1.reset();//清空(置零)

b1.set(x);//把第x位变成1
b1.test(x);//检查第x位是否为1，O(1)
b1.flip(x);//重要！相当于b1^(1<<x)，或者翻转某一位，O(1)

```

**位运算时间复杂度：$O(N/w)$，其中 $w=64$（对于 64 位电脑）**

------

## 2. $complex$

应该只有在多项式里面才会用到？

### 用法

```c++
complex<double> a{0,1};//定义
complex<double> b[N];//定义
a.real();//实数
a.imag();//虚数系数
double pi = acos(-1.0);//代表π

//输入实部的方法：
cin >> a;
//或者
double x; cin >> x; a.real(x);

//输入虚部只有一种方法
double x; cin >> x; a.imag(x);
```

------

## 3. $map$

$map$​ 自动按照第一维进行排序

**$unordered\_map$整体更优**，如果$map$被卡，只能尝试$unordered\_map$

```c++
map<int, int> mp;
mp[2] = 100;
mp[5] = 103;
mp[3] = 109;
auto it = lower_bound(4);
//查询的*it=103
//即map的lower_bound/upper_bound按照的是第一个值查询，因为第一个值是有序的
for(const auto& x: mp) {
    cout << x.first << " " << x.second << endl;//查询方法
}

//map套set
map<int, vector<int>> mp[N];
//mp[u][x]代表以u为根节点的并查集内，其中权值为x的节点编号有哪些
//注意，auto x: mp[u]，x相当于一个pair<int, vector<int>>
```

------

## 3$Plus$. $unordered\_map$

整体来说，$unordered\_map$优于$map$

```c++
unordered_map<int, int> ump;
//ump的平均时间复杂度是O(1)，最坏会被卡到O(n)
//如果map被卡，就只能试着用unordered_map
//注意，unordered_map不能用lower_bound
```



## 4. $multiset$

$set$ 升级版，能重复储存

```c++
multiset<int> ms;
ms.insert(x);
ms.clear();
auto it = ms.find(x);//第一个为x的地址
ms.erase(x);//擦除**所有**为x的数据
ms.erase(it);//擦除地址为it的数据
auto it = ms.upper_bound(x);//找到第一个大于x的地址
ms.count(x);//为x数据有多少个，时间复杂度为(O(logn+k)，n是大小，k是x的个数)
ms.size();//总大小(时间复杂度O(1))
ms.begin()/ms.end();
//注意，和别的一样，end()是最后一个地址+1
//上述所有操作时间复杂度<=log(n)，除count
multiset<int> ms2(ms);//拷贝构造
swap(ms2, ms);//交换
```

**注意，$erase(int)$ 会把所有等于 $int$ 的都删掉，而 $erase(it)$ 删除地址则只会删除一个**

要查询最后一个地址：

```c++
auto it = ms.end(); it--;
cout << (*it);
```

------

## 5. $priority\_queue$

### 自定义比较器

```c++
struct Time {
    int id, time;
};
struct cmp {
  bool operator()(const Time& x, const Time& y) {
      if(x.time == y.time) return x.id > y.id;//time相同，以id从小到大
      return x.time < y.time;//以time从大到小
      //priority的比较和一般的是反过来运用的★
  }  
};
priority_queue<Time, vector<Time>, cmp> q;
priority_queue<int, vector<int>, less<int>> q1;//大根堆
priority_queue<int, vector<int>, greater<int>> q2;//小根堆
```

------

## 6. $set$

$set$ 主要用途：**去重+自动排序**

存入 $set$ 的数据没有重复的，自动去重

并且会按照 **从小到大** 的顺序自动排序（$logn$）

### 用法：

```c++
struct cmp{
    bool operator()(int x, int y) {
        return x > y;
    }
}
set<int, cmp> s;

//插入：
s.insert(10);//插入
s.insert(20);//排序
s.insert(10);//去重
auto it = s.find(10);//找到10这个元素的指针地址
it++;/it--;//10元素前一个元素/后一个元素

//删除：时间复杂度O(logn)
s.erase(20);//删除20这个元素
s.erase(it);//同时也能通过指针删除元素

cout << s.size() << endl;//set的大小，时间复杂度O(1)
for(const auto& a : s) cout << a;//普通循环输出，时间复杂度O(n)
for(set<int>::iterator it = s.begin(); it!=s.end(); it++)//迭代器循环，时间复杂度O(n)
    cout << *it;

it = s.lower_bound(x)/s.upper_bound(x);//set也可以用lower/upper,时间复杂度O(logn)
//注意，不能用lower_bound(s.begin(),s.end(),x);时间复杂度O(n)!!
if(it != s.end()) cout << *it;//若存在则可以输出

set<pair<int, int>> sp;

s[i].insert(s[j].begin(), s[j].end());//set合并方法
```

自定义比较器形式和 $priority\_queue$ 的一样

但是 $set$ 中 $<$ 就代表从小到大，$>$ 就代表从大到小

而 $priority\_queue$ 中的是反过来

------

## 7. $vector$

### 定义

```c++
vector<int> v;//一维vector
vector<vector<int> > v;//二维vector
```

$vector$ 一定要定义大小

```c++
v.resize(n + 1, 0);//一维定义大小 记得+1（也可以用这个就定义二维vector的第一维大小）
v.resize(n + 1, vector<int>(m + 1, 0));//二维定义大小
v[i].push_back(x);//或者也不用定义大小，直接pushback
//注意！！分配空间之后相当于直接填充了，就不能push_back了！
```

定义大小之后就和数组一样了

```c++
v.size();
//以下操作一定要v[i]不为空才能操作
sort(v[i].begin(), v[i].end());//排序
v[i].clear()//清空数据
v[i].shrink_to_fit();//清除空间
v[i].insert(v[i].end(), v[j].begin(), v[j].end());//把v[j]插入v[i]
for(const auto& x: v[i]) {
    cout << x;//查询
}
auto it = upper_bound(v.begin(), v.end(), value);//也不一定是v.begin,视情况而定

binary_search(v.begin(), v.end(), x);//二分查找vector中是否有x这个元素，返回bool
vector<vector<vector<int>>> (
    n, vector<vector<int>>(
        m, vector<int>(k, 0))); //三维定义
```

## 8. $deque$双端队列

```c++
std::deque<int> dq;
dq.push_back(x);
dq.push_front(x);
dq.pop_back();
dq.pop_front();
dq.back();
dq.front();
//dq是类似于vector，连续指针
//同时可以用下标访问
cout<<dq[0];
std::sort(dq.begin(), dq.end());
```







# 四. $DP$

## 1. 一般 $DP$ 常用套路

**忠告：如果发现思路很混乱，那一般都是状态弄错了，记得及时止损**

以下我会列出见过的比较常用的套路：

| 1. $f_{i,j}$ 或者 $f_i$ 表示从假设 **以 $i,j$ 结尾**（$1\sim i\ \ and\ \ 1\sim j$）的最优解（$i/j$ 也可以代表体积，价值等） |
| ------------------------------------------------------------ |
| 2. $f_{i,j}$ 表示 **从 $1\sim i$ 中选取 $j$ 个** 的最优解（$j$ 也可以代表体积，价值等） |
| 3. $f_{i,j}$ 表示 **区间 $[i,j]$** 的最优解                  |
| 4. **树形 $DP$**：$f_{i,j}$ 表示从 $i$ 的子树选 $j$ 个的最优解(或者表示在$i$的叶子结点中选$j$个的最优解) |
| 5. **状压 $DP$**：$f_i$ 表示状态为 $i$ 时候的最优解          |
| 6. $f_{i,j...}$代表状态为$i,j,...$的时候，是否满足某种状态($f$为$bool$变量) |
| 7. 如果$n$很大，可以考虑矩阵快速幂加速，参见矩阵快速幂章节   |
|                                                              |
|                                                              |
|                                                              |

**注意，如果转移方程为：$f_i=f_{i-x}$之类的，要从大往小搜，这样才能保证次序性！！**

## 2. 状压$DP$

是不是状压$DP$其实很好分辨

如果碰到某个值$n\le20$之类的，非常小，$90\%$概率是状压

状压有两种情况

### 2.1 情况1(99%用这种，无脑用就行，除非wa了)

如果发现所有状态都会用到($2^n$个状态都会用到，没有不用的)，那么外层**必须枚举状态数**

`````
for(int i = 0; i < (1 << n); i++) {
	....
}

`````

### 2.2 情况2(一般不考虑这种)

如果发现**下一层状态是由这一层推出来的**，那么就用队列储存状态，而且第一次访问的就是最佳答案

`````
queue<int> q;
q.push(initial_mask);
dp[initial_mask] = 0;//初始状态

while (!q.empty()) {
    int mask = q.front(); q.pop();
    for (int i = 0; i < n; ++i) {
        if (!(mask & (1 << i))) {
            if(...) q.push(...)
        }
    }
}
`````

### 例题

#### [$CF: Prime\ Gaming$](https://codeforces.com/contest/2140/problem/E1)

- n 堆石头，每堆 1 或 2 颗（m=2），给定 good 下标集合；只能删 good 位置的堆。  
- Alice 与 Bob 轮流删一堆，Alice 先手，都最优，剩最后一堆时，其数值为 x：Alice 要 x 最大，Bob 要 x 最小。  

**任务：** 对 **所有 2ⁿ 种初始配置**，求 **最终 x 之和**（mod 1e9+7）。

##### Solution

显然要用状压，但是这题用的是$bool$形$dp$。$f_{0/1,i,mask}$代表当前一共还剩$i$堆，当前以$0\to Bob/1\to Alice$开始选择，初始状态为$mask$，以最优解进行，是否最后剩的一堆为$2$​，是$\to f=1$，否(最后剩$1$)$\to f=0$。$mask$代表当前剩余的$i$堆里面每一堆是几个石头。

转移方程：

$f_{1,i,mask}= OR_{lmask}f_{0,i-1,lmask}$

$f_{0,i,mask}= AND_{lmask}f_{1,i-1,lmask}$

其中$lmask$是在$mask$的基础上选择某一堆去掉后得到

对于$Bob(0)$来说，如果在$f_{1,i-1,lmask}$中有为$0$的，说明这样选择能使得最终剩余$1$个，那当前的$f$也就为$0$

对于$Alice(1)$来说，如果在$f_{0,i-1,lmask}$中有$1$的，说明这样选择能使得最终剩余$2$个，那当前$f$也就为$1$​

##### 关键代码
=======
##### 2.2.1 Code
>>>>>>> Stashed changes

`````c++
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e6 + 100, M = 998244353, INF = 1e9 + 10;
int n, m, a[N], tr[N], las[N], ans[N];
int read() {
	int x;
	scanf("%lld", &x);
	return x;
}
struct Qu {
	int l, r, id;
} s[N];
bool cmp(Qu x, Qu y) {
	return x.r < y.r;
}
int lowbit(int x) {
	return x & (-x);
}
int query(int x) {
	int ans = 0;
	while(x) {
		ans += tr[x];
		x -= lowbit(x);
	}
	return ans;
}
void add(int x, int y) {
	while(x <= n) {
		tr[x] += y;
		x += lowbit(x);
	}
}
signed main() {
	n = read();
	for(int i = 1; i <= n; i++) {
		a[i] = read();
	}
	m = read();
	for(int i = 1; i <= m; i++) {
		s[i].l = read();
		s[i].r = read();
		s[i].id = i;
	}
	sort(s + 1, s + m + 1, cmp);
	for(int i = 1; i <= m; i++) {
		for(int j = s[i - 1].r + 1; j <= s[i].r; j++) {
			add(j, 1);//当前位+1
			if(las[a[j]]) add(las[a[j]], -1);//上一个位置-1
			las[a[j]] = j;
		}
		ans[s[i].id] = query(s[i].r) - query(s[i].l - 1);
	}
	for(int i = 1; i <= m; i++) cout << ans[i] << '\n';
	return 0;
}
`````

#### 2.3 逆序对个数

```c++
for(int i = 1; i <= n; i++) {
    add(a[i], 1);//在a[i]位置上+1
    cout << query(a[i] - 1);//从[1, a[i]-1]的和
}
```

#### 2.4 维护差分序列（单点查询，区间修改，用差分思想）

如果真要用区间修改，单点查询（**注意，在线查询才需要用树状数组，在线修改+离线查询只需要差分+前缀即可**）

$d_i=a_i-a_{i-1}$，那么区间$[l,r]+k$即为$d_l+k,d_{r+1}-k$（两次单点修改）

而$a_x=\sum_{i=1}^x d_i$，即一次区间查询$[1,x]$

```c++
for(int i = 1; i <= m; i++) {
    int l = 1, r = n, k = read();
    //区间[l,r]+k，即差分序列d[l]+k, d[r+1]-k
    add(l, k);
    add(r + 1, -k);
}
int x = read();
cout << qeury(x);
```

#### 2.5 进阶：区间修改区间查询

如果需要区间修改区间查询呢？

假设 $d_i$ 是 $a_i$ 的差分数组 （$d_i=a_i-a_{i-1}$），那么有：

$sum_{1...x}=(x+1)\cdot \sum_{i=1}^x d[i] - \sum_{i=1}^x i * d[i]$​

所以维护两个树状数组即可（两个都是单点修改，区间查询）：
$tr_{i,0}=d_i$
$tr_{i,1}=i\cdot d_i$

```c++
int queryx(int x, int p) {
	int ans = 0;
	while(x) {
		ans += tr[x][p];
		x -= lowbit(x);
	}
	return ans;
}
void addx(int x, int y, int p) {
	while(x <= n) {
		tr[x][p] += y;
		x += lowbit(x);
	}
}
void add(int l, int r, int x) {//分别对两个tr单点修改
	addx(l, x, 0); addx(r + 1, -x, 0);
	addx(l, x * l, 1); addx(r + 1, -x * (r + 1), 1);
}
int query(int l, int r) {//区间查询
	int s1 = (r + 1) * queryx(r, 0) - queryx(r, 1);
	int s2 = l * queryx(l - 1, 0) - queryx(l - 1, 1);
	return s1 - s2;
}
```





<<<<<<< Updated upstream
# 五. 数据结构

## 1. 线段树
=======
---

#### 2.6 树状数组上二分

单点维护频数，查询第 $k$ 小，也就是最小的 $p$ 使前缀和 $\ge k$。**各位置频数非负**，$1\le k\le$ 总频数。

直接沿树状数组倍增，$O(\log n)$；二分位置再查询前缀和是 $O(\log^2n)$。

```cpp
int kth(int k) { // tr、n 沿用树状数组模板
    int p = 0, step = 1;
    while(step <= n / 2) step <<= 1;
    for(; step; step >>= 1) {
        int q = p + step;
        if(q <= n && tr[q] < k) {
            p = q;
            k -= tr[q];
        }
    }
    return p + 1;
}
```


---

### 3. 线段树
>>>>>>> Stashed changes

!!!为了防止越界，最好开 $8n$！！！

#### 3.1 基础线段树

##### 3.1.1 引入

线段树是常用的用来维护 **区间信息** 的数据结构。

线段树可以在 ![O(data: image/gif; base64, R0lGODlhAQABAIAAAAAAAP///yH5BAEAAAAALAAAAAABAAEAAAIBRAA7)](data:image/gif;base64,R0lGODlhAQABAIAAAAAAAP///yH5BAEAAAAALAAAAAABAAEAAAIBRAA7) 的时间复杂度内实现单点修改、区间修改、区间查询（区间求和，求区间最大值，求区间最小值)等操作。

##### 3.1.2 初始化

对于线段树的$init$操作，记得开大一点
```c++
void init() {
    for(int i = 0; i <= 4 * (n + 1) + 100; i++)//若线段树是[0, n]那就必须开(n+1)
//或者
	for(int i = 0; i <= 8 * n + 5; i++) 
}
```



##### 3.1.3 基本结构&建树

不过多赘述

```c++
void build(int p, int l, int r) {
    if(l == r) {
        tr[p] = 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    tr[p] = max(tr[p * 2], tr[p * 2 + 1]);
    //或者
    tr[p] = tr[p * 2] + tr[p * 2 + 1];
}
```

注意空间开 **O(4N)**

##### 3.1.4 查询

依旧不过多赘述

```c++
int query(int l, int r, int lx, int rx, int p)  {
    //[lx,rx]是查询区间，[l,r]是当前区间
    if(rx < l || r < lx) return; //我更喜欢写在这里，更好想（不在区间直接退出）
    if(lx <= l && r <= rx) { 
        //若当前区间包含查询区间，有很多不需要的部分，所以不能直接输出
        return tr[p];
    }
    int mid = (l + r) >> 1;
    int ans = 0;
    ans += max(ans, ask(l, mid, lx, rx, p * 2));
    ans += max(ans, ask(mid + 1, r, lx, rx, p * 2 + 1));
    //判断是否需要查询这两个区间（是否有交集）
    return ans;
}
```

##### 3.1.5 区间修改（懒标记）

并不是所有修改都有必要

只要对区间进行改变，然后需要的时候再改变即可大幅度优化

**$query$ 和 $update$ 的时候都需要 $pushdown$**

```c++
void Lazy(int p, int l, int r, int c) {
    tr[p] += (r - l + 1) * c;
    tag[p] += c;//p的子树需要改变的值
}
void pushdown(int p, int l, int r) {
    int mid = (l + r) >> 1;
    Lazy(p * 2, l, mid, tag[p]);
    Lazy(p * 2 + 1, mid + 1, r, tag[p]);
    tag[p] = 0;
}
void update(int p, int l, int r, int lx, int rx, int c) {
    //[lx,rx]是修改区间，[l,r]是当前区间，c是改变值
    if(rx < l || r < lx) return;//我更喜欢写在这里
    if(lx <= l && r <= rx) {
        Lazy(p, l, r, c);//简化代码
        return;
    }
    pushdown(p, l, r);
    int mid = (l + r) >> 1;
    update(p * 2, l, mid, lx, rx, c);
    update(p * 2 + 1, mid + 1, r, lx, rx, c);
    tr[p] = tr[p * 2] + tr[p * 2 + 1];
}
int query(int p, int l, int r, int lx, int rx)  {
    if(rx < l || r < lx) return 0;
    if(lx <= l && r <= rx) return tr[p];
    pushdown(p, l, r);
    int mid = (l + r) >> 1;
    int ans = 0;
    ans += query(p * 2, l, mid, lx, rx);
    ans += query(p * 2 + 1, mid + 1, r, lx, rx);
    return ans;
}
```

**ACM 小助手提醒您，不开 $long\ \ long$ 见祖宗！**

**提醒：** $pushdown$ 是对于整个区间的修改的下传，就算你本次操作不涉及区间的所有范围也要全部修改，否则传递不及时，会出问题

**提醒 2：** $pushdown$ 只需要传递即可，而真正的修改是在 $if(lx<l \&\&\ r<=rx)$ 里面通过 $Lazy$ 函数修改

##### 3.1.6 例题

P3373 【模板】线段树 2

**题目地址：**[P3373 【模板】线段树 2

###### 3.1.6.1 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 4e5 + 100, M = 998244352, M2 = 998244353;
ll n, m, q, tr[N], mul[N], add[N], a[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void build(int l, int r, int p) {
	mul[p] = 1;//初始化 
	if(l == r) {
		tr[p] = a[l] % m;
		
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, p * 2);
	build(mid + 1, r, p * 2 + 1);
	tr[p] = tr[p * 2] + tr[p * 2 + 1];
	tr[p] %= m;
}
void Lazy(int l, int r, int p, ll mulx, ll addx) {
	tr[p] = tr[p] * mulx + addx * (r - l + 1);
	mul[p] *= mulx;
	add[p] = add[p] * mulx + addx;
	mul[p] %= m; add[p] %= m; tr[p] %= m;
}
void pushdown(int l, int r, int p) {
	int mid = (l + r) >> 1;
	Lazy(l, mid, p * 2, mul[p], add[p]);
	Lazy(mid + 1, r, p * 2 + 1, mul[p], add[p]);
	mul[p] = 1;
	add[p] = 0;
}
void update(int l, int r, int lx, int rx, int op, ll c, int p) {
	if(lx <= l && r <= rx) {
		if(op == 1) Lazy(l, r, p, c, 0);
		else Lazy(l, r, p, 1, c);
		return;
	}
	pushdown(l, r, p);
	int mid = (l + r) >> 1;
	if(lx <= mid) update(l, mid, lx, rx, op, c, p * 2);
	if(mid + 1 <= rx) update(mid + 1, r, lx, rx, op, c, p * 2 + 1);
	tr[p] = tr[p * 2] + tr[p * 2 + 1];
	tr[p] %= m;
}
ll query(int l, int r, int lx, int rx, int p) {
	if(lx <= l && r <= rx) return tr[p];
	pushdown(l, r, p);
	ll mid = (l + r) >> 1, ans = 0;
	if(lx <= mid) ans = (ans + query(l, mid, lx, rx, p * 2)) % m;
	if(mid + 1 <= rx) ans = (ans + query(mid + 1, r, lx, rx, p * 2 + 1)) % m;
	return ans;
}
signed main() {
	n = read(), q = read(), m = read();
	for(int i = 1; i <= n; i++) a[i] = read();
	build(1, n, 1);
	for(int i = 1; i <= q; i++) {
		int op = read(), l = read(), r = read();
		if(op == 1 || op == 2) {
			int k = read();
			update(1, n, l, r, op, k, 1);
		}
		else printf("%lld\n", query(1, n, l, r, 1));
	}
	return 0;
}
```

#### 3.2 线段树的动态开点

对于要用几个甚至更多个的线段树，如果每个都全开那空间复杂度肯定承受不住

所以需要用到动态开点。顾名思义，为有多少开多少

首先，每一个点有如下状态：

```c++
p:当前点的编号
s[x]:第x颗线段树第一个点的编号（与p同价）
sl[p]:p节点左子树的编号(与p同价)
sr[p]:p节点右子树的编号(与p同价)
tr[p]:存放需要求的东西
```

具体代码如下：

##### 3.2.1 Code

```c++
int build(int l, int r, int p) {
    if(!p) p = ++cnt;
    if(l == r) {
        tr[p] = a[l];
        return p;
    }
    int mid = (l + r) >> 1;
    sl[p] = build(l, mid, sl[p]);
    sr[p] = build(mid + 1, r, sr[p]);
    tr[p] = tr[sl[p]] + tr[sr[p]];
}
```

**注意：**对于**动态开点**，$build\ \&\ update$操作都**需要返回值**

**注意：**对于$update$操作，如果不在区间不应该返回$0$，应该返回$p$

具体如下：

```c++
int update(int l, int r, int lx, int rx, int c, int p) {
    if(rx < l || r < lx) return p;
    sl[p] = update();
    sr[p] = update();
}
```

**如果不返回$p$，那么前面的$sl_p$和$sr_p$​可能被除名**

#### 3.3 线段树合并

对于某些特殊问题，需要把两颗线段合并到一起

首先，**对于线段树合并，必须要用到动态开点，见动态开点板块**

合成方法：

一棵树为主树，另一颗为需要被合并的树（但不需要删除内容）（称为子线段树，子树）

如果查询到区间$[l,r]$，若子树在这一区间上为空，那直接返回，不需要操作

如果主树为空，那么直接把主树接到子树上（令主树这一区间编号等于子树这一区间编号）

否则继续往下搜

**线段树合并出现场景：**

有$n$个点，每个点都有$m$种物品/颜色等会进行增加or减少操作，但是$n*m$非常大不可能全部存下，这个时候就需要用线段树动态开点存放，最终通过线段树合并求答案

##### 3.3.1 Code

```c++
void merge(int x, int y, int l, int r) {
    //x为主树当前区间编号，y为子树当前区间编号
    if(!x) return y;//若主树不存在，返回子树编号，自动连接
    if(!y) return x;//若子树不存在，不进行操作
    if(l == r) {
        //do something
        return x;
    }
    int mid = (l + r) >> 1;
    sl[x] = merge(sl[x], sl[y], l, mid);
    sr[y] = merge(sr[x], sr[y], mid + 1, r);
    //主树和子树区间操作应当一致
    update_tr(p);//对需要求的值进行更新，例如tr[p]=tr[sl[p]]+tr[sr[p]]
}
```

##### 3.3.2 线段树合并例题

**题目地址：**[P4556 [Vani有约会] 雨天的尾巴](https://www.luogu.com.cn/problem/P4556)

###### 3.3.2.1 solution

首先$n^2$不是能承受的空间复杂度，但是由于总修改次数并不高，所以考虑用线段树维护

对于每个点单独开一棵线段树来维护这些物资

最后我们从叶子结点往上进行合并即可

相当于求一个差分，对于路径$x-y$

在$x,y$上各加$1$，然后在$LCA(x,y)$和$father[LCA(x,y)]$上各减$1$

这样能最后相加时，路径$x-LCA(x,y)-y$上每个点恰好增加一次（差分思想）

**线段树合并和树上差分一起出现是很常见的类型，需注意**

**树上的问题运用$LCA$是很常见的，需熟知**

###### 3.3.2.2 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e5 + 100, M = 998244353, CN = 1e5;
int cnt, num, ne[2 * N], to[2 * N], fi[2 * N];
int sl[50 * N], s[50 * N], sr[50 * N];
int n, m, f[N][22], sum[50 * N], col[50 * N], ans[N], dep[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs(int u, int fa, int d) {
	dep[u] = d; f[u][0] = fa; 
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs(v, u, d + 1);
	}
}
void init() {
	dfs(1, 0, 1); //计算深度和father节点 
	for(int j = 1; j <= 20; j++) {
		for(int i = 1; i <= n; i++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
			//LCA预备工作 
		}
	}
}
void update_sum(int p) { //如果相同取编号小的，下标即为种类编号 
	if(sum[sr[p]] > sum[sl[p]]) {
		sum[p] = sum[sr[p]];
		col[p] = col[sr[p]];
	}
	else {
		sum[p] = sum[sl[p]];
		col[p] = col[sl[p]];
	}
}
int update(int l, int r, int p, int c, int val) {
	if(r < c || l > c) return p;
	//注意！！！这里返回值一定是编号p，以保持一致性 
	if(!p) p = ++cnt;
	if(l == r) {
		sum[p] += val;
		col[p] = c;
		return p;
	}
	int mid = (l + r) >> 1;
	sl[p] = update(l, mid, sl[p], c, val);
	sr[p] = update(mid + 1, r, sr[p], c, val);
	update_sum(p);
	return p;
}
int lca(int x, int y) {//求LCA
	if(dep[x] < dep[y]) swap(x, y);
	for(int i = 20; i >= 0; i--) {
		if(dep[f[x][i]] >= dep[y]) {
			x = f[x][i];
		}
	}
	if(x == y) return x;
	for(int i = 20; i >= 0; i--) {
		if(f[x][i] != f[y][i]) {
			x = f[x][i];
			y = f[y][i];
		}
	}
	return f[x][0];
}
int merge(int x, int y, int l, int r) {//合并
	if(!x) return y;
	if(!y) return x;
	if(l == r) {
		sum[x] += sum[y];
		return x;
	}
	int mid = (l + r) >> 1;
	sl[x] = merge(sl[x], sl[y], l, mid);
	sr[x] = merge(sr[x], sr[y], mid + 1, r);
	update_sum(x);
	return x;
}
void calc(int u, int fa) {//差分求答案
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa) continue;
		calc(v, u);
		s[u] = merge(s[u], s[v], 1, CN);
	}
	ans[u] = col[s[u]]; 
	//注意，因为是差分计算的，中途sum<=0都计算了颜色，所以需要特判 
	if(!sum[s[u]]) ans[u] = 0;//只有sum=0才能说明 ans不存在 
}
int main() {
	n = read(), m = read(); 
	for(int i = 1; i < n; i++) {
		int u = read(), v = read();
		add(u, v); add(v, u);
	}
	init(); 
	for(int i = 1; i <= m; i++) {
		int x = read(), y = read(), c = read();
		int F = lca(x, y); int FF = f[F][0];//FF为F的father
		s[x] = update(1, CN, s[x], c, 1);//x的线段树上c的数量+1
		s[y] = update(1, CN, s[y], c, 1);//y的线段树上c的数量+1
		s[F] = update(1, CN, s[F], c, -1);//F的线段树上c的数量+1
		s[FF] = update(1, CN, s[FF], c, -1);//FF的线段树上c的数量+1
	}
	calc(1, 0); //从下到上计算，用差分的思想计算
	for(int i = 1; i <= n; i++) cout << ans[i] << endl;
	return 0;
}
```

#### 3.4 线段树例题

##### 3.4.1 P12846 [蓝桥杯 2025 国 A] 翻转硬币

见[!比赛题目合集]--->[蓝桥杯]--->[2025蓝桥杯CA国赛]--->[G]

链接：[文件地址](<../!题目合集（包括做题记录）/按平台分类/蓝桥杯/2025蓝桥杯CA国赛>)

##### 3.4.2 P1502 窗口的星星

**题目地址：**[P1502 窗口的星星](https://www.luogu.com.cn/problem/P1502)

###### 3.4.2.1 Solution

和扫描线差不多的思路，从下往上进行扫描合并，并计算最值

**注意！**$cmp$里面第一关键字为$r$，第二关键字为$c$，从大到小，这样才能求到最大值！

###### 3.4.2.2 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e6 + 100, M = 998244353, CN = 1e6 + 10;
ll n, m, ls[N], fr[N];
ll tr[N << 2], pd[N << 2];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
map<ll, int> mp;
struct Point {
	ll l1, l2;
	ll r, c;
} s[N << 2];
bool cmp(Point x, Point y) {
	if(x.r == y.r) return x.c > y.c; //特别注意！一定要正确排序
	return x.r < y.r;
}
void build(int l, int r, int p) {
	tr[p] = pd[p] = 0;
	if(l == r) return;
	int mid = (l + r) >> 1;
	build(l, mid, p * 2);
	build(mid + 1, r, p * 2 + 1);
}
void Lazy(int p, int c) {
	tr[p] += c;
	pd[p] += c;
}
void pushdown(int p) {
	Lazy(p * 2, pd[p]);
	Lazy(p * 2 + 1, pd[p]);
	pd[p] = 0;
}
void update(int l, int r, int lx, int rx, int p, int c) {
	if(rx < l || r < lx) return;
	if(lx <= l && r <= rx) {
		Lazy(p, c);
		return;
	}
	int mid = (l + r) >> 1;
	pushdown(p);
	update(l, mid, lx, rx, p * 2, c);
	update(mid + 1, r, lx, rx, p * 2 + 1, c);
	tr[p] = max(tr[p * 2], tr[p * 2 + 1]);
}
int main() {
	int T = read();
	while(T--) {
		memset(fr, 0, sizeof(fr));
		memset(ls, 0, sizeof(ls));
		memset(s, 0, sizeof(s));
		n = read(); ll W = read(), H = read();
		for(int i = 1; i <= n; i++) {
			int x = read(), y = read(), c = read();
			s[i].l1 = x; s[i].l2 = x + W - 1;
			s[i + n].l1 = x; s[i + n].l2 = x + W - 1;
			s[i].r = y; s[i + n].r = y + H - 1;
			s[i].c = c, s[i + n]. c = -c;
			ls[i] = x, ls[i + n] = x + W - 1;
		}
		n *= 2;
		sort(ls + 1, ls + n + 1);
		sort(s + 1, s + n + 1, cmp);
		int cnt = 0;
		mp.clear();
		for(int i = 1; i <= n; i++) {
			if(!mp[ls[i]]) mp[ls[i]] = ++cnt;
			fr[mp[ls[i]]] = ls[i];
		}
		for(int i = 1; i <= n; i++) {
			s[i].l1 = mp[s[i].l1];
			s[i].l2 = mp[s[i].l2];
		}
		build(1, cnt, 1);
		ll ans = 0;
		s[n + 1].r = s[n].r;
		for(int i = 1; i <= n; i++) {
			update(1, cnt, s[i].l1, s[i].l2, 1, s[i].c);
			ans = max(ans, tr[1]);
		}
		cout << ans << endl;
	}
	return 0;
}
//月雩·薇嫭 
```



##### 3.4.3 P2824 [HEOI2016/TJOI2016] 排序

考思维的一道题

###### 3.4.3.1 Solution

假设如果数组$a$是一个$01$串，那这两个操作我们很好进行维护

假设最后的数是$x$，那么我们把$>=x$的设为$1$，反之设为$0$

再模拟维护一下，最后判断第$p$位，如果$p$位上面的数为$0$那肯定假设有误

如果为$1$，那就有可能正确

用二分查找一下即可

**尤其注意$pushdown$和$Lazy$的维护！要首先判断需不需要下传**

###### 3.4.3.2 Code

```c++
#include<bits/stdc++.h>
#define int long long
#define ciallo(i,x,y,z) for(int i=x;i<=y;i+=z)
const int N = 2e6 + 10, mod = 998244353, INF = 1e18;
int n, m, q, a[N], op[N], l[N], r[N];
int sum[N], pd[N];
int read() {
	int x = 0, f = 1;
	char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getchar();
	}
	return x * f;
}
void pushup(int p) {
	sum[p] = sum[p << 1] + sum[p << 1 | 1];
}
void build(int p, int l, int r, int c) {
	pd[p] = 0;
	if(l == r) {
		if(a[l] >= c) sum[p] = 1;
		else sum[p] = 0; 
		return;
	}
	int mid = (l + r) >> 1;
	build(p << 1, l, mid, c);
	build(p << 1 | 1, mid + 1, r, c);
	pushup(p);
}
void Lazy(int p, int l, int r, int c) {
	int t = 1;
	if(c == -1) t = 0;
	sum[p] = (r - l + 1) * t;
	pd[p] = c;
}
void pushdown(int p, int l, int r) {
	//pd = 0 -> 无懒标记
	//pd = 1 -> 区间赋值为 1
	//pd = -1 -> 区间赋值为 0
	if(!pd[p]) return;
	int mid = (l + r) >> 1;
	Lazy(p << 1, l, mid, pd[p]);
	Lazy(p << 1 | 1, mid + 1, r, pd[p]);
	pd[p] = 0;
}
void update(int p, int l, int r, int lx, int rx, int c) {
	if(lx > rx) return;
	if(rx < l || r < lx) return;
	if(lx <= l && r <= rx) {
		if(!c) Lazy(p, l, r, -1);
		else Lazy(p, l, r, 1);
		return;
	}
	pushdown(p, l, r);
	int mid = (l + r) >> 1;
	update(p << 1, l, mid, lx, rx, c);
	update(p << 1 | 1, mid + 1, r, lx, rx, c);
	pushup(p);
}
int query(int p, int l, int r, int lx, int rx) {
	//查找 [lx, rx] 中 1 的数量
	if(rx < l || r < lx) return 0;
	if(lx <= l && r <= rx) return sum[p];
	pushdown(p, l, r);
	int ans = 0, mid = (l + r) >> 1;
	ans += query(p << 1, l, mid, lx, rx);
	ans += query(p << 1 | 1, mid + 1, r, lx, rx);
	pushup(p);
	return ans;
}
bool check(int mid) {
	build(1, 1, n, mid);
	ciallo(i, 1, m, 1) {
		int num = query(1, 1, n, l[i], r[i]);//为 1 的数量 
		int len = r[i] - l[i] + 1;
		if(!op[i]) {
			num = len - num;//为 0 的数量 
			update(1, 1, n, l[i], l[i] + num - 1, 0);
			update(1, 1, n, l[i] + num, r[i], 1);
			//把 [l, l + num - 1] 变成 0
			//把 [l + num, r] 变成 1
		}
		else {
			update(1, 1, n, l[i], l[i] + num - 1, 1);
			update(1, 1, n, l[i] + num, r[i], 0);
			//把 [l, l + num - 1] 变成 1
			//把 [l + num, r] 变成 0s	
		}
	}
	if(query(1, 1, n, q, q) == 1) return true;
	return false;
}
void solve() {
	n = read(), m = read();
	ciallo(i, 1, n, 1) a[i] = read();
	ciallo(i, 1, m, 1) {
		op[i] = read();
		l[i] = read();
		r[i] = read();
	} //记录操作 
	
	q = read();
	int l = 1, r = n;
	while(l < r) { 
		int mid = (l + r + 1) >> 1;
		if(check(mid)) l = mid;
		else r = mid - 1;
	}//二分查找 
	std::cout << l << '\n';
}
signed main() {
	int T = 1; 
	while(T--) solve();
	return 0;
}
/*
----------------------
	Writer: 月雩薇嫭 | 
----------------------
*/
```



---

#### 3.5 线段树维护信息的合并

- 区间最大子段和：维护 `sum、pre、suf、best`。合并时 $best=\max(best_L,best_R,suf_L+pre_R)$，另外三个量同步合并；是否允许空子段影响叶子初始化。
- 区间加、区间乘：标记写成仿射变换 $x\mapsto ax+b$。新变换 $(c,d)$ 后作用，合成为 $(ca,cb+d)$，和更新为 $c\cdot sum+d\cdot len$。
- 区间取模：维护区间最大值；若最大值小于模数直接跳过，否则递归到需要修改的位置。复杂度依赖值域缩减与单点赋值次数。
- Segment Tree Beats：区间取最小值维护最大值、严格次大值、最大值个数与区间和；仅在 $max_2<x<max_1$ 时直接降低最大值，否则下探。不能给普通懒标记直接套一个 `min`。
- 隐式线段树：空间按实际开出的节点估算；主席树和动态开点都要独立估计节点数，不能只按原数组长度开。


---

### 4. 单调栈 + 笛卡尔树

#### 4.1 单调栈

求一个数组中，左边和右边最靠近每个$a_i$的$\le a_i/ < a_i/ \ge a_i/ \> a_i$的数的位置在哪

```c++
for(int i = 1; i <= n; i++) {
    while(!st.empty() && a[st.top()] >= a[i]) {//求的是最靠左的 < a[i]的
        //如果a[st.top()]>=a[i]，那么对于j=i+1~n这些位置，如果a[j]>=a[i]，那么答案就该更新为i，而不是st.top()
        //如果a[j]<=a[i]，那更不可能了，因为求的是<a[j]的，而a[st.top()]>=a[i]>=a[j]
        //所以综上，无论如何st.top()在这种情况都该被弹出
        st.pop();
    }
    if(!st.empty()) l[i] = st.top();
    st.push(i);
}
while(!st.empty()) st.pop();//清空栈
for(int i = n; i >= 1; i--) {
    while(!st.empty() && a[st.top()] >= a[i]) {//求的是最靠右的 < a[i]的
        //其余同理
        st.pop();
    }
    if(!st.empty()) r[i] = st.top();//记得这里改成 r
    st.push(i);
}
```



---

#### 4.2 笛卡尔树

**前提：每次操作都需要某个区间的最小/最大值，最好是一个排列**

假设有一个序列，需要满足以下性质：

1. 左儿子节点编号$<$当前节点$<$右儿子节点编号
2. 当前节点权值$<\ or\ >$​左右儿子权值（小根堆 或者 大根堆）

性质：

1. **这样的树建树方式是唯一的**
2. **每个点的左子树的节点编号集合是一个完整的区间**，右子树同理。比如：

```c++
      2
    /  \
   1    3
         \
          4
           \
            5
```

对于$2$来说右子树节点编号的集合为$[2,5]$，左子树节点编号为$[1,2]$

##### 4.2.1 建树方法(以小根堆为例)

节点的权值分别为$p_1\sim p_n$(一个排列)

按照节点编号从$1\sim n$插入。记当前需要插入的是$i$，现在判断到了$u$节点。假如$p_i<p_u$那么说明$i$需要在$u$的上面，令$u=fa_u$，如果$fa_u$不存在，则直接令$i$为根节点。如果$p_i>p_u$说明$i$应该当作$u$的右儿子，而$u$原先的（如果有）右儿子接到$i$的左儿子

```c++
void build() {
    //l[i]代表i的左儿子节点编号
    //r[i]代表i的右儿子节点编号
	int u = 1;//首先插入节点1
	for(int i = 2; i <= n; i++) {
		while(true) {
			if(p[u] > p[i]) {//这里是小根堆，如果是大根堆就改成'<’
				if(!fa[u]) {//如果u是根节点，那么i当作根节点
					fa[u] = i;
					l[i] = u;
					u = i;//状态更新
					break;
				}
				else u = fa[u];//否则继续往上搜
			}
			else {
				int rs = r[u];
				r[u] = i;
				fa[i] = u;
				if(rs) {//如果u有右儿子
					fa[rs] = i;
					l[i] = rs;
				}
				u = i;//状态更新
				break;
			}
		}
	}
}
```

##### 4.2.2 笛卡尔树常见用法

###### 4.2.2.1 树形$dp$

同普通的树形$dp$，只不过这棵树是笛卡尔树







---

### 5. 单调队列

定长窗口最值。队首删过期位置，队尾删不可能再成为答案的位置；每个下标进出一次，$O(n)$。

```cpp
std::vector<int> window_min(const std::vector<int> &a, int k) {
    std::deque<int> q;
    std::vector<int> ans;
    if(k <= 0 || k > (int)a.size()) return ans;
    for(int i = 0; i < (int)a.size(); i++) {
        while(!q.empty() && q.front() <= i - k) q.pop_front();
        while(!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
        if(i + 1 >= k) ans.push_back(a[q.front()]);
    }
    return ans;
}
```

### 6. 树链剖分

树链剖分，把一棵树分解为若干重链，于是可以对链用数据结构维护从而做到维护这棵树

如果只需要单点修改+区间查询，尽量用树状数组维护，否则只能用线段树

#### 6.1 剖分

剖分完成之后，每个点有一个$dfs$序，有以下性质：

1. 每条重链$dfn$连续
2. 每个点的子树的$dfn$序编号都在$[dfn[u],dfn[u]+sz[u]-1]$​内

**注意，$dfs2$开始的时候$ftop$是根节点！即$dfs2(s,s)$而不是$dfs2(s,0)$！！**

```c++
void dfs1(int u, int f) {
	sz[u] = 1;//记录子树大小
	fa[u] = f;//记录father节点
	dep[u] = dep[f] + 1;//记录深度
	int Max = 0;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == f) continue;
		dfs1(v, u);
		if(sz[v] > Max) {
			Max = sz[v];
			son[u] = v;
		}
		sz[u] += sz[v];
	}
}
void dfs2(int u, int ftop) {//ftop:记录当前重链上的根节点 
	dfn[u] = ++idx;
	rk[idx] = u;//rk代表dfn序对应哪个点 
	top[u] = ftop; 
	if(son[u]) dfs2(son[u], ftop);//有重儿子，ftop继承 
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa[u] || v == son[u]) continue;
		//这里改成v!=fa[u]，因为ftop不是fa[u]了
		dfs2(v, v);//其他点，ftop不继承，以自身开头 
	}
	//注意，dfn在每颗子树上也是连续的
	//[ dfn[u],dfn[u]+sz[u]-1 ]代表u的子树 
}
void solve() {
    dfs1(s, 0);
    dfs2(s, s);//注意，这里是dfs2(s, s)!!
}
```

#### 6.2 修改+查询

注意，不加上数据结构维护的时间复杂度，重链向上跳的时间复杂度是$O(logn)$

```c++
void tr_update(int x, int y, int t) {
	//x-y链上所有点权值+t 
    //从x，y不停往上跳，直到跳到在一条重链上
	while(top[x] != top[y]) {
		if(dep[top[x]] < dep[top[y]]) swap(x, y);
		//把x换成 重链根节点 更深的点 
		update(1, 1, n, dfn[top[x]], dfn[x], t);
		//线段树以dfn序建立，所以更新时用dfn序 
		x = fa[top[x]];//每次 让 x=fa[top[x]]，跳到下一条链 
	}//每次跳完之后，所在子树大小至少减半，所以最多logn次跳完
	//当前x，y在同一条重链上
	if(dep[x] > dep[y]) swap(x, y);
	//dep[x] < dep[y]且x，y在一条重链的时候，dfn[x]<dfn[y] 
	update(1, 1, n, dfn[x], dfn[y], t);
}
int tr_query(int x, int y) {
	//求x-y链上所有点权值和 
	int ans = 0;
	while(top[x] != top[y]) {
		if(dep[top[x]] < dep[top[y]]) swap(x, y);
		ans += query(1, 1, n, dfn[top[x]], dfn[x]);
		ans %= mod;
		x = fa[top[x]];
	}
	if(dep[x] > dep[y]) swap(x, y);
	ans += query(1, 1, n, dfn[x], dfn[y]);
	ans %= mod;
	return ans;
}
```

#### 6.3 Code

```c++
#include<bits/stdc++.h>
//#define getchar getchar_unlocked
#define int long long
using namespace std;
const int N = 1e6 + 10, M = 1e9 + 7;
int n, m, mod, r, fa[N], ne[N], to[N], fi[N], num;
int idx, sz[N], son[N], dfn[N], dep[N], rk[N], a[N];
int top[N], tr[N * 2], tag[N * 2];
int read() {
	int x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(ch >= '0' && ch <= '9') {
		x = x * 10 + ch - 48;
		ch = getchar();
	}
	return x * f;
}
void add(int u, int v) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
}
void dfs1(int u, int f) {
	sz[u] = 1;
	fa[u] = f;
	dep[u] = dep[f] + 1;
	int Max = 0;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == f) continue;
		dfs1(v, u);
		if(sz[v] > Max) {
			Max = sz[v];
			son[u] = v;
		}
		sz[u] += sz[v];
	}
}
void dfs2(int u, int ftop) {//ftop:记录当前重链上的根节点 
	dfn[u] = ++idx;
	rk[idx] = u;//rk代表dfn序对应哪个点 
	top[u] = ftop; 
	if(son[u]) dfs2(son[u], ftop);//有重儿子，ftop继承 
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(v == fa[u] || v == son[u]) continue;
		//这里改成v!=fa[u]，因为ftop不是fa[u]了
		dfs2(v, v);//其他点，ftop不继承，以自身开头 
	}
	//注意，dfn在每颗子树上也是连续的
	//[ dfn[u],dfn[u]+sz[u]-1 ]代表u的子树 
}
void pushup(int p) {
	tr[p] = tr[p * 2] + tr[p * 2 + 1];
	tr[p] %= mod;
}
void build(int p, int l, int r) {
	//线段树以dfn序建树
	//因为每条重链的dfn序都是连续的，可以很好的维护 
	//注意，dfn在每颗子树上也是连续的
	//[ dfn[u],dfn[u]+sz[u]-1 ]代表u的子树 
	if(l == r) {
		tr[p] = a[rk[l]];//rk代表dfn序对应哪个点 
		return;
	}
	int mid = (l + r) >> 1;
	build(p * 2, l, mid);
	build(p * 2 + 1, mid + 1, r);
	pushup(p);
}
void Lazy(int p, int l, int r, int t) {
	tr[p] += (r - l + 1) * t;
	tr[p] %= mod;
	tag[p] += t;
	tag[p] %= mod;
}
void pushdown(int p, int l, int r) {
	int mid = (l + r) >> 1;
	Lazy(p * 2, l, mid, tag[p]);
	Lazy(p * 2 + 1, mid + 1, r, tag[p]);
	tag[p] = 0;
}
void update(int p, int l, int r, int x, int y, int t) {
	if(y < l || r < x) return;
	pushdown(p, l, r);
	if(x <= l && r <= y) {
		Lazy(p, l, r, t);
		return; 
	}
	int mid = (l + r) >> 1;
	update(p * 2, l, mid, x, y, t);
	update(p * 2 + 1, mid + 1, r, x, y, t);
	pushup(p);
}
int query(int p, int l, int r, int x, int y) {
	if(y < l || r < x) return 0;
	pushdown(p, l, r);
	if(x <= l && r <= y) return tr[p];
	int mid = (l + r) >> 1;
	int ans = query(p * 2, l, mid, x, y);
	ans = (ans + query(p * 2 + 1, mid + 1, r, x, y)) % mod;
	return ans;
}
void op1(int x, int y, int t) {
	//x-y链上所有点权值+t 
	while(top[x] != top[y]) {
		if(dep[top[x]] < dep[top[y]]) swap(x, y);
		//把x换成 重链根节点 更深的点 
		update(1, 1, n, dfn[top[x]], dfn[x], t);
		//线段树以dfn序建立，所以更新时用dfn序 
		x = fa[top[x]];//每次 让 x=fa[top[x]]，跳到下一条链 
	}//每次跳完之后，所在子树大小至少减半，所以最多logn次跳完
	//当前x，y在同一条重链上
	if(dep[x] > dep[y]) swap(x, y);
	//dep[x] < dep[y]且x，y在一条重链的时候，dfn[x]<dfn[y] 
	update(1, 1, n, dfn[x], dfn[y], t);
}
int op2(int x, int y) {
	//求x-y链上所有点权值和 
	int ans = 0;
	while(top[x] != top[y]) {
		if(dep[top[x]] < dep[top[y]]) swap(x, y);
		ans += query(1, 1, n, dfn[top[x]], dfn[x]);
		ans %= mod;
		x = fa[top[x]];
	}
	if(dep[x] > dep[y]) swap(x, y);
	ans += query(1, 1, n, dfn[x], dfn[y]);
	ans %= mod;
	return ans;
}
//注意，dfn在每颗子树上也是连续的
//[ dfn[u],dfn[u]+sz[u]-1 ]代表u的子树 
void op3(int x, int t) {
	update(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, t);
	//x的子树所有点权值+t 
} 
int op4(int x) {
	//求x子树所有点权值 
	int ans = 0;
	ans = query(1, 1, n, dfn[x], dfn[x] + sz[x] - 1);
	return ans;
}
void solve() {
	n = read(), m = read(), r = read(), mod = read();
	for(int i = 1; i <= n; i++) {
		a[i] = read();
		a[i] %= mod;
	}
	for(int i = 1; i < n; i++) {
		int u = read(), v = read();
		add(u, v); add(v, u);
	}
	dfs1(r, 0);
	dfs2(r, r);//注意这里是r,r ！
	build(1, 1, n);
	for(int i = 1; i <= m; i++) {
		int op = read();
		if(op == 1) {
			int x = read(), y = read(), z = read();
			op1(x, y, z);
		} 
		else if(op == 2) {
			int x = read(), y = read();
			cout << op2(x, y) << '\n';
		}
		else if(op == 3) {
			int x = read(), y = read();
			op3(x, y);
		}
		else {
			int x = read();
			cout << op4(x) << '\n';
		}
	}
}
signed main() {
	int T = 1;
	while(T--) solve();
	return 0;
}

/*

*/
```



---

### 7. 主席树（可持久化线段树，区间第k大）

**主席树：静态区间前$k$大**

**平衡树：动态维护前$k$大**

---

#### 7.1 主席树完整模板

离散化后维护值域 $[1,V]$。`root[i]` 存前 $i$ 个数的频数，区间 $[l,r]$ 就是两个版本的差。查询时比较左右两版本的左子树频数差，决定第 $k$ 小在哪一边。

每插入一个值只复制根到叶子的节点，建树 $O(n\log V)$ 时间、空间；单次查询 $O(\log V)$。下面返回离散化后的排名，原值用离散数组还原。

```cpp
struct PersistentTree {
    struct Node { int l = 0, r = 0, sum = 0; };
    std::vector<Node> tr;
    std::vector<int> root;
    int V;
    PersistentTree(int n, int V) : tr(1), root(n + 1), V(V) {}
    int insert(int old, int l, int r, int x) {
        Node copy = tr[old];
        int p = tr.size();
        tr.push_back(copy);
        tr[p].sum++;
        if(l == r) return p;
        int mid = (l + r) / 2;
        if(x <= mid) tr[p].l = insert(tr[old].l, l, mid, x);
        else tr[p].r = insert(tr[old].r, mid + 1, r, x);
        return p;
    }
    void append(int i, int x) { // 1<=i<=n，1<=x<=V
        root[i] = insert(root[i - 1], 1, V, x);
    }
    int kth(int x, int y, int l, int r, int k) {
        if(l == r) return l;
        int cnt = tr[tr[y].l].sum - tr[tr[x].l].sum;
        int mid = (l + r) / 2;
        if(k <= cnt) return kth(tr[x].l, tr[y].l, l, mid, k);
        return kth(tr[x].r, tr[y].r, mid + 1, r, k - cnt);
    }
    int query(int l, int r, int k) { // 1<=k<=r-l+1
        return kth(root[l - 1], root[r], 1, V, k);
    }
};
```

同样可以求区间内小于某值的数量、前 $k$ 小之和：节点再维护值的总和，向右走时加上整棵左子树的和。


---

### 8. 平衡树（第k大）

**主席树：静态区间前$k$大**

**平衡树：动态维护前$k$大**

---

#### 8.1 FHQ Treap

动态多重集合，支持插入、删一个、排名、第 $k$ 小。按值分裂，按随机优先级合并；期望单次 $O(\log n)$。重复值各占一个节点。

`split(p,x)` 分成 $\le x$ 与 $>x$ 两棵树。合并要求左树所有值不大于右树所有值。排名定义为“小于 $x$ 的数量加一”。

```cpp
struct FHQTreap {
    struct Node {
        int l = 0, r = 0, val = 0, sz = 0;
        unsigned long long pri = 0;
    };
    std::vector<Node> tr = std::vector<Node>(1);
    std::mt19937_64 rng{123456789};
    int root = 0;
    void pull(int p) { tr[p].sz = tr[tr[p].l].sz + tr[tr[p].r].sz + 1; }
    int make(int x) {
        Node t;
        t.val = x; t.sz = 1; t.pri = rng();
        tr.push_back(t);
        return tr.size() - 1;
    }
    std::pair<int, int> split(int p, int x) {
        if(!p) return {0, 0};
        if(tr[p].val <= x) {
            auto [a, b] = split(tr[p].r, x);
            tr[p].r = a; pull(p);
            return {p, b};
        }
        auto [a, b] = split(tr[p].l, x);
        tr[p].l = b; pull(p);
        return {a, p};
    }
    int merge(int a, int b) {
        if(!a || !b) return a + b;
        if(tr[a].pri > tr[b].pri) {
            tr[a].r = merge(tr[a].r, b);
            pull(a); return a;
        }
        tr[b].l = merge(a, tr[b].l);
        pull(b); return b;
    }
    void insert(int x) {
        int p = make(x);
        auto [a, b] = split(root, x);
        root = merge(merge(a, p), b);
    }
    void erase(int x) {
        auto [a, b] = split(root, x);
        // a 中最大值若等于 x，删除其中一个；不使用 x-1，避免下溢
        int p = a;
        while(p && tr[p].r) p = tr[p].r;
        if(p && tr[p].val == x) a = erase_max(a);
        root = merge(a, b);
    }
    int erase_max(int p) {
        if(!tr[p].r) return tr[p].l;
        tr[p].r = erase_max(tr[p].r);
        pull(p); return p;
    }
    int rank(int x) {
        int p = root, ans = 1;
        while(p) {
            if(tr[p].val < x) {
                ans += tr[tr[p].l].sz + 1;
                p = tr[p].r;
            } else p = tr[p].l;
        }
        return ans;
    }
    int kth(int k) { // 1<=k<=tr[root].sz
        int p = root;
        while(p) {
            int cnt = tr[tr[p].l].sz;
            if(k == cnt + 1) return tr[p].val;
            if(k <= cnt) p = tr[p].l;
            else { k -= cnt + 1; p = tr[p].r; }
        }
        throw std::out_of_range("kth");
    }
};
```

前驱：严格小于 $x$ 的最大值；后继：严格大于 $x$ 的最小值，沿二叉搜索树直接找。不存在时单独返回标记。

维护序列时改成**按子树大小分裂**，分出前 $k$ 个节点；区间翻转先拆成三段，中段交换左右儿子、翻转标记异或 $1$。分裂、合并下探前都要 `push`。


---

### 9. 树套树

#### 9.1 树状数组套树状数组（二维/三维偏序问题）

需要求满足以下条件的最大值：

$x_j\le x_i$ 且 $y_j \le y_i$ 且 $j<i$ 的最大的 $f_j$​

然后每次插入 $(x_i,y_i,f_i)$

```c++
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e18;   // 如果 dp 可能为负或很大，改成 long long 和 -1e18

struct BIT2D {
    int n;
    vector<vector<int>> ys, bit;

    BIT2D(int n = 0) : n(n), ys(n + 1), bit(n + 1) {}

    // 离线建树：xr, yr 是离散化后的坐标，范围 1..n 和 1..m
    void build(const vector<int>& xr, const vector<int>& yr) {
        int m = xr.size();
        for (int i = 0; i < m; ++i) {
            for (int x = xr[i]; x <= n; x += x & -x) {
                ys[x].push_back(yr[i]);
            }
        }
        for (int i = 1; i <= n; ++i) {
            auto& v = ys[i];
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
            bit[i].assign(v.size() + 1, -INF);
        }
    }

    // 在 (x, y) 位置插入值 val，维护最大值
    //注意，插入的数一定是要在主代码中x、y、xs和ysAll中出现过的才行，不然会插入无效
    void add(int x, int y, int val) {
        for (int i = x; i <= n; i += i & -i) {
            int p = lower_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin() + 1;
            for (int j = p; j < (int)bit[i].size(); j += j & -j) {
                bit[i][j] = max(bit[i][j], val);
            }
        }
    }

    // 查询 x' <= x 且 y' <= y 的最大值
    int ask(int x, int y) {
        int res = -INF;
        for (int i = x; i > 0; i -= i & -i) {
            int p = upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin();
            for (int j = p; j > 0; j -= j & -j) {
                res = max(res, bit[i][j]);
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> x(n), y(n), dp(n);
    vector<int> xs, ysAll;

    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i] >> dp[i];
        xs.push_back(x[i]);
        ysAll.push_back(y[i]);
    }

    // 离散化 x和 y
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ysAll.begin(), ysAll.end());
    ysAll.erase(unique(ysAll.begin(), ysAll.end()), ysAll.end());
    vector<int> xr(n), yr(n);
    for (int i = 0; i < n; ++i) {
        xr[i] = lower_bound(xs.begin(), xs.end(), x[i]) - xs.begin() + 1;
        yr[i] = lower_bound(ysAll.begin(), ysAll.end(), y[i]) - ysAll.begin() + 1;
    }

    BIT2D bit(xs.size());//初始化
    bit.build(xr, yr);//一定要记得初始化

    for (int i = 0; i < n; ++i) {
        // 先查询之前插入的点中满足 xj <= xi, yj <= yi 的最大 dpj
        int best = bit.ask(xr[i], yr[i]);

        // 如果不存在满足条件的点，best == -INF
        // 你可以在这里用 best 计算当前 dp，例如：
        // dp[i] = max(dp[i], best + 1);

        // 再把当前点插入
        bit.add(xr[i], yr[i], dp[i]);
        //注意，插入的xr和yr一定是要在x、y、xs和ysAll中出现过的才行，不然会插入无效

        cout << best << '\n';   // 输出查询结果
    }

    return 0;
}
```







---

#### 9.2 树状数组套动态开点线段树

动态单点修改、区间第 $k$ 小。外层树状数组按位置，内层线段树存值域频数。修改位置 $p$ 时，把旧值减一、新值加一；查询 $[l,r]$ 用两个前缀的根集合相减。

每层同时统计所有左儿子的频数差，再统一向左或向右。单次修改、查询 $O(\log n\log V)$；空间按修改次数估计，最坏 $O((n+q)\log n\log V)$。所有可能修改的值可先统一离散化。

```cpp
struct BITSegmentTree {
    struct Node { int l = 0, r = 0, sum = 0; };
    int n, V;
    std::vector<int> root;
    std::vector<Node> tr;
    BITSegmentTree(int n, int V) : n(n), V(V), root(n + 1), tr(1) {}
    int change(int p, int l, int r, int x, int v) {
        if(!p) { p = tr.size(); tr.push_back(Node()); }
        tr[p].sum += v;
        if(l == r) return p;
        int mid = (l + r) / 2;
        if(x <= mid) tr[p].l = change(tr[p].l, l, mid, x, v);
        else tr[p].r = change(tr[p].r, mid + 1, r, x, v);
        return p;
    }
    void add(int p, int x, int v) { // 1<=p<=n，1<=x<=V
        for(int i = p; i <= n; i += i & -i)
            root[i] = change(root[i], 1, V, x, v);
    }
    int kth(int L, int R, int k) { // 区间非空，k 合法
        std::vector<int> a, b;
        for(int i = L - 1; i; i -= i & -i) a.push_back(root[i]);
        for(int i = R; i; i -= i & -i) b.push_back(root[i]);
        int l = 1, r = V;
        while(l < r) {
            int cnt = 0, mid = (l + r) / 2;
            for(int p : b) cnt += tr[tr[p].l].sum;
            for(int p : a) cnt -= tr[tr[p].l].sum;
            bool left = k <= cnt;
            if(left) r = mid;
            else { l = mid + 1; k -= cnt; }
            for(int &p : a) p = left ? tr[p].l : tr[p].r;
            for(int &p : b) p = left ? tr[p].l : tr[p].r;
        }
        return l;
    }
};
```


---

## 三. 动态规划（DP）

### 1. DP 常见套路

**忠告：如果发现思路很混乱，那一般都是状态弄错了，记得及时止损**

以下我会列出见过的比较常用的套路：

| 1. $f_{i,j}$ 或者 $f_i$ 表示从假设 **以 $i,j$ 结尾**（$1\sim i\ \ and\ \ 1\sim j$）的最优解（$i/j$ 也可以代表体积，价值等） |
| ------------------------------------------------------------ |
| 2. $f_{i,j}$ 表示 **从 $1\sim i$ 中选取 $j$ 个** 的最优解（$j$ 也可以代表体积，价值等） |
| 3. $f_{i,j}$ 表示 **区间 $[i,j]$** 的最优解                  |
| 4. **树形 $DP$**：$f_{i,j}$ 表示从 $i$ 的子树选 $j$ 个的最优解(或者表示在$i$的叶子结点中选$j$个的最优解) |
| 5. **状压 $DP$**：$f_i$ 表示状态为 $i$ 时候的最优解          |
| 6. $f_{i,j...}$代表状态为$i,j,...$的时候，是否满足某种状态($f$为$bool$变量) |
| 7. 如果$n$很大，可以考虑矩阵快速幂加速，参见矩阵快速幂章节   |
|                                                              |
|                                                              |
|                                                              |

**注意，如果转移方程为：$f_i=f_{i-x}$​之类的，要从大往小搜，这样才能保证次序性！！**





---

#### 1.1 状态设计与转移

- 先确定 $f$ 表示“恰好”还是“不超过”、前缀还是以某点结尾；只记录会影响后续选择的信息。
- 最值、可行性、方案数分别用 $\min/\max$、或、加法合并。计数先确定一次方案会从几个前驱转移过来。
- 多维状态先估状态数，再乘每个状态的转移代价；记忆化搜索还要计算实际访问了多少状态。
- 记录前驱可以恢复方案；最优值相同时，字典序、选择次数等要求要一起处理。

### 2. 背包 DP 及进阶

设容量为 `W`，第 `i` 件物品重量为 `wt[i]`、价值为 `val[i]`。通常用一维数组 `dp[j]` 表示容量不超过 `j` 时能取得的最大价值。

#### 2.1 常见初始化与变形

- **不超过容量的最大价值**：如上，`dp` 全部初始化为 0，表示可以留空。
- **恰好装满容量 W**：初始化 `dp[0] = 0`，其余设为负无穷；转移前确认前驱状态可达，答案看 `dp[W]`。否则“装不满”的状态会被误当成有效答案。
- **求方案数**：把 `max` 改成累加，`dp[0] = 1`；01 背包仍倒序，完全背包仍正序。
- 价值或答案可能较大时用 `long long`；重量通常为正。若题目要求恰好达到某重量、最小价值或方案数，先重新确认状态含义与初始化。





---

#### 2.2 先记住遍历方向

- **01 背包**：每件物品最多选一次，容量 **从大到小**。
- **完全背包**：每件物品可以选多次，容量 **从小到大**。
- **多重背包**：每件最多选 `cnt[i]` 次；常用二进制拆分，拆出的每组按 01 背包处理。

方向决定了本轮能否重复使用当前物品，是最容易写错的地方。

#### 2.3 01 背包

状态转移：`dp[j] = max(dp[j], dp[j - wt[i]] + val[i])`。倒序遍历，确保 `dp[j-wt[i]]` 还没有使用当前物品更新。

```cpp
vector<long long> zeroOneKnapsack(
    int W, const vector<int>& wt, const vector<long long>& val
) {
    vector<long long> dp(W + 1, 0);  // 容量不超过 j；允许一个都不选
    for (int i = 0; i < (int)wt.size(); ++i) {
        for (int j = W; j >= wt[i]; --j) {
            dp[j] = max(dp[j], dp[j - wt[i]] + val[i]);
        }
    }
    return dp;
}
```

#### 2.4 完全背包

转移式相同，但正序遍历。这样本轮刚更新的 `dp[j-wt[i]]` 可以继续使用当前物品。

```cpp
vector<long long> completeKnapsack(
    int W, const vector<int>& wt, const vector<long long>& val
) {
    vector<long long> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); ++i) {
        for (int j = wt[i]; j <= W; ++j) {
            dp[j] = max(dp[j], dp[j - wt[i]] + val[i]);
        }
    }
    return dp;
}
```

#### 2.5 多重背包（二进制拆分）

把数量 `cnt[i]` 拆成若干组，例如 13 件拆成 1、2、4、6 件。每组视为一件新物品，重量和价值分别乘组内件数，再做 01 背包。复杂度约为 `O(W * Σlog(cnt[i]))`。

```cpp
vector<long long> boundedKnapsack(
    int W, const vector<int>& wt, const vector<long long>& val,
    const vector<int>& cnt
) {
    vector<long long> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); ++i) {
        for (int k = 1, left = cnt[i]; left > 0; k <<= 1) {
            int take = min(k, left);
            int w = wt[i] * take;
            long long v = val[i] * take;
            for (int j = W; j >= w; --j) {
                dp[j] = max(dp[j], dp[j - w] + v);
            }
            left -= take;
        }
    }
    return dp;
}
```

#### 2.6 多重背包：单调队列优化

重量 $w>0$、价值 $v$、数量 $c\ge0$。按容量模 $w$ 分组，设容量为 $r+kw$：

$$f_{r+kw}=kv+\max_{\max(0,k-c)\le t\le k}(old_{r+tw}-tv).$$

维护长度不超过 $c+1$ 的滑动最大值。每件物品 $O(W)$，下面状态表示“不超过容量的最大价值”。

```cpp
void bounded_item(std::vector<int> &f, int w, int v, int c) {
    int W = (int)f.size() - 1;
    std::vector<int> old = f;
    for(int r = 0; r < w && r <= W; r++) {
        std::deque<int> q;
        auto value = [&](int t) { return old[r + t * w] - t * v; };
        for(int k = 0; r + k * w <= W; k++) {
            while(!q.empty() && q.front() < k - c) q.pop_front();
            while(!q.empty() && value(q.back()) <= value(k)) q.pop_back();
            q.push_back(k);
            f[r + k * w] = value(q.front()) + k * v;
        }
    }
}
```

恰好装满时需保留不可达状态，并跳过不可达候选。

#### 2.7 分组背包

**分组背包：**每组最多选一个。组在最外层，容量倒序，同组物品放在容量循环内；更直接的是用上一组的数组转移，保证同组不串用。要求恰选一个时，新数组先置为不可达，不能保留“不选”。

##### 2.7.1 分组背包模板

每组最多选一个，容量不超过 $W$；`groups[i]` 存该组物品的 `{重量, 价值}`。转移只读上一组，$O(W\sum |group_i|)$。

```cpp
int grouped_knapsack(int W, const std::vector<std::vector<std::pair<int, int>>> &groups) {
    std::vector<int> f(W + 1);
    for(const auto &group : groups) {
        std::vector<int> g = f; // 允许整组不选
        for(auto [w, v] : group)
            for(int j = w; j <= W; j++)
                g[j] = std::max(g[j], f[j - w] + v);
        f.swap(g);
    }
    return f[W];
}
```




---

### 3. 树形 DP 及优化

顾名思义，在树上进行的$DP$叫树形$DP$，一般通过$DFS$​进行。

#### 3.1 常见树形状态

- 树上独立集：$f_{u,0}=\sum\max(f_{v,0},f_{v,1})$，$f_{u,1}=w_u+\sum f_{v,0}$。
- 树上匹配：记录 $u$ 是否已与儿子匹配；最多选一条这样的边，不能把每个儿子的“选边收益”全部相加。

**点覆盖：**每条边至少有一个端点被选。$g_{u,0}=\sum g_{v,1}$，$g_{u,1}=w_u+\sum\min(g_{v,0},g_{v,1})$。

下面同时求最大权独立集、最小权点覆盖。节点 $0\sim n-1$，输入为一棵树，$O(n)$；空集允许，所有权值和不溢出。

```cpp
std::pair<int, int> tree_vertex_dp(const std::vector<std::vector<int>> &g,
                                    const std::vector<int> &w) {
    int n = g.size();
    if(n == 0) return {0, 0};
    std::vector<int> fa(n, -1), order{0};
    fa[0] = 0;
    for(int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for(int v : g[u]) if(v != fa[u]) {
            fa[v] = u;
            order.push_back(v);
        }
    }
    std::vector<std::array<int, 2>> f(n), h(n);
    for(int i = n - 1; i >= 0; i--) {
        int u = order[i];
        f[u][1] = h[u][1] = w[u];
        for(int v : g[u]) if(fa[v] == u) {
            f[u][0] += std::max(f[v][0], f[v][1]);
            f[u][1] += f[v][0];
            h[u][0] += h[v][1];
            h[u][1] += std::min(h[v][0], h[v][1]);
        }
    }
    return {std::max(f[0][0], f[0][1]), std::min(h[0][0], h[0][1])};
}
```

父节点是否被选确定后，各儿子子树相互独立，因此可以分别取最优再相加。

#### 3.2 树上背包与合并复杂度

树型dp转移的时候，如果出现以下或者类似情况：

$f_{u,i+j}=max(f_{u,i} + f_{v,j})$​

实际的时间复杂度是 $O(n^2)$​ 的！！

代码如下：

```c++
siz[u] = 1;
for(int i = fi[u]; i; i = ne[i]) {
    int v = to[i]; if(v == fa) continue;
    dfs(v, u);
    for(int j = siz[u]; j >= 0; j--) {
        for(int k = 0; k <= siz[v]; k++) {
            f[u][j + k] = std::max(f[u][j + k], f[u][j] + f[v][k]);
        }
    }
    //这样保证了每两对点只处理过一次（可以想象j和k的循环其实是在枚举子树的点对，总数不会超过O(n^2)）
    siz[u] += siz[v];//注意！一定要把siz[u]+=siz[v]放到下面，否则时间复杂度会退化为O(n^3)！！！
}
```

#### 3.3 树形 DP 的优化方向

- 子树合并：循环上界用已经合并的实际大小；按个数、按容量的复杂度分别估计。
- 深度数组转移：保留最长儿子的数组，考虑长链剖分；按子树维护可合并信息，考虑启发式合并、DSU on Tree。
- 带修改的树形转移：若能写成小矩阵合并，考虑树链剖分维护动态 DP；矩阵中的不可达项不能直接参与普通加法。
- 只涉及少量关键点：原树路径贡献可以压缩时，考虑虚树 DP。





---

### 4. 换根 DP

把“根在父亲这一侧”的贡献传给儿子，避免每个根重算。常见写法：第一遍算子树，第二遍算子树外；合并不可逆时用前后缀，取最大值时保留最大、次大及来源。

#### 4.1 换根时排除一个儿子

把沿边 $v\to u$ 传来的信息记为 $m_{v\to u}$。求 $u\to v$ 时，合并 $u$ 自身与其余邻居的信息，再通过边 $uv$ 转换。

- 和、异或等可逆贡献：从总贡献中直接去掉 $v$。
- 最大值：维护最大、次大及来源；相同最大值的来源也要区分。
- 只满足结合律：为每个邻接表求前后缀，$O(1)$ 排除一个邻居；不满足交换律时保留合并顺序。

两遍处理每条有向边各一次；单次合并、转换为 $O(1)$ 时，总复杂度 $O(n)$。




---

### 5. 状压 DP

是不是状压$DP$其实很好分辨

如果碰到某个值$n\le20$之类的，非常小，$90\%$概率是状压

状压有两种情况

#### 5.1 按状态枚举

如果发现所有状态都会用到($2^n$个状态都会用到，没有不用的)，那么外层**必须枚举状态数**

`````
for(int i = 0; i < (1 << n); i++) {
	....
}

`````

#### 5.2 按转移生成状态

如果发现**下一层状态是由这一层推出来的**，那么就用队列储存状态，而且第一次访问的就是最佳答案

`````
queue<int> q;
q.push(initial_mask);
dp[initial_mask] = 0;//初始状态

while (!q.empty()) {
    int mask = q.front(); q.pop();
    for (int i = 0; i < n; ++i) {
        if (!(mask & (1 << i))) {
            if(...) q.push(...)
        }
    }
}
`````

#### 5.3 访问集合与 Hamilton 路径

- **访问集合：**$f_{S,v}$ 表示访问集合恰为 $S$、最后在 $v$，沿边加入新点。Hamilton 路径通常 $O(n^22^n)$。

无边记为 `INF`，起点固定为 $0$，求经过所有点恰好一次的最短路；无解返回 `INF`。所有有限代价及其转移和须在 $(-INF,INF)$ 内。

```cpp
int hamilton_path(const std::vector<std::vector<int>> &w) {
    int n = w.size();
    if(n == 0) return 0;
    const int INF = (1LL << 60);
    int states = 1LL << n;
    std::vector<int> f(states * n, INF);
    f[n] = 0; // f[1][0]
    for(int s = 1; s < states; s++) {
        if(!(s & 1)) continue;
        for(int v = 0; v < n; v++) {
            if(!(s >> v & 1) || f[s * n + v] == INF) continue;
            for(int u = 0; u < n; u++) {
                if((s >> u & 1) || w[v][u] == INF) continue;
                int &next = f[(s | (1LL << u)) * n + u];
                next = std::min(next, f[s * n + v] + w[v][u]);
            }
        }
    }
    int ans = INF;
    for(int v = 0; v < n; v++) ans = std::min(ans, f[(states - 1) * n + v]);
    return ans;
}
```

按访问点数递增，所有前驱已经算出。空间 $O(n2^n)$；`int` 为 64 位时，$n=20$ 的主数组约占 $160$ MiB。

#### 5.4 集合划分与对称去重
- **集合划分：**$f_S=\min_{\varnothing\ne T\subseteq S}(cost_T+f_{S\setminus T})$，通常 $O(3^n)$。无序分组固定每次选包含 $S$ 最低位的 $T$，避免重复。


如果一次性要选多个，那么有一种很好的优化方法

假设当前二进制为 $now$，因为无论如何最低位的 $0$ 一定会在某时刻被选上，$$所以不妨固定 $now$ 的时候第一个选择的就选最低位为 $0$ 的位$$

然后剩下的按照顺序来选，可以极大的优化







---

枚举非空子集可写 `for(int t = s; t; t = (t - 1) & s)`。所有状态一起枚举的总次数为 $3^n-2^n$；固定某个元素所在组，只适用于分组之间没有顺序的情况。

#### 5.5 轮廓线 DP
- **轮廓线：**按格子推进，只保留已处理与未处理部分的边界状态；多米诺覆盖记录哪些格子已被前面的骨牌占用。宽度决定状态数。

**例：用 $1\times2$ 骨牌铺满 $n\times m$ 矩形。**入状态记录被上一行竖骨牌占用的位置，出状态记录伸向下一行的位置；横放占连续两格，竖放在出状态记一位。

```cpp
int domino_tilings(int n, int m, int mod = 1000000007) {
    if(n == 0 || m == 0) return 1 % mod;
    if(n > m) std::swap(n, m);
    int rows = m, width = n;
    if((rows & 1) && (width & 1)) return 0;
    int states = 1LL << width;
    std::vector<std::vector<int>> trans(states);
    for(int in = 0; in < states; in++) {
        std::function<void(int, int)> dfs = [&](int pos, int out) {
            if(pos == width) { trans[in].push_back(out); return; }
            if(in >> pos & 1) { dfs(pos + 1, out); return; }
            dfs(pos + 1, out | (1LL << pos)); // 竖放，延伸到下一行
            if(pos + 1 < width && !(in >> (pos + 1) & 1)) dfs(pos + 2, out);
        };
        dfs(0, 0);
    }
    std::vector<int> f(states), g(states);
    f[0] = 1 % mod;
    for(int row = 0; row < rows; row++) {
        std::fill(g.begin(), g.end(), 0);
        for(int in = 0; in < states; in++)
            for(int out : trans[in]) g[out] = (g[out] + f[in]) % mod;
        f.swap(g);
    }
    return f[0]; // 最后一行不能留下伸出的骨牌
}
```

宽度取较小的一维，适合窄矩形。设合法入/出状态对共 $T$ 个，预处理 $O(3^{width})$，转移 $O(rows\cdot T)$，空间 $O(T+2^{width})$。`mod` 为正，模加不溢出；有障碍时还要限制每行的占用位置。

#### 5.6 SOS DP：子集与超集变换
- **SOS DP：**求全部子集的和，下面为 $F_S=\sum_{T\subseteq S}a_T$，$O(n2^n)$。

```cpp
std::vector<int> subset_sum_transform(std::vector<int> f, int n) {
    for(int i = 0; i < n; i++)
        for(int s = 0; s < (1LL << n); s++)
            if(s >> i & 1) f[s] += f[s ^ (1LL << i)];
    return f;
}
```

逆变换把 `+=` 改成 `-=`。超集和则从没有该位的状态加上有该位的状态。集合卷积还需按集合大小分层，不能直接把两个 SOS 结果逐项相乘当作不交并卷积。


---



### 6. 其他常见 DP

#### 6.1 序列 DP：LIS 与 LCS

严格 LIS 维护“长度为 $i$ 的递增子序列的最小末尾”，用 `lower_bound`；非降子序列用 `upper_bound`。$O(n\log n)$，这个数组本身未必是一条实际子序列，恢复方案要记前驱。

```cpp
int lis(const std::vector<int> &a) {
    std::vector<int> d;
    for(int x : a) {
        auto it = std::lower_bound(d.begin(), d.end(), x);
        if(it == d.end()) d.push_back(x);
        else *it = x;
    }
    return d.size();
}
```

LCS：$a_i=b_j$ 时由 $f_{i-1,j-1}+1$ 转移，否则取 $\max(f_{i-1,j},f_{i,j-1})$，$O(nm)$。两序列是相同元素的排列时，把第一个序列映射到第二个序列的位置，转成 LIS；有重复值时不能直接一对一映射。

##### 6.1.1 LCS 滚动数组

```cpp
int lcs(const std::vector<int> &a, const std::vector<int> &b) {
    std::vector<int> f(b.size() + 1);
    for(int x : a) {
        int diagonal = 0;
        for(int j = 1; j <= (int)b.size(); j++) {
            int old = f[j];
            if(x == b[j - 1]) f[j] = diagonal + 1;
            else f[j] = std::max(f[j], f[j - 1]);
            diagonal = old; // 下一格的左上角
        }
    }
    return f[b.size()];
}
```

时间 $O(nm)$、空间 $O(m)$；需要恢复公共子序列时，保留决策或使用分治恢复。

#### 6.2 网格 DP

##### 6.2.1 求路径方案

每次能向下或者向右，初始在(1,1)最后要到(n,m)

```c++
for(int i = 1; i <= n; i++) {
    for(int j = 1; j <= m; j++) {
        if(i == 1 || j == 1) {
            f[i][j] = 1;
            continue;
        }
        f[i][j] = f[i - 1][j] + f[j - 1][i];
    }
}
```

**其实$f_{i,j}=C_{i+j-2}^{i-1}$**

##### 6.2.2 网格有障碍物

问题同上，新增了$k$个障碍物不能经过，求总方案数

###### 6.2.2.1 Method 1

当$O(N*M)$比较小的时候，直接暴力$DP$

```c++
for(int i = 1; i <= n; i++) {
    for(int j = 1; j <= m; j++) {
        if(vis[i][j]) {//有障碍物，且优先级高于判断(1,1)这个点
            f[i][j] = 0;
            continue;
        }
        if(i == 1 && j == 1) {//在判断障碍物下面
            f[i][j] = 1;
            continue;
        }
        f[i][j] = f[i - 1][j] + f[i][j - 1];
    }
}
```

###### 6.2.2.2 Method 2

当$O(N*M)$比较大，而$O(K^2)$比较小的时候，可以用容斥+$DP$​来完成

令$f_i$为起点到第$i$​个障碍物的方案数

**注意，如果有重复点需要特别判断，本代码没有特别判断**

```c++
void solve() {
	n = read(), m = read(), k = read();
	std::vector<std::pair<int, int>> v;
	for(int i = 1; i <= k; i++) {
		int x = read(), y = read();
		v.push_back({x, y});
		if((x == 1 && y == 1) || (x == n && y == m)) {
			std::cout << 0;
			return;
		}
	}
	v.push_back({n, m});//一定要把终点push进去，这样算出来才是对的，终点不是(n,m)的话这里要改
	std::sort(v.begin(), v.end());//自动先按照x升序排序，再按照y升序排序 
	for(int i = 0; i < v.size(); i++) {
		int dx = v[i].first - 1, dy = v[i].second - 1;//注意，如果初始点不是(1,1)这里就要改
		//(1,1)到当前点的方案，无果无障碍 
		f[i] = C(dx + dy, dx);
		for(int j = 0; j < i; j++) {
			if(v[j].second > v[i].second) continue;
			//必须满足j在i的左上角，x经过排序已经自动满足了 
			dx = v[i].first - v[j].first;
			dy = v[i].second - v[j].second;
			f[i] = (f[i] - f[j] * C(dx + dy, dy) % mod + mod) % mod;
			//f[i]减去j到i的所有方案数 
		}
	}
	std::cout << f[v.size() - 1];//最后一个点是(n,m)，所以直接输出 
}
```





---

#### 6.3 区间 DP

先枚举长度，再枚举左端点、分界点。合并石子：

$$f_{l,r}=\min_{l\le k<r}(f_{l,k}+f_{k+1,r})+s_r-s_{l-1},\qquad f_{i,i}=0.$$

```cpp
int merge_stones(const std::vector<int> &a) {
    int n = a.size();
    if(n == 0) return 0;
    const int INF = (1LL << 62);
    std::vector<int> s(n + 1);
    std::vector<std::vector<int>> f(n, std::vector<int>(n, INF));
    for(int i = 0; i < n; i++) { s[i + 1] = s[i] + a[i]; f[i][i] = 0; }
    for(int len = 2; len <= n; len++)
        for(int l = 0; l + len <= n; l++) {
            int r = l + len - 1;
            for(int k = l; k < r; k++)
                f[l][r] = std::min(f[l][r], f[l][k] + f[k + 1][r] + s[r + 1] - s[l]);
        }
    return f[0][n - 1];
}
```

$O(n^3)$ 时间、$O(n^2)$ 空间。环形区间复制一遍，只计算长度不超过 $n$ 的区间，答案枚举起点。

##### 6.3.1 其他常见区间状态

- 两端选择：由 $[l+1,r]$、$[l,r-1]$ 转移；双方最优时，常令 $f_{l,r}$ 为当前选手相对另一人的最大得分差。
- 枚举最后一次操作：固定最后消去/合并的位置，让剩余部分相互独立；不要默认“最后一步”和“第一步”的状态相同。
- 代价依赖区间总和时先做前缀和；满足 Knuth 的条件后再缩小分界点范围。

#### 6.4 数位 DP

求 $[L,R]$ 先写成 $F(R)-F(L-1)$。状态只保留影响后缀的信息；`tight` 表示贴着上界，`lead` 表示尚未出现有效数字。前导零是否参与计数由题意决定。

**例：相邻数位不同的非负整数个数。**$0$ 算一个合法数；`last=10` 表示前导零状态，只缓存不受上界限制的状态。

```cpp
int count_no_adjacent(int n) {
    if(n < 0) return 0;
    std::string s = std::to_string(n);
    int memo[20][11];
    std::memset(memo, -1, sizeof(memo));
    std::function<int(int, int, bool)> dfs = [&](int pos, int last, bool tight) -> int {
        if(pos == (int)s.size()) return 1;
        if(!tight && memo[pos][last] != -1) return memo[pos][last];
        int up = tight ? s[pos] - '0' : 9, ans = 0;
        for(int d = 0; d <= up; d++) {
            if(last != 10 && d == last) continue;
            int next = last == 10 && d == 0 ? 10 : d;
            ans += dfs(pos + 1, next, tight && d == up);
        }
        if(!tight) memo[pos][last] = ans;
        return ans;
    };
    return dfs(0, 10, true);
}
```

统计数位和取模加一维余数；禁止若干子串时加自动机状态。复杂度是数位数乘状态数再乘进制。

##### 6.4.1 数位 DP 的状态细节

- `lead`、上一位、余数、自动机节点：凡是会影响后缀合法性的条件，都要进入状态。
- 缓存前确认：相同状态的后缀答案与上界是否无关；跨多个上界复用时，数位长度及位置含义也要相同。
- 同时统计个数和数位和：子状态返回 $(cnt,sum)$，补上数字 $d$ 后，数位和贡献为 $sum+d\cdot cnt$。
- 区间计数中的 $L-1$、数字 $0$、前导零是三个独立边界；计数本身也可能溢出。

#### 6.5 概率与期望 DP

概率通常顺着过程推，期望通常从终态反推。令 $E_u$ 为从 $u$ 到终态的期望代价：

$$E_u=\sum_v p_{uv}(c_{uv}+E_v).$$

若有自环概率 $p$，将 $pE_u$ 移到左边；若存在相互依赖的一组状态，建立线性方程组。可达一个永不结束的闭合状态集合时，结束时间期望可能无穷。

集齐 $n$ 种等概率物品：已经有 $i$ 种时，再获得新种类的概率为 $(n-i)/n$，这一阶段期望 $n/(n-i)$，总期望 $nH_n$。期望可直接线性相加，无需独立；乘积的期望不能照搬。

##### 6.5.1 概率、期望与二阶矩

独立事件成功概率为 $p_i$，恰好成功 $j$ 次：$f_{i,j}=f_{i-1,j}(1-p_i)+f_{i-1,j-1}p_i$，滚动时 $j$ 倒序。概率相乘需要对应的独立性或条件概率。

每步代价为 $1$ 时，令 $Q_u$ 为剩余步数平方的期望：

$$Q_u=1+2\sum_v p_{uv}E_v+\sum_v p_{uv}Q_v,\qquad Var_u=Q_u-E_u^2.$$

先求 $E$，再求 $Q$；自环和相互依赖状态同样移项或解方程组。




---

## 四. 数学相关

### 1. 常用结论、公式与组合计数

| 1. $\sum_{i=1}^N \frac{1}{i} \approx lnN \to \sum_{i=1}^N \frac{N}{i} \approx N*lnN$ |
| ------------------------------------------------------------ |
| 2. $\sum_{i\in P}^N \frac{1}{i} \approx ln(ln(N)) \to \sum_{i\in P}^N \frac{N}{i} \approx N*ln(ln(N))$ （$P$是质数集，此条结论可以用于筛素数，时间复杂度略次于线性筛） |
| 3. $[1,N]$的质数个数大约为$\frac{N}{ln(N)}$                  |
| 4. n个盒子放k个球，方案数为$C_{n+k-1}^{k}$。如果不允许空盒，方案数是$C_{k-1}^{n-1}$（每个盒子都先放了$1$个球） |
| 5. n个盒子，放的球的数量单调不增（或者单调不减），每个盒子能放$[0,k]$个，方案数为$C_{n+k}^{n}$ |
| 6. $\sum_{m=0}^{k}\ C_{n+m-1}^m=C_{n+m}^m$，即分别能放$0\sim k$个球的方案 |
| 7. 假设有$a<b<c，$那么，$gcd(a,b,c)=gcd(a,b-a,c-b)$          |
| 8. $\sum_{i=1}^n \frac{n}{i^2}\approx \frac{\pi^2\cdot n}{6}$ |
|                                                              |
|                                                              |

#### 1.1 整除、gcd 与唯一分解
唯一分解 $n=\prod p^{a_p}$。记 $v_p(n)$ 为 $p$ 的指数，则

$$a\mid b\iff v_p(a)\le v_p(b)\ (\forall p),\quad v_p(\gcd(a,b))=\min(v_p(a),v_p(b)),\quad v_p(\operatorname{lcm}(a,b))=\max(v_p(a),v_p(b)).$$

正整数满足 $\gcd(a,b)\operatorname{lcm}(a,b)=ab$；算 lcm 先除后乘。常用性质：

$$\gcd(a,b)=\gcd(a,b-ka),\quad\gcd(ka,kb)=|k|\gcd(a,b),\quad\gcd(a,bc)=\gcd(a,b)\ (\gcd(a,c)=1).$$

Euclid 为 $O(\log\min(a,b))$；$\gcd(0,a)=|a|$，通常约定 $\gcd(0,0)=0$。Euclid 引理：$\gcd(a,b)=1$ 且 $a\mid bc\Rightarrow a\mid c$；特别地，素数 $p\mid ab\Rightarrow p\mid a$ 或 $p\mid b$。

#### 1.2 gcd 与 lcm 约束
$\gcd(x,y)=g$ 时写 $x=ga,y=gb,(a,b)=1$。若还要求 $\operatorname{lcm}(x,y)=L$，必须 $g\mid L$；令 $N=L/g$，则 $ab=N$，每个完整素数幂只能分给一边。

正整数有序解数为 $2^{\omega(N)}$；$N=1$ 唯一解 $(g,g)$，$N>1$ 时无序解数减半。$n=\prod p^{a_p}$ 的正整数 $k$ 次幂约数有 $\prod(\lfloor a_p/k\rfloor+1)$ 个；$n\ge2$ 是完全幂当且仅当所有非零指数的 gcd 大于 $1$。

#### 1.3 幂的 gcd 与整除
对 $a\ge2,m,n\ge1$：

$$\gcd(a^m-1,a^n-1)=a^{\gcd(m,n)}-1.$$

在指数上做 Euclid。若 $u\mid v$，则 $x^u-1\mid x^v-1$；$v/u$ 为奇数时还有 $x^u+1\mid x^v+1$。加号版本要单独看奇偶性。

#### 1.4 连续子数组 gcd 状态压缩
正整数数组固定右端点后，子数组 gcd 构成整除链，每次严格变小至少减半，不同值只有 $O(1+\log A)$ 个。

维护 `(gcd, 次数)` 列表：加入 $x$ 后，把旧值变为 $\gcd(g,x)$，加入单元素状态并合并相邻相同值。共 $O(n(1+\log A))$ 次状态转移，另计 gcd 成本；按 Euclid 的保守上界为 $O(n(1+\log A)^2)$。

#### 1.5 组合恒等式
普通组合数约定 $\binom nk=0$（$k<0$ 或 $k>n$），$\binom00=1$；负上标的广义组合数另行定义。恒等式先在整数/有理数中成立，取模后的除法要求分母可逆。

素数模数下用阶乘、逆阶乘时，预处理下标通常须 $<p$；$n\ge p$ 选 Lucas 或素因子计数。多项式、生成函数中约定 $0^0=1$。

##### 1.5.1 二项式系数与吸收公式
对 $n\ge0$：

$$\binom nk=\binom n{n-k},\qquad\binom nk=\binom{n-1}k+\binom{n-1}{k-1}\ (n\ge1),\qquad\sum_k\binom nkx^ky^{n-k}=(x+y)^n.$$

对 $0\le r\le k\le n$，吸收公式 $\binom nk\binom kr=\binom nr\binom{n-r}{k-r}$。记 $(x)_{\underline r}=x(x-1)\cdots(x-r+1)$，则

<<<<<<< Updated upstream

#### 2.3.3 寻找第$k$小值和第$k$大值（从小到大第$k$个）

把原线性基经过高斯消元后得到新的“阶梯状”线性基

比如原线性基为：（不是阶梯状）

```c++
1001111001
0100110000
0011010011
0001111010
0000000000
0000010000
```

高斯消元后为：（是阶梯状，并且把为$0$的去掉）

```c++
1000000011
0100100000
0010101001
0001101010
0000010000
```

这样一来如果$res=p_x\oplus p_y...$

那么$res$就是从小到大第$2^x + 2^y...$个

那么就显而易见该怎么做了

##### Code

```c++
void rebuild() {//高斯消元重构线性基
    for(int i = 63; i >= 0; i--) {
        for(int j = i - 1; j >= 0; j--) {
            if((p[i] >> j) & 1) p[i] ^= p[j];
        }
    }
    for(int i = 0; i <= 63; i++) 
		if(p[i]) b[cnt++] = p[i];//重构新的没有0的线性基
   	//注意，是cnt++，因为要从第0位开始
}
int find_kmin(int k) {//找的是第k小
    //最多只能构造2^{cnt}-1个（包括0（空集）的话就是2^{cnt}个）
    if(k >= (1 << cnt)) return -1;
    int ans1 = 0, ans2 = 0;
    for(int i = 0; i < cnt; i++) {//只有cnt个所以是小于
        if((k >> i) & 1) ans1 ^= b[i];
    }
    return ans;
}
int find_kmax(int k) {//找的是第k大
    //最多只能构造2^{cnt}-1个（包括0（空集）的话就是2^{cnt}个）
    k = (1 << cnt) - 1 - k + 1;//第k大则为2^{cnt}-1-k+1小
    //如果空集要算入的话，k=(1<<cnt)-k+1;
    if(k >= (1 << cnt)) return -1;
    int ans1 = 0, ans2 = 0;
    for(int i = 0; i < cnt; i++) {//只有cnt个所以是小于
        if((k >> i) & 1) ans1 ^= b[i];
    }
    return ans;
}
void insert(int x) {//线性基构造
	for(int i = 63; i >= 0; i--) {
		int f = (x >> i) & 1;
		if(!f) continue;
		if(!p[i]) {
			p[i] = x;
			return;
		}
		x = x ^ p[i];
	}    
}
insert->rebuild->find_k
```

#### 2.3.4 求 $xor$ 为$k$的子集个数

只要 $k$ 能被表示出来，那子集个数为$2^{n-r}$（注意 $k=0$ 的时候包含空集）

其中$r$是高斯消元结束后矩阵的秩，源代码中$r=cnt$（注意不是$cnt-1$，因为$base\ 0$）

很神奇的定理！！

**注意，答案包括了空集！！！！！！**

#### 2.3.4(补充) 求 $< k$ 的数中有多少个数可以被线性基组合出来

注意，是小于 $k$​ 而不是小于等于！！！

(一种好想但是比较劣的做法：二分大小，求第 $mid$ 小的数大小是否 $\ge k$ 即可，时间复杂度 $O(log^2)$)

**必须先高斯消元才能做**

时间复杂度 $O(log)$

```c++
int calc(int k) {
    int lowCnt[22] = {};
    int cnt = 0;
    for (int i = 0; i <= 20; ++i) {
        lowCnt[i] = cnt;
        if(p[i]) cnt++;
    }
    int ans = 0;
    int cur = 0;
    for(int i = 20; i >= 0; i--) {
    	int t1 = k >> i & 1;
    	int t2 = cur >> i & 1;
    	if(p[i]) {
    		if(t1) ans += 1ll << lowCnt[i];
    		if(t1 != t2) cur ^= p[i];
		}
		else {
			if(t2 < t1) {
				ans += 1ll << lowCnt[i];
				return ans;
			}
			if(t2 > t1) return ans;
		}
	}
    return ans;
}
```



#### 2.3.5 图上最大异或和

求带权无向图从$s$到$t$所有路径中最大的异或和（可以绕环走）

首先，路径可以拆分为两部分，一条链和$m$个环，再加上$m$条过渡链，即把链和环连接起来的一条链

假设某条路径如下：

```c++
s->s1(链)
s1->s2(过渡链)
s2->s2(环)
s2->s1(过渡链)
s1->t(链)
```

那么可以发现过渡链贡献为$0$，因为经过了两次

所以只需要考虑任意一条链的值为$A$，异或上任意个环，使得其值最大（过渡链不用考虑）

又发现假如从$s$到$t$有多条链（$A$的值有很多选择），那么同样这些链也可以构成很多环，最后可以发现**无论选哪条链作为$s$到$t$的链都一样**，因为起点到终点也是环最后可以异或回来

那么把所有链的异或和存入线性基，再随便找一条从$s$到$t$的链的值为$A$

接下来就是求最简单的异或和最大问题了

##### Code

```c++
void dfs(int u, int res) {
	d[u] = res;
	vis[u] = true;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(!vis[v]) dfs(v, res ^ w[i]);
		else insert(res ^ w[i] ^ d[v]);//存入线性基
        //如果已经找过了说明存在环
       //res^d[v]意思是把共同走过的路消掉，剩下的就是环上的路了，再加上(u,v)这条边，即res^d[v]^w[i]
	}
}
```

#### 2.3.6 树上最大异或和

如果有$q$条路径，每次询问从某条路径上选一些点权，使得异或和最大，如何做？

首先一遇到树上问题，十有八九需要用倍增

$g[u][i][0\to63]$表示**从$u$的父亲节点开始**到$u$往上$2^i$节点这条路径上点权的线性基

(注意，是从父亲节点开始，因为$f[i][0]$​为父亲节点，所以后续使用要注意本身的点权没有算入)

### 2.4 GF(3)意义下的异或线性基（三进制）

**数组中每个数能用多次**

基本代码：

```c++
int Bit(int x,int t){
	return (x / p[t]) % 3;
}
int Xor(int x, int y) {
	int ans = 0;
	for(int i = 0; i <= 37; i++) {
		ans += p[i] * ((x + y) % 3);
		x /= 3;
		y /= 3;
		if(!x && !y) break;
	}
	return ans;
}
void insert(int x){
	for(int i = 37; i >= 0; i--) {
		int v = Bit(x, i);
		if(!v) continue;
		if(!vis[i]){
			vis[i] = 1;
			if(v == 2) x = Xor(x,x);
			num[i] = x;
			return;
		}
		if(v == 1) x = Xor(x,x);
		x = Xor(x, num[i]);
	}
	return;
}
bool query(int x){//查询某个数是否能被组合出来
	for(int i = 37; i >= 0; i--) {
		if(!Bit(x, i)) continue;
		if(!vis[i]) return false;
		while(Bit(x, i)) x = Xor(x, num[i]);
	}
	if(!x) return true;
	return false;
}
void solve() {
    for(int i = 1; i <= n; i++) {
        x = read();
        insert(x);
    }
}
```



## 3. 求质因数

### 3.1 单个数求质因数
=======
$$ (k)_{\underline r}\binom nk=(n)_{\underline r}\binom{n-r}{k-r},\qquad\sum_k(k)_{\underline r}\binom nk=(n)_{\underline r}2^{n-r}\quad(0\le r\le n).$$

常用 $\sum k\binom nk=n2^{n-1}$（$n\ge1$），$\sum k^2\binom nk=n(n-1)2^{n-2}+n2^{n-1}$（$n\ge2$），$\sum_{k=r}^n\binom nk\binom kr=\binom nr2^{n-r}$。带 $k^r$ 时先转下降幂。

##### 1.5.2 广义二项式与多项式系数
$k\ge0$ 时 $\binom\alpha k=\alpha(\alpha-1)\cdots(\alpha-k+1)/k!$，$\binom\alpha0=1$。整数 $r\ge1$：

$$\binom{-r}k=(-1)^k\binom{r+k-1}k,\qquad(1+x)^\alpha=\sum_{k\ge0}\binom\alpha kx^k,\qquad(1-x)^{-r}=\sum_{k\ge0}\binom{r+k-1}kx^k.$$

形式幂级数无需讨论收敛，解析展开通常要求 $|x|<1$；取模直接按定义须 $k!$ 可逆。非负整数 $\sum k_i=n$ 的多项式系数为 $\binom n{k_1,\ldots,k_r}=n!/\prod k_i!$，可拆成连续二项式选择。多项式版 Lucas 逐位要求 $\sum_j(k_j)_i=n_i$。

##### 1.5.3 范德蒙恒等式及带权形式
非负整数 $a,b,m$：

$$\sum_k\binom ak\binom b{m-k}=\binom{a+b}m,\qquad\sum_k\binom ak\binom b{k+t}=\binom{a+b}{b-t}=\binom{a+b}{a+t}\quad(t\in\mathbb Z).$$

从两组中选 $m$ 个，或比较 $(1+x)^a(1+x)^b$ 系数即得。带下降幂：

$$\sum_k(k)_{\underline r}\binom ak\binom b{m-k}=(a)_{\underline r}\binom{a+b-r}{m-r}\quad(0\le r\le a).$$

特别地

$$\sum_k\binom nk^2=\binom{2n}n,\quad\sum_k k\binom nk^2=n\binom{2n-1}{n-1},\quad\sum_k k^2\binom nk^2=n^2\binom{2n-2}{n-1}\quad(n\ge1\text{ 用于后两式}).$$

多重形式 $\sum_{\sum k_i=m}\prod_i\binom{a_i}{k_i}=\binom{\sum a_i}m$；广义上标在特征 $0$ 或分母可逆的适用范围同样成立。

##### 1.5.4 曲棍球棒与组合卷积
$$\sum_{k=r}^n\binom kr=\binom{n+1}{r+1}\ (n\ge r\ge0),\qquad\sum_{k=0}^m\binom{r+k}k=\binom{r+m+1}m\ (m,r\ge0),$$
$$\sum_{k=0}^n\binom kr\binom{n-k}s=\binom{n+1}{r+s+1}\ (n,r,s\ge0),\qquad\sum_{k=0}^n\binom{2k}k\binom{2n-2k}{n-k}=4^n.$$

第三式按所选元素中第 $r+1$ 小的位置分类；第四式来自中心二项式生成函数平方。曲棍球棒固定的是组合数下标，变化上下界时检查首尾零项。

##### 1.5.5 二项式反演、容斥与有限差分
二项式反演：

$$b_n=\sum_{k=0}^n\binom nk a_k\iff a_n=\sum_{k=0}^n(-1)^{n-k}\binom nk b_k.$$

容斥：$|U\setminus\bigcup_iA_i|=\sum_{S\subseteq[m]}(-1)^{|S|}|\bigcap_{i\in S}A_i|$，空交为 $U$；交集大小只取决于 $|S|$ 时可压成 $m+1$ 项。

$n$ 个不同元素放入 $k$ 个不同盒且非空：

$$k!S(n,k)=\sum_{i=0}^k(-1)^i\binom ki(k-i)^n.$$

$n=k=0$ 时为 $1$，$n<k$ 时为 $0$。有限差分 $\Delta f(x)=f(x+1)-f(x)$：

$$\Delta^mf(0)=\sum_{k=0}^m(-1)^{m-k}\binom mkf(k),\qquad\sum_{k=0}^m(-1)^{m-k}\binom mk k^r=m!S(r,m).$$

$f$ 次数小于 $m$ 时差分为 $0$，恰为 $m$ 且首项系数 $c$ 时为 $m!c$。还有 $\sum_{k=0}^n(-1)^k\binom nk\binom{a+k}r=(-1)^n\binom a{r-n}$（$a,n,r\ge0$）。

##### 1.5.6 Stirling 数与幂的转换
第二类 $S(n,k)$：把 $n$ 个不同元素分成 $k$ 个非空无标号集合；第一类无符号 $c(n,k)$：$n$ 元排列恰有 $k$ 个环。

$$S(n,k)=S(n-1,k-1)+kS(n-1,k),\qquad c(n,k)=c(n-1,k-1)+(n-1)c(n-1,k).$$

两者 $(0,0)$ 为 $1$，正 $n$ 的第 $0$ 列和越界项为 $0$。带符号第一类 $s(n,k)=(-1)^{n-k}c(n,k)$：

$$ (x)_{\underline n}=\sum_ks(n,k)x^k,\qquad x^n=\sum_kS(n,k)(x)_{\underline k},\qquad\sum_ks(n,k)S(k,m)=\sum_kS(n,k)s(k,m)=\delta_{n,m}.$$

$$x^r=\sum_{j=0}^rS(r,j)j!\binom xj,\qquad\sum_{x=0}^{N-1}x^r=\sum_{j=0}^rS(r,j)j!\binom N{j+1}.$$

单行第二类数：$S(n,k)=\sum_{j=0}^k(j^n/j!)((-1)^{k-j}/(k-j)!)$，可卷积；模素数时所求下标 $k<p$，还需满足卷积条件。

##### 1.5.7 隔板法与错排
$m\ge0,k\ge1$，$\sum x_i=m$ 的非负整数解 $\binom{m+k-1}{k-1}$，正整数解在 $m\ge k$ 时为 $\binom{m-1}{k-1}$；下界先平移。$0\le x_i\le U$ 时

$$\sum_{j=0}^k(-1)^j\binom kj\binom{m-j(U+1)+k-1}{k-1},$$

$m-j(U+1)<0$ 的整项为 $0$。错排：

$$D_0=1,D_1=0,\quad D_n=(n-1)(D_{n-1}+D_{n-2})\ (n\ge2),\quad D_n=nD_{n-1}+(-1)^n\ (n\ge1).$$

整数容斥 $D_n=\sum_{j=0}^n(-1)^j\binom nj(n-j)!$，恰有 $r$ 个固定点时为 $\binom nrD_{n-r}$。

##### 1.5.8 Catalan 数、反射原理与投票问题
$$C_n=\binom{2n}n-\binom{2n}{n+1}=\frac1{n+1}\binom{2n}n,\quad C_0=1,\quad C_n=\sum_{i=0}^{n-1}C_iC_{n-1-i}.$$

前几项 $1,1,2,5,14,42$。典型模型：$n$ 对合法括号、合法进出栈、有 $n$ 个内部节点的有序满二叉树、凸 $(n+2)$ 边形三角剖分、$(0,0)\to(n,n)$ 不越界格路。

上升 $a$ 步、下降 $b$ 步，$a\ge b\ge0$，任意前缀高度非负：

$$\binom{a+b}b-\binom{a+b}{b-1}=\frac{a-b+1}{a+1}\binom{a+b}b.$$

反射首次到达 $-1$ 前的部分得到坏路径计数。严格领先、$a>b$ 时为 $\binom{a+b-1}b-\binom{a+b-1}{b-1}=\frac{a-b}{a+b}\binom{a+b}b$。分母不可逆时用组合数差，不能直接取逆。

##### 1.5.9 整数分拆与五边形数
整数分拆不计顺序，$p(0)=1,p(n<0)=0$：

$$\sum_{n\ge0}p(n)x^n=\prod_{m\ge1}(1-x^m)^{-1},\qquad\prod_{m\ge1}(1-x^m)=\sum_{k\in\mathbb Z}(-1)^kx^{k(3k-1)/2}.$$

比较系数得

$$p(n)=\sum_{k\ge1}(-1)^{k-1}\left(p\!\left(n-\frac{k(3k-1)}2\right)+p\!\left(n-\frac{k(3k+1)}2\right)\right).$$

符号 $+,+,-,-,\ldots$，预处理至 $N$ 为 $O(N\sqrt N)$，只含加减。互不相同部分的分拆数等于奇数部分的分拆数；恰分 $k$ 个正部分有 $p_k(n)=p_{k-1}(n-1)+p_k(n-k)$，边界 $p_0(0)=1$、其余零/负参数为 $0$。正整数 $n$ 的有序拆分则为 $2^{n-1}$。

##### 1.5.10 Burnside、Pólya 与项链计数
有限群 $G$ 作用于有限对象集 $X$：

$$|X/G|=\frac1{|G|}\sum_{g\in G}|\operatorname{Fix}(g)|.$$

位置置换有 $c(g)$ 个环、每位独立选 $m$ 种颜色时，固定染色数为 $m^{c(g)}$；有额外限制需重算，不能直接将总数除以对称操作数。

仅旋转等价、长 $n\ge1$ 的项链：

$$N(n,m)=\frac1n\sum_{r=0}^{n-1}m^{\gcd(n,r)}=\frac1n\sum_{d\mid n}\varphi(d)m^{n/d}.$$

最小周期为 $n$ 的有起点串 $P(n,m)=\sum_{d\mid n}\mu(d)m^{n/d}$，本原项链为 $P(n,m)/n$。一般项链用 $\varphi$，本原项链用 $\mu$。

允许翻转时，$n\ge3$ 的手链：

$$B(n,m)=\frac{\sum_{d\mid n}\varphi(d)m^{n/d}+R(n,m)}{2n},\quad R(n,m)=\begin{cases}nm^{(n+1)/2},&n\text{ 为奇数},\\\frac n2(m^{n/2+1}+m^{n/2}),&n\text{ 为偶数}.\end{cases}$$

长 $1,2$ 直接计数。循环指标 $Z_G=|G|^{-1}\sum_g\prod_\ell a_\ell^{c_\ell(g)}$：不限用量取 $a_\ell=m$；第 $i$ 色恰用 $b_i$ 次时代入 $a_\ell=\sum_ix_i^\ell$，提取 $\prod x_i^{b_i}$。

群大小与模数不互素时，分子先算模 $M|G|$ 再作整数除法，注意中间量。例：长 $4$ 二进制项链有 $6$ 种，本原项链有 $3$ 种。

#### 1.6 组合数模素数与合数

##### 1.6.1 阶乘赋值与 Kummer 定理
由 Legendre 公式：$v_p\binom nk=v_p(n!)-v_p(k!)-v_p((n-k)!)$。

Kummer 定理：该值等于 $p$ 进制相加 $k+(n-k)$ 的进位次数。因此 $\binom nk$ 为奇数当且仅当 `(k & n) == k`；可用于整除次数、尾零及模素数幂判零。

##### 1.6.2 Lucas 定理
素数 $p$，$n=\sum n_ip^i,k=\sum k_ip^i$：

$$\binom nk\equiv\prod_i\binom{n_i}{k_i}\pmod p.$$

某位 $k_i>n_i$ 则为 $0$。预处理阶乘、逆阶乘 $O(p)$，每次 $O(\log_p n)$；大 $p$ 不能直接开 $O(p)$ 数组，可看较小下标是否适合乘积公式。

第 $n$ 行非零项有 $\prod_i(n_i+1)$ 个；二项式系数奇数个数为 $2^{\operatorname{popcount}(n)}$。

##### 1.6.3 exLucas：模素数幂后合并
分解 $m=\prod q_i,q_i=p_i^{e_i}$，分别模素数幂求组合数，再 CRT。对 $q=p^e$，定义

$$F_q(n)=\prod_{j=1}^n\frac{j}{p^{v_p(j)}}\pmod q,\qquad P(r)=\prod_{\substack{1\le j\le r\\p\nmid j}}j\pmod q,\quad B=P(q).$$

分离 $p$ 的倍数得

$$F_q(n)=B^{\lfloor n/q\rfloor}P(n\bmod q)F_q(\lfloor n/p\rfloor)\pmod q,\quad F_q(0)=1.$$

令 $E=v_p(n!)-v_p(k!)-v_p((n-k)!)$；$E\ge e$ 时答案为 $0$，否则

$$\binom nk\equiv p^EF_q(n)F_q(k)^{-1}F_q(n-k)^{-1}\pmod q.$$

单位部分可逆，使用扩欧，不能按 $q-2$ 求逆。预处理 $O(q)$，递归深度 $O(\log_p n)$。有

$$B\equiv\begin{cases}-1\pmod q,&p\text{ 为奇素数，或 }q=2,4,\\1\pmod q,&p=2,e\ge3,\end{cases}$$

故每层幂可按奇偶性 $O(1)$ 求，单位阶乘部分 $O(\log_p n)$，另加 $O(\log q)$ 求逆。各素数幂依次处理可复用 $O(q)$ 空间；要求每个 $q$ 足以预处理。$k<0$ 或 $k>n$ 先返回 $0$。

#### 1.7 常用幂和
令 $P_k(N)=\sum_{i=1}^Ni^k$，$N\ge0$：

| $k$ | $P_k(N)$ |
| --- | --- |
| $0$ | $N$ |
| $1$ | $N(N+1)/2$ |
| $2$ | $N(N+1)(2N+1)/6$ |
| $3$ | $(N(N+1)/2)^2$ |
| $4$ | $N(N+1)(2N+1)(3N^2+3N-1)/30$ |

除法是整数除法；模数下先约掉分母因子，或按正确的组合数/插值算法求。

### 2. 质因数、积性函数与筛法

#### 2.1 求质因数

##### 2.1.1 单个数求质因数
>>>>>>> Stashed changes

假设一个数$X\in [1,10^{14}]$，如何求它的质因数？

把所有质数保存下来显然是不可能

可以发现，$X$必定不可能是两个$>10^{7}$的**因数**相乘

否则就会超过范围

那么我们只需要找到$[1,10^7]$范围内的质因数即可

每找到一个质因数我们就除干净

最后剩的那一部分在单独判断是否为质数即可

时间复杂度$O(\sqrt{N})$

###### 2.1.1.1 Code

```c++
void is_prime(int x) {
    if(x == 1) return false;//注意为1的不是质数，要特判
    for(int i = 2; i <= sqrt(x); i++)
        if(x % i == 0) return false;
	return true;
}
ll nx = n;
for(int i = 2; i <= sqrt(n); i++) {
    if(n % i != 0) continue;
    if(vis[i]) continue;//不是质数
    d[++cnt] = i;//记录质因数
    while(true) {
        if(nx % i != 0) break;
        nx /= i;
    }
}
if(is_prime(nx)) d[++cnt] = nx;//判断最后一部分是否为质数，暴力判断即可
//注意判断的时候，1要特判！！
```

##### 2.1.2 多个数求质因数

假设现在有$n=1e6$个数，每个数$a_i\le 5e6(V)$

如何求这些数的质因数？

首先预处理，用$sp[i]$表示数$i$的某一个质因数（为了方便这里取最小或者最大的质因数）

对于需要分解的数$x$，不断递归分解它的质因数即可

时间复杂度：$O((N+V)*log(V))$

###### 2.1.2.1 Code

```c++
int N = 5e6;
/*预处理*/
void init() {
    sp[1] = 0;
    for(int i = 2; i <= N; i++) {
        if(!sp[i]) {//i为质数
            for(int j = 1; ; j++) {
                if(i * j > N) break;
                sp[i * j] = i;//最大质因数
            }
        }
    }
}
/*分解*/
void factorize(int x) {
    while(true) {
        if(x == 1) break;
        int nowp = sp[x], numx = 0;
        while(true) {
            if(x % nowp == 0) {
                x /= nowp;
                numx++;
            }
            else break;
        }
        //nowp是一个质因数，且不会重复
        //numx是这个质因数的个数
    }
}
n = read();
for(int i = 1; i <= n; i++) {
    a[i] = read();
    factorize(a[i]);
}
```



##### 2.1.3 分解与约数枚举的代价
试除 $O(\sqrt n)$，有素数表时只试到当前余数的平方根。已知分解后递归枚举约数，复杂度与 $\tau(n)$ 成正比；枚举成对约数时，平方根只加入一次。判断平方优先用 $d\le n/d$。

#### 2.2 线性筛&埃氏筛

##### 2.2.1 线性筛（欧拉筛）

时间复杂度$O(N)$

```c++
int maxn = 10000000;
for(int i = 2; i <= maxn; i++) {
	if(!vis[i]) {
        p[++num] = i;
        h[i] = i;
    }
	for(int j = 1; j <= num; j++) {
		if(i * p[j] > maxn) break;
		vis[i * p[j]] = true;
        h[i * p[j]] = p[j];
		if(i % p[j] == 0) break;
	}
}
//h作用：记录x的某一个质因子
```

**实际上对于$N<10^8$而言，线性筛和埃氏筛在性能上表现接近，都可以用**

##### 2.2.2 埃氏筛

时间复杂度$O(N*ln(lnN))$（时间复杂度证明见**一些结论**）

```c++
int N0 = 1e7 + 100;
for(int i = 2; i <= N0; i++) {
    if(!vis[i]) {
        p[++cnt] = i;
        for(int j = 2; j <= N0; j++) {
            if(i * j > N0) break;
            vis[i * j] = i;
            h[i * j] = i;
        }
        h[i] = i;
    }
}
//注意，此处的h[i]是i的最大质因数，和欧拉筛的不一样
```

##### 2.2.3 筛出积性函数的递推
维护 $i=p^am$，$p$ 是最小质因子且 $p\nmid m$。积性函数在线性筛中的转移：

- 新质数 $q\nmid i$：$f(iq)=f(i)f(q)$。
- 继续乘最小质因子 $p$：$f(ip)=f(m)f(p^{a+1})$，随后 `break`。

例如 $d(ip)=d(m)(a+2)$，$\sigma_k(ip)=p^k\sigma_k(i)+\sigma_k(m)$，无需模除法。每个合数仅由最小质因子筛一次；$f(p^a)$ 可 $O(1)$ 求出或维护时，总时间 $O(N)$。

##### 2.2.4 线性筛同时求 phi 与 mu

$\varphi(1)=1,\mu(1)=1$。对最小质因子 $p$，分 $p\mid i$ 与 $p\nmid i$ 两种情况；每个合数只由最小质因子筛一次，时间、空间 $O(n)$。

```cpp
struct ArithmeticSieve {
    std::vector<int> primes, phi, mu;
    std::vector<bool> composite;
    ArithmeticSieve(int n) : phi(n + 1), mu(n + 1), composite(n + 1) {
        if(n >= 1) phi[1] = mu[1] = 1;
        for(int i = 2; i <= n; i++) {
            if(!composite[i]) {
                primes.push_back(i);
                phi[i] = i - 1;
                mu[i] = -1;
            }
            for(int p : primes) {
                if(p > n / i) break;
                composite[i * p] = true;
                if(i % p == 0) {
                    phi[i * p] = phi[i] * p;
                    mu[i * p] = 0;
                    break;
                }
                phi[i * p] = phi[i] * (p - 1);
                mu[i * p] = -mu[i];
            }
        }
    }
};
```

##### 2.2.5 分段筛
区间 $[L,R]$ 较短、端点很大时，先筛出 $\sqrt R$ 内质数。对每个 $p$，从 $\max(p^2,\lceil L/p\rceil p)$ 开始标记，$0,1$ 单独排除。

设区间长 $D=R-L+1$，常见实现约 $O(\sqrt R\log\log\sqrt R+D\log\log R+\pi(\sqrt R))$ 时间、$O(\sqrt R+D)$ 空间；短区间也要计入枚举基质数的成本。

#### 2.3 欧拉函数


欧拉函数$\varphi (n)$为$[1,n-1]$中与$n$互质的数的个数

比如$\varphi (6)=2(gcd(1,6)=gcd(5,6)=1)$

**特别的，若$n$为质数，则$\varphi (n)=n-1$​**

##### 2.3.1 欧拉函数的求法

MAX<=$10^{7}$的时候可以线性递推求出来每个数的欧拉函数

```c++
for(int i = 0; i <= MAX; i++) phi[i] = i;
for(int i = 2; i <= MAX; i++) {
    if(phi[i] == i) {
        for(int j = i; j <= MAX; j += i)
            phi[j] = phi[j] / i * (i - 1);
    }
}
```

求某个数n<=$10^{28}$的欧拉函数，可以用以下代码求：

```c++
int phi = n;
for(p of n) {//p是n的质因数，p可以通过 Pollard–Rho 算法快速得到
    phi = phi / p * (p - 1);
}
```







#### 2.5 Miller–Rabin 与 Pollard–Rho

通过随机化能在$O(N^{\frac{1}{4}}*logN)$时间内求出数$N$的所有质因数

此为最坏时间复杂度，实际情况可能更快

并不用记住

##### 2.5.1 Miller–Rabin 素性测试
奇数 $n>2$ 写成 $n-1=d2^s$，$d$ 为奇数。对底数 $a$，若 $a^d\bmod n$ 为 $1$ 或 $n-1$ 则通过；否则再平方至多 $s-1$ 次，出现 $n-1$ 才通过。

$0\le n<2^{64}$ 时，完整固定底数组合为：

```text
2, 325, 9375, 28178, 450775, 9780504, 1795265022
```

先处理 $n<2,n=2$、偶数；底数先取模，为 $0$ 则跳过该轮。每个底数 $O(\log n)$ 次模乘。独立随机底数的奇合数误判率至多 $4^{-t}$；固定底数的确定性依赖数值范围。模乘、模加、模减及差值均不能先溢出。

##### 2.5.2 Pollard–Rho 的流程与复杂度
迭代 $f(x)=x^2+c\pmod n$，用 $\gcd(|x-y|,n)$ 找因子。通常先做素性测试，偶数直接取 $2$；$\gcd=1$ 继续，$\gcd=n$ 或停滞则更换随机参数。

Brent 与批量乘积可减少 gcd 次数；批量 gcd 得到 $n$ 时回退定位或重试。找到因子后递归分解，仍需判素。最小素因子为 $p$ 时启发式期望约 $O(\sqrt p)$；平衡半素数约 $O(n^{1/4})$，属于经验/期望量级。

##### 2.5.3 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}

//大数乘法取模 (防止溢出)
//用龟速乘的话时间复杂度可能不行，但是下面这个函数精度可能不够
//视情况而定用哪个，或者直接开__int128 
ll multiply_mod(ll a, ll b, ll mod) {
    return (a * b - (ll)((long double)a / mod * b + 0.5) * mod + mod) % mod;
}

// 快速幂取模
ll ksm(ll x, ll y, ll mod) {
    ll ans = 1 % mod;
    x %= mod;
    while (y > 0) {
        if (y & 1) {
            ans = multiply_mod(ans, x, mod);
        }
        x = multiply_mod(x, x, mod);
        y >>= 1;
    }
    return ans;
}

// Miller-Rabin 素性测试使用的基
const int test_bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 31};
const int test_bases_count = 9;
//如果答案不对，这里可以再扩张一点

// Miller-Rabin 素性测试
bool is_prime(ll n) {
    if (n == 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    
    // 检查小素数
    for (int i = 0; i < test_bases_count; i++) {
        if (n == test_bases[i]) return true;
        if (n % test_bases[i] == 0) return false;
    }
    
    // 分解 n-1 = d * 2^s
    ll d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }
    
    // 对每个基进行测试
    for (int i = 0; i < test_bases_count; i++) {
        ll a = test_bases[i];
        ll x = ksm(a, d, n);
        if (x == 1 || x == n - 1) continue;
        
        bool composite = true;
        for (int j = 0; j < s - 1; j++) {
            x = multiply_mod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

// 随机数生成
ll get_random(ll n) {
    return (ll)rand() << 32 | rand();
}

// Pollard-Rho 算法的迭代函数
ll pollard_rho_function(ll x, ll c, ll mod) {
    return (multiply_mod(x, x, mod) + c) % mod;
}

// Pollard-Rho 算法实现
ll pollard_rho(ll n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    if (n % 5 == 0) return 5;
    
    while (true) {
        ll c = get_random(n - 1) % (n - 1) + 1;
        ll x = get_random(n) % n;
        ll y = x;
        ll d = 1;
        
        for (int cycle_size = 1; d == 1; cycle_size *= 2) {
            ll x_saved = x;
            for (int i = 0; i < cycle_size && d == 1; i++) {
                x = pollard_rho_function(x, c, n);
                y = pollard_rho_function(pollard_rho_function(y, c, n), c, n);
                d = __gcd(abs(x - y), n);
            }
            if (d != 1 && d != n) return d;
            x = x_saved;
        }
    }
}

vector<ll> factors;

// 分解质因数
void factorize(ll n) {
    if (n == 1) return;
    if (is_prime(n)) {
        factors.push_back(n);
        return;
    }
    
    ll divisor = pollard_rho(n);
    factorize(divisor);
    factorize(n / divisor);
}

int main() {
    srand(time(0));
    int T = read();
    while (T--) {
        ll n;
        cin >> n;
        if (is_prime(n)) {
            cout << "Prime" << endl;
            continue;
        }
        factors.clear();
        factorize(n);
        
        // 排序并输出质因数
        sort(factors.begin(), factors.end());
        factors.erase(unique(factors.begin(), factors.end()), factors.end());//去重
        for (size_t i = 0; i < factors.size(); i++) {
            if (i > 0) cout << " ";
            cout << factors[i];
        }
        cout << endl;
    }
    
    return 0;
}
```





### 3. 线性基及异或相关

**重要！！！！！特殊判断，若线性基经过高斯消元结束后秩$r<n$则能找到一个子集$XOR\ a_i=0$**

通常在做**异或**相关问题的时候（异或和最大，异或和第k大，图上异或和等等）

会用到异或线性基

异或线性基是一个长度为$log(W)$的数组$p={p_1,...,p_n}$

假设原数组为$a={a_1,...a_n}$

有以下特性：

1. 任意子集的异或和不为$0$。在下述构造中，第$i$位线性基在二进制中为$1$的最高位为第$i$位，这样就保证了任意子集异或和一定不为$0$
2. $a_i=p_{k_1}\oplus p_{k_2}...\oplus p_{k_m}$恒成立（$ a_i$能由线性基某个子集表示）
3. $p_i=a_{k_1}\oplus a_{k_2}...\oplus a_{k_m}$恒成立（$p_i$能由原数组某个子集表示）

$2 \& 3$特性表示：

**原数组的任意子集的异或和等于线性基某个子集异或和**

**同时，线性基的任意一个子集的异或和也等于原数组某个子集的异或和**

**总结：线性基异或和集合 与 原数组异或和集合 完全相等**

#### 3.1 构造方法

对于$a_i$，从最高位找到最低位

若二进制下第$x$位为$0$，则无影响

若二进制下第$x$位为$1$，那么判断，如果$p_x=0$，则令$p_x=a_i$

如果$p_x!=0$，那么令$a_i =a_i \oplus p_x$

如果最后$a_i=0$说明$a_i$能通过现在的线性基构造出来

反之就一定能找到一位$p_x=a_i$

最后反推回去一定能使得满足上述构造条件：异或和的集合相同，能相互构造出来

##### 3.1.1 简单版本

```c++
void insert(int x) {
	for(int i = 63; i >= 0; i--) {
		int f = (x >> i) & 1;
		if(!f) continue;
		if(!p[i]) {
			p[i] = x;
			return;
		}
		x = x ^ p[i];
	}
}
int main() {
    n = read();
    for(int i = 1; i <= n; i++) {
        a[i] = read();
        insert(a[i]);
    }
}
```



##### 3.1.2 记录每个线性基来自于原数组哪几个$a_i$异或而来的版本

```c++
bitset<N> bs[70];//bs[i][j]=1代表线性基i是由a[j1]^a[j2]^...^a[jx]异或而来
void insert(int x, int id) {
	int mask = 0;
	for(int i = 63; i >= 0; i--) {
		int f = (x >> i) & 1;
		if(!f) continue;
		if(!p[i]) {
			p[i] = x;
			from[i] = mask;
			//from[i]: 记录基向量 i是由哪些基向量异或而来 
			//用的二进制保存 
			bs[i].set(id);
			//bs[i]: 记录用了原数组中哪些a[i]异或而成
			//当前只记录a[id]，后续再GetSource()
			//不然时间复杂度很大 
			return;
		}
		x = x ^ p[i];
		mask |= (1ll << i);
	}
}
void GetSource() {
	for(int i = 62; i >= 0; i--) {
		for(int j = i + 1; j <= 63; j++) {
			if((from[i] >> j) & 1) {
				bs[i] ^= bs[j];
			}
		}
	}
}
signed main() {
	n = read();
	for(int i = 1; i <= n; i++) {
		a[i] = read();
		insert(a[i], i);
	}
	GetSource();
	return 0;
}
```

时间复杂度：$O(N logW)$，常数会比较大



#### 3.2 线性基合并

如果知道数组$a$的线性基为$p1$

数组$b$的线性基为$p2$

这个时候数组$c=a+b$，那么$c$的线性基可以直接由$p1$和$p2$合并

把$p1$和$p2$的数再做一次$insert$即可

时间复杂度$O(log^2W)$

```c++
void merge(int *c, int *a, int *b) {//c是合并后的
	for(int i = 0; i <= 63; i++) c[i] = a[i];//先把a的值传给c
	for(int i = 0; i <= 63; i++) {//枚举b 
		int now = b[i];
		for(int j = 63; j >= 0; j--) {
			if(!(now >> j & 1)) continue;
			if(c[j]) now ^= c[j];
			else {
				c[j] = now;
				break;
			}
		}
	}
}
merge(p, p1, p2);
```

#### 3.3 常用方法

##### 3.3.1 查找是否能$XOR=k$

> [!IMPORTANT]
>
> **最重要的功能！！！**
>
> 若未进行高斯消元，那么**必须从高位到低位进行判断**，每次都需要重新XOR再进行下一步

```c++
x = read();
for(int i = 63; i >= 0; i--) {
    if((x >> i) & 1) {
        if(!p[i]) {
            std::cout << -1 << '\n';
            return;
        }
        ans.push_back(i);//答案
        x ^= p[i];//重要！！因为没有进行高斯消元，所有都是乱的，只能保证第i个线性基最高位是(1ll<<i)
    }
}
```



##### 3.3.2 高斯消元

```c++
void rebuild() {//高斯消元重构线性基
    cnt = 0;
    for(int i = 63; i >= 0; i--) {
        for(int j = i - 1; j >= 0; j--) {
            if((p[i] >> j) & 1) p[i] ^= p[j];
        }
    }
    for(int i = 0; i <= 63; i++) 
		if(p[i]) b[cnt++] = p[i];//重构新的没有0的线性基
   	//注意，是cnt++，因为要从第0位开始
}
```

##### 3.3.3 查询原数组子集的最大异或和

从线性基最高位开始找，初始化为$ans=0$

如果当前位为$0$，并且线性基这一位存在值，那么令$ans=ans\oplus p_x$

反之继续往下找

如果求的是原数组子集的异或和与某个数$c$异或的最大值，那么$ans=c$即可

##### 3.3.4 查询原数组子集的最小异或和

**如果初始值不为零，即选一些数和某个固定的数异或求最小**，那就要从高位到低位进行不断xor，比如$now$在某一位为1且这一位$p[i]$不为零，那么$now^=p[i]$即可

```c++
now = 0;//一般now初始都是0
for(int i = MaxP; i >= 0; i--) {
    if(p[i] && (now >> i & 1)) {
        now = now ^ p[i];
    }
}
```



##### 3.3.5 寻找子集 $xor$ 第$k$小值和第$k$大值（从小到大第$k$个）

把原线性基经过高斯消元后得到新的“阶梯状”线性基

比如原线性基为：（不是阶梯状）

```c++
1001111001
0100110000
0011010011
0001111010
0000000000
0000010000
```

高斯消元后为：（是阶梯状，并且把为$0$的去掉）

```c++
1000000011
0100100000
0010101001
0001101010
0000010000
```

这样一来如果$res=p_x\oplus p_y...$

那么$res$就是从小到大第$2^x + 2^y...$个

那么就显而易见该怎么做了

###### 3.3.5.1 Code

```c++
void rebuild() {//高斯消元重构线性基
    for(int i = 63; i >= 0; i--) {
        for(int j = i - 1; j >= 0; j--) {
            if((p[i] >> j) & 1) p[i] ^= p[j];
        }
    }
    for(int i = 0; i <= 63; i++) 
		if(p[i]) b[cnt++] = p[i];//重构新的没有0的线性基
   	//注意，是cnt++，因为要从第0位开始
}
int find_kmin(int k) {//找的是第k小
    //最多只能构造2^{cnt}-1个（包括0（空集）的话就是2^{cnt}个）
    if(k >= (1 << cnt)) return -1;
    int ans1 = 0, ans2 = 0;
    for(int i = 0; i < cnt; i++) {//只有cnt个所以是小于
        if((k >> i) & 1) ans1 ^= b[i];
    }
    return ans;
}
int find_kmax(int k) {//找的是第k大
    //最多只能构造2^{cnt}-1个（包括0（空集）的话就是2^{cnt}个）
    k = (1 << cnt) - 1 - k + 1;//第k大则为2^{cnt}-1-k+1小
    //如果空集要算入的话，k=(1<<cnt)-k+1;
    if(k >= (1 << cnt)) return -1;
    int ans1 = 0, ans2 = 0;
    for(int i = 0; i < cnt; i++) {//只有cnt个所以是小于
        if((k >> i) & 1) ans1 ^= b[i];
    }
    return ans;
}
void insert(int x) {//线性基构造
	for(int i = 63; i >= 0; i--) {
		int f = (x >> i) & 1;
		if(!f) continue;
		if(!p[i]) {
			p[i] = x;
			return;
		}
		x = x ^ p[i];
	}    
}
insert->rebuild->find_k
```

##### 3.3.6 求 $xor$ 为$k$的子集个数

只要 $k$ 能被表示出来，那子集个数为$2^{n-r}$（注意 $k=0$ 的时候包含空集）

其中$r$是高斯消元结束后矩阵的秩，源代码中$r=cnt$（注意不是$cnt-1$，因为$base\ 0$）

很神奇的定理！！

**注意，答案包括了空集！！！！！！**

##### 3.3.7 (补充) 求 $< k$ 的数中有多少个数可以被线性基组合出来

注意，是小于 $k$​ 而不是小于等于！！！

(一种好想但是比较劣的做法：二分大小，求第 $mid$ 小的数大小是否 $\ge k$ 即可，时间复杂度 $O(log^2)$)

**必须先高斯消元才能做**

时间复杂度 $O(log)$

```c++
int calc(int k) {
    int lowCnt[22] = {};
    int cnt = 0;
    for (int i = 0; i <= 20; ++i) {
        lowCnt[i] = cnt;
        if(p[i]) cnt++;
    }
    int ans = 0;
    int cur = 0;
    for(int i = 20; i >= 0; i--) {
    	int t1 = k >> i & 1;
    	int t2 = cur >> i & 1;
    	if(p[i]) {
    		if(t1) ans += 1ll << lowCnt[i];
    		if(t1 != t2) cur ^= p[i];
		}
		else {
			if(t2 < t1) {
				ans += 1ll << lowCnt[i];
				return ans;
			}
			if(t2 > t1) return ans;
		}
	}
    return ans;
}
```



##### 3.3.8 图上最大异或和

求带权无向图从$s$到$t$所有路径中最大的异或和（可以绕环走）

首先，路径可以拆分为两部分，一条链和$m$个环，再加上$m$条过渡链，即把链和环连接起来的一条链

假设某条路径如下：

```c++
s->s1(链)
s1->s2(过渡链)
s2->s2(环)
s2->s1(过渡链)
s1->t(链)
```

那么可以发现过渡链贡献为$0$，因为经过了两次

所以只需要考虑任意一条链的值为$A$，异或上任意个环，使得其值最大（过渡链不用考虑）

又发现假如从$s$到$t$有多条链（$A$的值有很多选择），那么同样这些链也可以构成很多环，最后可以发现**无论选哪条链作为$s$到$t$的链都一样**，因为起点到终点也是环最后可以异或回来

那么把所有链的异或和存入线性基，再随便找一条从$s$到$t$的链的值为$A$

接下来就是求最简单的异或和最大问题了

###### 3.3.8.1 Code

```c++
void dfs(int u, int res) {
	d[u] = res;
	vis[u] = true;
	for(int i = fi[u]; i; i = ne[i]) {
		int v = to[i];
		if(!vis[v]) dfs(v, res ^ w[i]);
		else insert(res ^ w[i] ^ d[v]);//存入线性基
        //如果已经找过了说明存在环
       //res^d[v]意思是把共同走过的路消掉，剩下的就是环上的路了，再加上(u,v)这条边，即res^d[v]^w[i]
	}
}
```

##### 3.3.9 树上最大异或和

如果有$q$条路径，每次询问从某条路径上选一些点权，使得异或和最大，如何做？

首先一遇到树上问题，十有八九需要用倍增

$g[u][i][0\to63]$表示**从$u$的父亲节点开始**到$u$往上$2^i$节点这条路径上点权的线性基

(注意，是从父亲节点开始，因为$f[i][0]$​为父亲节点，所以后续使用要注意本身的点权没有算入)

#### 3.4 GF(3)意义下的异或线性基（三进制）

**数组中每个数能用多次**

基本代码：

```c++
int Bit(int x,int t){
	return (x / p[t]) % 3;
}
int Xor(int x, int y) {
	int ans = 0;
	for(int i = 0; i <= 37; i++) {
		ans += p[i] * ((x + y) % 3);
		x /= 3;
		y /= 3;
		if(!x && !y) break;
	}
	return ans;
}
void insert(int x){
	for(int i = 37; i >= 0; i--) {
		int v = Bit(x, i);
		if(!v) continue;
		if(!vis[i]){
			vis[i] = 1;
			if(v == 2) x = Xor(x,x);
			num[i] = x;
			return;
		}
		if(v == 1) x = Xor(x,x);
		x = Xor(x, num[i]);
	}
	return;
}
bool query(int x){//查询某个数是否能被组合出来
	for(int i = 37; i >= 0; i--) {
		if(!Bit(x, i)) continue;
		if(!vis[i]) return false;
		while(Bit(x, i)) x = Xor(x, num[i]);
	}
	if(!x) return true;
	return false;
}
void solve() {
    for(int i = 1; i <= n; i++) {
        x = read();
        insert(x);
    }
}
```



#### 3.5 异或方程与进阶

##### 3.5.1 线性基

见[数学相关-线性基](#math-linear-basis)

##### 3.5.2 异或和方程

有$n$个未知数，同时有$n$个异或和方程

求解方法：按照高斯消元那样变成阶梯状，**不过消去最高项的方法变成了$XOR$**

**可以用$bitset$​加速，某一组方程中，出现的系数为1，没出现的系数为0(注意是$1-base$！)**

```c++
pair<bitset<N>, int> eq[N];
//bitset存的是每一组方程的系数
//假如第3组方程为：a1^a4^a5^an=w0
//那么eq[3]={{010011...1}, w0}
//即eq[3]第i位代表a[i]是否出现过，注意是1-base!!
```



```c++

struct Gauss_rk2 {
	pair<bitset<N>, int> eq[N]; 
	int rank = 0, vis[N], ans[N];
    
	Gauss_rk2() {//初始化，构造函数
        memset(vis, 0, sizeof(vis));
        memset(ans, 0, sizeof(ans));
    }
	bool add(pair<bitset<N>, int> now) {//判断&添加新的方程
        //方程即为：\XOR x[i]*now.first[i] = now.second
		for(int i = 1; i <= n; i++) {//1-base
			if(!now.first[i]) continue;//方程中第i位不为 1 
			if(!vis[i]) {//最高为1的在第i列的方程 不存在 
				rank++;//秩++ 
				eq[i] = now;//添加到已存在方程中 
				vis[i] = true;//标记为true 
				return true;//成功添加一组线性无关的异或和方程 
			}
			else {
				now.first ^= eq[i].first;
				now.second ^= eq[i].second;
			}
		}
		return false;//能被构造出来，线性相关，返回false 
	}
	
	bool check() {//判断是否满足求解条件
		if(rank == n) return true;//已经满足求解条件，即秩=n
		return false; 
	}
	
	void solve() {//求解出答案
		for(int i = 1; i <= n; i++) {
			for(int j = i + 1; j <= n; j++) {
				if(eq[i].first[j] == 1) {
					eq[i].first ^= eq[j].first;
					eq[i].second ^= eq[j].second;
				}
			}
			ans[i] = eq[i].second;
		}
	}
	
};

signed main() {
    Gauss_rk2 a;
    for(int i = 1; i <= n; i++) {
        //输入一组方程，变换为bitset
        //a.add({bitset,int})
    }
    if(a.check()) a.solve();
    return 0;
}
```

#### 3.6 FWT

异或卷积 $c_s=\sum_{i\oplus j=s}a_ib_j$。长度补到 $2^k$，蝶形为 $(x+y,x-y)$，变换后逐点乘，逆变换再除以长度。OR 蝶形为 $(x,x+y)$，AND 为 $(x+y,y)$，逆变换将加法换成减法。

时间 $O(n\log n)$；模数下 XOR 逆变换要求长度可逆。OR/AND 逆变换不需要除法。卷积下标运算要与使用的变换一致。

### 4. 矩阵快速幂、应用与高斯消元

#### 4.1 矩阵快速幂（矩阵加速）

如何快速的求一个矩阵的$y$次方？

如：
$$
\begin{bmatrix}
1 & 2
\end{bmatrix}
\begin{bmatrix}
1 & 2\\
0 & 1 
\end{bmatrix}^y
$$
其中$[1\ 2]$是初始答案矩阵，即答案矩阵初始值为$[1\ 2]$

其实和快速幂是一个道理，只有在二进制下为1的才需要操作

$A^0=I$（单位矩阵）

##### 4.1.1 Code

```c++
void getf() {
    for(int i = 1; i <= nf; i++)
        for(int j = 1; j <= mf; j++)
            now[i][j] = 0;//重置过渡矩阵
    for(int i = 1; i <= nf; i++)
        for(int j = 1; j <= mf; j++) 
            for(int k = 1; k <= nf; k++) {
                now[i][j] += f[i][k] * f[k][j];
                now[i][j] %= M;
                now[i][j] = (now[i][j] + M) % M;
            }
    for(int i = 1; i <= nf; i++) 
        for(int j = 1; j <= mf; j++)
            f[i][j] = now[i][j];//重新赋值
}
void getans() {
    for(int i = 1; i <= na; i++)
        for(int j = 1; j <= ma; j++)
            now[i][j] = 0;//重置过渡矩阵
    for(int i = 1; i <= na; i++)
        for(int j = 1; j <= mf; j++) 
            for(int k = 1; k <= ma; k++) {
            	now[i][j] += ans[i][k] * f[k][j];
                now[i][j] %= M;
            	now[i][j] = (now[i][j] + M) % M;
        	}
    for(int i = 1; i <= na; i++) 
        for(int j = 1; j <= ma; j++)
            ans[i][j] = now[i][j];//重新赋值
}
void ksm_matrix(int y) {//y次幂
    while(y) {
        if(y & 1) getans();//更新ans矩阵
        getf();//更新f矩阵
        y >>= 1;
    }
}
signed main() {
    int y = read();
    na = read(), ma = read();
    nf = read(), mf = read();
    //ma=nf=mf
    for(int i = 1; i <= nf; i++) 
        for(int j = 1; j <= mf; j++)
            f[i][j] = read();//初始矩阵f，求的也是这个矩阵的y次方再乘ans
    for(int i = 1; i <= na; i++) 
        for(int j = 1; j <= ma; j++)
            ans[i][j] = read();//初始答案矩阵
   ksm_matrix(y);
    return 0;
}
```

##### 4.1.2 特殊矩阵快速幂

如果遇到类似于下述情况，可能就需要用到**特殊矩阵快速幂**

例如，推出来$dp$转移方程为（$i\le R$）：

$dp_{i,s}=max(dp_{i-1,t}+f_{s})$

或

$dp_{i,s}=max(dp_{i-1,t}+f_{t,s})$​

（可以把$f_s$写成$f_{t,s}$）

即：**转移方程至于上一次有关，且$R$非常大**

那么，定义矩阵乘法为：$(A\cdot B)_{i,j}=max(A_{i,k}+B_{k,j})$

然后求出$f_{t,s}^{R-2}$（特判$R=1$​）

初始化：$ans_{i,j}=f_{i,j}$，求的是$ans\cdot f^{R-2}$

最后$dp_{R,i}=max(dp_{1,j}+ans_{j,i})$​

**注意，如果用的是状压$dp$，那矩阵乘法是从$0$开始的！**

**Code**

```c++
void getf() {
    //注意，如果用的是状压dp，那矩阵乘法是从0开始的！
    for(int i = 1; i <= nf; i++)
        for(int j = 1 j <= mf; j++)
            now[i][j] = -INF;//重置过渡矩阵，记得重置为-INF
    //求min的话重置为INF
    for(int i = 1; i <= nf; i++)
        for(int j = 1; j <= mf; j++) 
            for(int k = 0; k <= nf; k++)
            	now[i][j] = max(now[i][j], f[i][k] + f[k][j]);
			//新定义下的矩阵乘法
    for(int i = 1; i <= nf; i++) 
        for(int j = 1; j <= mf; j++)
            f[i][j] = now[i][j];//重新赋值
}
void getans() {
    for(int i = 1; i <= na; i++)
        for(int j = 1; j <= ma; j++)
            now[i][j] = -INF;//重置过渡矩阵，记得重置为-INF
     //求min的话重置为INF
    for(int i = 1; i <= na; i++)
        for(int j = 1; j <= mf; j++) 
            for(int k = 1; k <= ma; k++)
            	now[i][j] = max(now[i][j], ans[i][k] + f[k][j]);
        //新定义下的矩阵乘法
    for(int i = 1; i <= na; i++) 
        for(int j = 1; j <= ma; j++)
            ans[i][j] = now[i][j];//重新赋值
}
void ksm_matrix(int y) {//y次幂
    while(y) {
        if(y & 1) getans();//更新ans矩阵
        getf();//更新f矩阵
        y >>= 1;
    }
}
void solve() {
    na = ma = nf = mf = read();
    R = read();
    for(int i = 1; i <= na; i++) {
        for(int j = 1; j <= na; j++) {
            ans[i][j] = f[i][j] = read();
        }
    }
    if(R >= 2) {
        ksm_matrix(R - 2);
    }
}
```



#### 4.2 矩阵的积和式（二分图完美匹配方案数）

已知行列式$det(A) = \sum_{i=1}^n (-1)^{i+j}a_{i,j}M_{i,j}$，对于行列式，有符号变换$(-1)^{i+j}$

对于积和式，$perm(A)=\sum_{i=1}^n a_{i,j}*perm(A_{i,j})$（$A_{i,j}$是删掉$i$行$j$列的子矩阵 ），积和式没有符号变化

**特别的，在$mod\ =\ 2$的情况下，$det(A)=perm(A)$**

##### 4.2.1 二分图完美匹配

假设$Alice$有$n$个物品要和$Bob$的$n$个物品一一对应

对应关系为一个矩阵$A$，$a_{i,j}=1$表示$Alice$的第$i$个物品能和$Bob$的第$j$个对应，反之代表不能与之对应

那么$perm(A)$即为答案数

##### 4.2.2 求解方法

对于$perm(A)$，目前没有好的方法，最佳方案时间复杂度为$O(n*2^n)$

###### 4.2.2.1 Code(在$mod=1e9+7$的意义下)

```c++
const int MOD = 1e9 + 7;

int permanent_mod(const vector<vector<int>>& A) {//矩阵A
    int n = A.size();//A的大小
    long long res = 0;

    for (int mask = 0; mask < (1 << n); ++mask) {
        long long prod = 1;
        int bits = __builtin_popcount(mask);
        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            for (int j = 0; j < n; ++j) {
                if (mask & (1 << j))
                    sum = (sum + A[i][j]) % MOD;
            }
            prod = prod * sum % MOD;
        }
        if (bits % 2 == 0)
            res = (res + prod) % MOD;
        else
            res = (res - prod + MOD) % MOD;
    }

    return res;
}
```

##### 4.2.3 其他适用情况（实际例子）

假如$Alice$第$i$个物品能对应$Bob$第$[l_i,r_i]$个物品，在$mod=2$的意义下计算$perm(A)$的奇偶性

那么只需要**建一张图，$(l_i-1)$向$(r_i)$连一条边**，$n+1$个点($0\to n$)，$n$条边

**如果构成一棵树，说明线性无关，$perm(A)=det(A)=1(mod\ =\ 2)$**

反之，线性相关，$perm(A)=0$



#### 4.3 模质数高斯消元

输入 $m$ 条方程、$n$ 个未知数，增广矩阵每行 $n+1$ 项。以下取质数 $2\le p\le10^9+9$，所有元素先规范到 $[0,p)$。

每列找非零主元、归一化，再消去其他行。全零系数但常数非零则无解；主元不足 $n$ 有自由元。返回一组解，自由元置 $0$。时间 $O(mn\min(m,n)+\min(m,n)\log p)$。

```cpp
std::pair<int, std::vector<int>> gauss_mod(std::vector<std::vector<int>> a, int n, int p) {
    int m = a.size(), row = 0;
    std::vector<int> where(n, -1), ans(n);
    auto power = [&](int x, int k) {
        int res = 1;
        for(; k; k >>= 1, x = x * x % p)
            if(k & 1) res = res * x % p;
        return res;
    };
    for(int col = 0; col < n && row < m; col++) {
        int t = row;
        while(t < m && a[t][col] == 0) t++;
        if(t == m) continue;
        std::swap(a[t], a[row]);
        int inv = power(a[row][col], p - 2);
        for(int j = col; j <= n; j++) a[row][j] = a[row][j] * inv % p;
        for(int i = 0; i < m; i++) {
            if(i == row || a[i][col] == 0) continue;
            int v = a[i][col];
            for(int j = col; j <= n; j++)
                a[i][j] = (a[i][j] - v * a[row][j] % p + p) % p;
        }
        where[col] = row++;
    }
    for(int i = row; i < m; i++) if(a[i][n]) return {0, {}};
    for(int i = 0; i < n; i++) if(where[i] != -1) ans[i] = a[where[i]][n];
    return {row == n ? 1 : 2, ans}; // 0 无解，1 唯一解，2 多解
}
```

实数版改用绝对值最大的主元与误差判零；行列式只消成上三角，答案为主元乘积乘交换行的符号。合数模数下非零主元未必可逆，不直接套此模板。

### 5. 多项式、原根与生成函数

#### 5.1 多项式中的一些概念

**$DFT$：多项式由系数表示法转为点值表示法的过程（正运算）**

**$IDFT$：把一个多项式的点值表示法转化为系数表示法的过程（逆运算）**

**$FFT$：就是通过取某些特殊的x的点值来加速DFT和IDFT的过程（$DFT+IDFT$结合以及加速运算）**

**$NTT:$ 和$FFT$类似。也是通过$DFT+IDFT$来求答案。区别在于$NTT$通过原根等操作可以避免$FFT$复数出现的精度问题，不过求原根的局限性比较大，时间复杂度也无法确定。一般来说如果模数不固定就只能用$FFT$​**。

（原根相关可以看一下相关知识以及局限性）

#### 5.2 原根

假设有一个模数$p$

$a.$ $g^{p-1}\equiv 1(mod\ p)$（即$g$一定是和$p$互质，**这里就假设$g$为质数**）

$b.$ $g^1,g^2...g^{p-1} mod\ p$的集合为${1,2,3...p-1}$

$c.$ $p=a*P_0^{k}$，其中$a=1$或$2$，$P_0$为质数，$k\in N^*$，**这里假设$p$就是质数**

那么称$g$为$p$的原根

##### 5.2.1 原根存在性、判定与提升
$m\ge2$ 存在原根，当且仅当 $m=2,4,p^k,2p^k$，其中 $p$ 为奇素数、$k\ge1$。原根的阶为 $\varphi(m)$，数量为 $\varphi(\varphi(m))$。

对 $\varphi(m)$ 的所有不同质因子 $q$，检查 $\gcd(g,m)=1$ 且 $g^{\varphi(m)/q}\not\equiv1$。每个候选需 $O(\omega(\varphi(m))\log m)$，候选数另计。

若 $g$ 是模奇素数 $p$ 的原根，$g,g+p$ 至少一个是模 $p^2$ 的原根；模 $p^2$ 的原根也是所有 $p^k$ 的原根，取奇数代表后可用于 $2p^k$。

##### 5.2.2 求解方法

1. 求解${p-1}$的所有质因数${q_1,q_2...q_k}$
2. 令$g$从$2\to p-1$，若有$j=1\to k$全都有$g^{(p-1)/q_j}\ \%\ p!= 1$，那么$g=q_i$就是原根

时间复杂度$O(N log^2N)$

**注意，对于固定的模数，可以提前求出来原根直接用而不用每次都单独求**

##### 5.2.3 Code

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
using namespace std;
const ll N = 4e6 + 100, M = 1e9 + 7, INF = 1e13;
ll d[N], P[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void init() {//筛质数
	int Nx = 1e6;
	for(int i = 2; i <= Nx; i++) {
		if(!vis[i]) {}
		for(int j = 1; j <= tot; j++) {
			if(i * P[j] > Nx) break;
			vis[i * P[j]] = true;
			if(i % P[j] == 0) break;
		}
	}
}
bool is_prime(ll x) {
	if(x == 1) return false;//特判 1 不是质数！！ 
	for(int i = 2; i <= sqrt(x); i++) {
		if(x % i == 0) return false;
	}
	return true;
}
ll ksm(ll x, ll y, ll mod) {
	ll ans = 1;
	while(y) {
		if(y & 1) ans = (ans * x) % mod;
		x = (x * x) % mod;
		y >>= 1; 
	}
	return ans;
}
void GetRoot(ll n) {//求质因数以及原根 
	n--; //求的是n-1的质因数 
	ll nx = n, cnt = 0;
	for(int i = 2; i <= sqrt(n); i++) {
		if(vis[i]) continue; //保证是质数 
		if(n % i != 0) continue;
		d[++cnt] = i;//记录质因数 
		while(true) {
			if(nx % i != 0) break;
			nx /= i;
		}
	}
	if(is_prime(nx)) d[++cnt] = nx;//最后剩下的暴力判断即可 
	//上面为求质因数
	for(int i = 2; i <= n; i++) {
		bool F = true;
		for(int j = 1; j <= cnt; j++) {
			if(ksm(i, n / d[j], n + 1) == 1) {
				F = false;
				break;
			}
		}
		if(F) {
			cout << i << " is a YuanGen\n"; 
			break;//找到一个就退出，只需要一个
		}
	}
}
int main() {
	init();
	ll n = read();
	GetRoot(n);
	return 0;
}
//月雩·薇嫭 
```

#### 5.3 有限域根数与单位根筛选
域上非零 $d$ 次多项式至多有 $d$ 个根，故次数至多 $d$ 的多项式由 $d+1$ 个互异点唯一确定。合数模环不满足此结论，如模 $8$ 的 $x^2-1$ 有四个根。

若 $\omega$ 的阶恰为 $n$，则单位根筛选为

$$\sum_{j=0}^{n-1}\omega^{jk}=\begin{cases}n,&n\mid k,\\0,&n\nmid k.\end{cases}$$

仅有 $\omega^n=1$ 不够，须排除更小的阶。

#### 5.4 多项式乘法$FFT$

问题：求$A(x)*B(x)=?$

$A(x),B(x)$都是多项式，一个是$n$阶，一个是$m$阶

如果正常求肯定是$O(n*m)$时间复杂度

如何优化？

##### 5.4.1 Solution

**已知：**

1. 一个$n$阶多项式可以被$n+1$个点确定，即如果知道$n+1$个点可以推出多项式表达式（正常推时间复杂度也是$o(n^2)$）
2. $C(x_i)=A(x_i)*B(x_i)$，即点$(x_i,A(x_i))*(x_i,B(x_i))=(x_i,C(x_i))$

那么我们可以高效预处理$>=n+m+1$个点，求出$A(x_i)$以及$B(x_i)$

再高效转换为$C(x_i)$即可

如何做到？这里就不证明了，，，

$a. $ 通过傅里叶变化可以变成分治求答案（需要运用到复数，即把坐标用复数表示，$complex$类）

$b. $ 再加上一个优化过程即可做到$nlog(n)$求答案

横坐标为$N=2^M$个$x_0...x_{N-1}$，其中$x_i=(cos(\pi/(2*len)),sin(\pi/(2*len)))$(用复数表示)

（**分为$2^M$个点原因是这样能更好的分治，使得每次都能完美分治**）

逆转换时，$x_i=(cos(\pi/(2*len)),-sin(\pi/(2*len)))$

直接给代码

##### 5.4.2 Code

**非必要不要手写$STL,complex$类，除非卡你$STL$ **

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
using namespace std;
const ll N = 4e6 + 100, M = 1e9 + 7, INF = 1e13;
int f[N], Max = 1, cnt;
const double pi = acos(-1.0);//计算 π的值 
complex<double> a[N], b[N]; //stl的complex类
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void FFT(complex<double> *a, int type) {//type 代表类型，同时也是系数 
	for (int i = 0; i < Max; i++) {
        if(i < f[i]) swap(a[i], a[f[i]]);
        //提前变换区间简化操作
    }
    for(int mid = 1; mid < Max; mid <<= 1) { //mid代表长度长度len的一半 
    	double wx = pi / (double)mid;
        //正常来说wx=pi/(len/2), len=mid*2, 这里简化了
    	complex<double> W(cos(wx), type * sin(wx));
    	int len = mid << 1;//区间长度 
    	for(int j = 0; j < Max; j += len) { //枚举每个区间起点 
    		complex<double> w(1, 0);
    		for(int k = 0; k < mid; k++, w = w * W) {//每个区间枚举前一半 
    			complex<double> u = a[j + k];
    			complex<double> v = w * a[j + k + mid];
    			a[j + k] = u + v;
    			a[j + k + mid] = u - v;
			}
		}
	}
}
int main() {
	int n = read(), m = read(); 
	for(int i = 0; i <= n; i++) a[i] = read();
	for(int i = 0; i <= m; i++) b[i] = read();
    Max = 1, cnt = 0;//恢复初始值
	while(Max <= (n + m)) Max <<= 1, cnt++;
	for(int i = 0; i < Max; i++)
		f[i] = (f[i >> 1] >> 1) | ((i & 1) << (cnt - 1));
	FFT(a, 1);//正运算求点坐标 
	FFT(b, 1);//对b正运算换成坐标
	for(int i = 0; i <= Max; i++) a[i] = a[i] * b[i];
	FFT(a, -1);//逆运算 计算系数
	for(int i = 0; i <= n + m; i++) {
		printf("%d ", (int)(a[i].real() / Max + 0.5));
        //最后答案记得除以 2^M
        //以防精度不够，最后 + 0.5
	} 
	return 0;
}
//月雩·薇嫭 
```

讲一下$f_i$如何$swap$来做到优化的

首先$FFT$通过分治来求解，通过区分奇偶幂来分治（即下标区分，$i$代表$x^i$）

其次$FFT$需要$2^M>(n+m+1)$个点，求出最小的$M$

比如说最开始下标分别为$0,1,2,3,4,5,6,7$

那么就分为两组，$0,2,4,6$和$1,3,5,7$（共$8$个点）

下标都重新排为$0,1,2,3$

由此推下去，顺序如果变为$0,4,1,3,1,5,3,7$

这样不用排序，直接从左往右扫一遍就行

#### 5.5 多项式乘法NTT

##### 5.5.1 NTT 的模数与长度条件
radix-2 NTT 要求 $L$ 为 $2$ 的幂、$L\mid p-1$，取 $\omega=g^{(p-1)/L}$，逆变换用 $\omega^{-1},L^{-1}$。

$998244353=119\cdot2^{23}+1$，原根 $3$，最长直接支持 $2^{23}$；卷积需 $L\ge n+m-1$。$10^9+7$ 不能直接做长 radix-2 NTT。

多模 NTT + CRT 重建整数系数时，模数乘积须超过已证明的系数范围；有符号重建还要处理正负。

##### 5.5.2 Solution

假设模数满足生成原根的条件

那么我们可以用$g_1,g_2...g_{2^M}$来替代$FFT$中的$w_n^1,w_n^2...w_n^{2^M}$

**需特别注意，$(p-1)\%2^M$必须为1**

例如，对于常见模数$998244353=119*2^{23}+1$

所以长度$2^M<=2^{23}$

其中$g_i=g^{(p-1)/2^i}$

($g$是原根，$w$是复数)

**相比于$FFT$，$NTT$的无须担心精度问题，但前提条件是模数能生成原根**

具体步骤：

1. 生成原根（参见原根知识点，可以提前求出来）及其单位根和它们的逆元
2. 正运算
3. $C(x)=A(x)*B(x)$
4. 逆运算
5. 归一化：除以$2^M$得到实际答案（**实际上乘上$2^M$的逆元**）

**注意！$NTT$的逆运算用的是乘上$g^i$的逆元，正运算直接乘$g^i$​**

**注意！$NTT$的模数最好只能是$998244353$，且$mod\ \%\ D= 1$（$D$含义见代码），$g$是原根**

**只要存在这样一个$D$​，且有原根，那么这个模数就是友好模数**

**如果不是友好模数，则需要用任意模数$FFT$**

##### 5.5.3 Code

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
using namespace std;
const ll N = 4e6 + 100, M = 998244353, INF = 1e13;
const ll D = pow(2, 15);

ll mod, f[N], wx[N], inv_w[N], g = 3, a[N], b[N];
ll n, m, Max, cnt;

ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
ll ksm(ll x, ll y) {
	ll ans = 1;
	while(y) {
		if(y & 1) ans = (ans * x) % mod;
		x = (x * x) % mod;
		y >>= 1;
	}
	return ans;
}
void init() {
	for(int i = 1; i <= 40; i++) {
		wx[i] = ksm(g, (mod - 1) / (1 << i));
		inv_w[i] = ksm(wx[i], mod - 2);
	}
} 

void NTT(long long *a, int type) {
	for (int i = 0; i < Max; ++i) {
	    if(i < f[i]) swap(a[i], a[f[i]]);
	}
    for(int mid = 1, tx = 1; mid < Max; mid <<= 1, tx++) { 
    	long long W = 0;
    	if(type == 1) W = wx[tx];
    	else W = inv_w[tx];
    	long long len = mid << 1;//区间长度 
    	for(int j = 0; j < Max; j += len) { 
    		ll w = 1;
    		for(int k = 0; k < mid; k++) {//每个区间枚举前一半 
    			long long u = a[j + k];
    			long long v = (w * a[j + k + mid]) % mod;
    			a[j + k] = (u + v) % mod;
    			a[j + k + mid] = (u - v + mod) % mod;
    			w = (w * W) % mod;
			}
		}
	}
    if(type == -1) {
        long long inv_n = ksm(Max, mod - 2);
        for(int i = 0; i <= n + m; i++) a[i] = (a[i] * inv_n) % mod;
    }
}
int main() {
	n = read(), m = read(); mod = read();
	for(int i = 0; i <= n; i++) a[i] = read();
	for(int i = 0; i <= m; i++) b[i] = read();
	Max = 1;
	while(Max <= (n + m)) Max <<= 1, cnt++;
	for(int i = 0; i < Max; i++)
		f[i] = (f[i >> 1] >> 1) | ((i & 1) << (cnt - 1));
	
	//g = Root(mod); //求原根，也可以提前求出来，略过这一步骤
	//详情参见 原根知识点 
	g=xxxxxxx;//原根 g 需要初始化，通过Root(mod)求 
	//如果mod=998244353，g=3
	init();//初始化单位根 
	
	NTT(a, 1); NTT(b, 1);
	for(int i = 0; i <= Max; i++) a[i] = (a[i] * b[i]) % mod;
	NTT(a, -1);
	ll inv_M = ksm(Max, mod - 2);
	for(int i = 0; i <= n + m; i++) {
		cout << a[i] << " ";
	}
	return 0;
}
//月雩·薇嫭 
```

一定要保证$mod$​满足以上条件

#### 5.6 多项式乘法逆

##### 5.6.1 Solution

已知$F(x)$，找到一个函数使得$F(x)*G(x)\equiv 1(mod\ x^n)$

经过一系列推算，得到

$G(x)\equiv 2G^{'}(x)-F(x)G^{'2}(x)\ (mod\ x^n)$

其中，$F(x)*G^{'}(x)\equiv 1(mod\ \ x^{\frac{n}{2}})$

那么我们从最下面递推上来即可

其中$G(x)$中常数系数为$F(x)$常数系数的逆元

##### 5.6.2 Code

一定要注意本篇代码里面原函数$n$代表的是阶数，总体输入数量为$n+1$

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
using namespace std;
const ll N = 4e6 + 100, mod = 998244353, INF = 1e13;
const ll D = pow(2, 15);
ll f[N], wx[N], inv_w[N], g = 3, a[N], b[N];
ll n, m, ans[N], now[N];
ll c[N], d[N], e[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
ll ksm(ll x, ll y) {
	ll ans = 1;
	while(y) {
		if(y & 1) ans = (ans * x) % mod;
		x = (x * x) % mod;
		y >>= 1;
	}
	return ans;
}
void init() {
	for(int i = 1; i <= 25; i++) {//最多23个 
		wx[i] = ksm(g, (mod - 1) / (1 << i));
		inv_w[i] = ksm(wx[i], mod - 2);
	}
} 
void initx(int Max) {
	int cnt = log2(Max);
	for(int i = 0; i < Max; i++)
		f[i] = (f[i >> 1] >> 1) | ((i & 1) << (cnt - 1));
}

void NTT(ll Max, ll *b, ll *a, int type) {
	for(int i = 0; i < Max; i++) a[i] = b[i];
	for (int i = 0; i < Max; ++i) {
	    if(i < f[i]) swap(a[i], a[f[i]]);
	}
    for(int mid = 1, tx = 1; mid < Max; mid <<= 1, tx++) { 
    	ll W = 0;
    	if(type == 1) W = wx[tx];
    	else W = inv_w[tx];
    	ll len = mid << 1;//区间长度 
    	for(int j = 0; j < Max; j += len) { 
    		ll w = 1;
    		for(int k = 0; k < mid; k++) {//每个区间枚举前一半 
    			ll u = a[j + k];
    			ll v = (w * a[j + k + mid]) % mod;
    			a[j + k] = (u + v) % mod;
    			a[j + k + mid] = (u - v + mod) % mod;
    			w = (w * W) % mod;
			}
		}
	}
	if(type == -1) {
		ll inv_M = ksm(Max, mod - 2);
		for(int i = 0; i < Max; i++) a[i] = (a[i] * inv_M) % mod;
	}
}
void Multi(int Max, ll *a, ll *b, ll *c) {
	initx(Max);//重新计算交换数组f
	NTT(Max, a, d, 1); NTT(Max, b, e, 1);
    //分别令d=a正运算，e=b正运算
	for(int i = 0; i < Max; i++) {
		d[i] = (d[i] * e[i]) % mod;
	}
	NTT(Max, d, c, -1);//用c保存d的逆运算
	for(int i = 0; i < Max; i++) d[i] = e[i] = 0;//置零
}
void Solve(int x) {
	int len = 1, Max = 4;
	b[0] = a[0];//用b表示a，代表F系数
	ans[0] = ksm(a[0], mod - 2);//常数系数
	while(len <= n) {
		for(int i = 0; i < Max; i++) now[i] = ans[i];
		Multi(Max, ans, ans, c);//求G(x)*G(x)，用c存下来
		for(int i = len; i < (len << 1); i++) b[i] = a[i];
        //每次区域扩张，b也更新
		Multi(Max, c, b, c);//求F(x)*(G(x)*G(x)),用c存下来
		for(int i = 0; i < (len << 1); i++) {
			ans[i] = (2ll * ans[i] - c[i] + mod) % mod;
            //整体计算
		}
		len <<= 1; Max <<= 1;
	}

}
int main() {
	n = read(); n--; 
	//注意此处代表的为 多少阶的多项式 ！！！ 
	for(int i = 0; i <= n; i++) a[i] = read();
	g = 3;
	init();
	Solve(n);
	for(int i = 0; i <= n; i++) cout << ans[i] << " "; 
	return 0;
}
//月雩·薇嫭 
```

#### 5.7 形式幂级数运算

以下在模质数 $p$ 的域上，截断长度 $n<p$，乘法使用可用的 NTT/任意模数卷积。令 $M(n)$ 为长度 $n$ 的乘法复杂度。

| 运算 | 条件与递推 | 复杂度 |
| --- | --- | --- |
| 求导 | $[x^i]F'=(i+1)f_{i+1}$ | $O(n)$ |
| 积分 | 常数取 $0$，$[x^{i+1}]\int F=f_i/(i+1)$ | $O(n)$ |
| 乘法逆 | $f_0\ne0$，$G\leftarrow G(2-FG)$，每次精度翻倍 | $O(M(n))$，常用卷积下 |
| 对数 | $f_0=1$，$\ln F=\int F'/F$ | $O(M(n))$ |
| 指数 | $f_0=0$，$G\leftarrow G(1+F-\ln G)$，初始 $G=1$ | $O(M(n))$ |
| 平方根 | 常数项存在平方根且 $2g_0\ne0$，$G\leftarrow(G+F/G)/2$ | $O(M(n))$ |
| 整数次幂 | 提取首个非零项 $cx^t$，余项归一化，再做 $c^kx^{tk}\exp(k\ln H)$ | $O(M(n))$ |

牛顿迭代的依据：已有误差为 $O(x^m)$，代入更新式后一次项抵消，误差变成 $O(x^{2m})$。每层计算后截断。

多项式除法先翻转多项式，用除数翻转后的逆求商，再算余数；除数最高项须非零。多点求值使用乘积树取模，插值结合乘积树与导数，常见 $O(M(n)\log n)$。

#### 5.8 分治FFT/NTT

1. $P(x)=\prod_{i=1}^n P_i(x)$，其中$P_i(x)$阶数很小（最多阶数不超过$10$），如何求？（计算$n$个选$i$个的概率）
2. 已知序列$g={g_1,g_2...g_n}$以及$f_0$，求序列$f$，其中$f_i=\sum_{j=1}^if_{i-j}g_j$

##### 5.8.1 Solution-1

对于第一个问题，很好想到

直接分治来求，假设我们已知$\prod_l^{mid}P_i(x)$以及$\prod_{mid + 1}^rP_i(x)$

那么直接相乘便能得到$\prod_l^rP_i(x)$。用$FFT$或者$NTT$​加速

**注意！如果模数$mod=1e9+7$，那么需要把中间$NTT$过程改成任意模数$FFT$！（去抄模板即可，稍微理解一下任意模数$FFT$）**

###### 5.8.1.1 Code

**例题：**[百度之星2023·课件设计](https://www.matiji.net/exam/brushquestion/16/4347/179CE77A7B772D15A8C00DD8198AAC74?from=1)

**Multi()的len一定不要忘了，否则可能会超时**

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 4e6 + 100, mod = 998244353, INF = 1e13;
const ll D = 1ll << 15;//pow(2,15)
ll f[N], wx[N], inv_w[N], g = 3;
ll n, m;
vector<vector<int>> fx;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
ll ksm(ll x, ll y) {
	ll ans = 1;
	while(y) {
		if(y & 1) ans = (ans * x) % mod;
		x = (x * x) % mod;
		y >>= 1;
	}
	return ans;
}
void init() {
	for(int i = 1; i <= 40; i++) {
		wx[i] = ksm(g, (mod - 1) / (1 << i));
		inv_w[i] = ksm(wx[i], mod - 2);
	}
}
void NTT(vector<ll> &a, int type, int Max) {
	for (int i = 0; i < Max; ++i) {
	    if(i < f[i]) swap(a[i], a[f[i]]);
	}
    for(int mid = 1, tx = 1; mid < Max; mid <<= 1, tx++) { 
    	ll W = 0;
    	if(type == 1) W = wx[tx];
    	else W = inv_w[tx];
    	ll len = mid << 1;//区间长度 
    	for(int j = 0; j < Max; j += len) { 
    		ll w = 1;
    		for(int k = 0; k < mid; k++) {//每个区间枚举前一半 
    			ll u = a[j + k];
    			ll v = (w * a[j + k + mid]) % mod;
    			a[j + k] = (u + v) % mod;
    			a[j + k + mid] = (u - v + mod) % mod;
    			w = (w * W) % mod;
			}
		}
	}
	if(type == -1) {
		ll inv_M = ksm(Max, mod - 2);
		for(int i = 0; i < Max; i++) {
			a[i] = (a[i] * inv_M) % mod;
		}
	}
}
vector<ll> Multi(vector<ll> a, vector<ll> b, int len) {
	int Max = 1;
	int cnt = 0;
	while(Max <= len) Max <<= 1, cnt++;
	a.resize(Max + 3); b.resize(Max + 3);
	for(int i = 0; i < Max; i++) 
		f[i] = (f[i >> 1] >> 1) | ((i & 1) << (cnt - 1));
	NTT(a, 1, Max); NTT(b, 1, Max);
	for(int i = 0; i < Max; i++) a[i] = (a[i] * b[i]) % mod;
	NTT(a, -1, Max);
	return a;
}
pair<int, vector<ll>> Solve(int l, int r) {
    //注意！如果模数$mod=1e9+7$，那么需要把中间$NTT$过程改成任意模数$FFT$！
	if(l == r) return {fx[l].size() - 1, fx[l]};//这里注意可能会改成别的值
	int mid = (l + r) >> 1;
	pair<int, vector<int>> ansl = Solve(l, mid);
	pair<int, vector<int>> ansr = Solve(mid + 1, r);
	int len = ansl.first + ansr.first;
	vector<int> ansx = Multi(ansl.second, ansr.second, len);
	ansx.resize(len + 1);
	return {len, ansx};
    //Multi的len一定不要忘了，否则可能会超时
}
signed main() {
	g = 3; init();
	n = read();
	fx.resize(n + 5);
	for(int i = 1; i <= n; i++) {
		int sz = read();
		for(int j = 1; j <= sz; j++) {
			int x = read();
			fx[i].push_back(x);//第i个多项式是f[i]=\sum fx[i][0]*x^i
            //顺序别弄反了!!!，从小到大项数增大
			//可能不是直接输入，可能是需要自己构造
		}
	}
	vector<int> ans = Solve(1, n).second;
	for(int i = 0; i < ans.size(); i++) cout << ans[i] << " ";
	return 0;
}
//月雩·薇嫭 
```

##### 5.8.2 Solution-2

假设一个区间$[l,r]$我们已经知道了$f_{l\to mid}$

那么这一部分对于$f_{mid+1\to r}$中每一个系数的贡献为

$△f_i=\sum_{j=l}^{mid}f_j*g_{i-j}$，其中$i\in [mid+1,r]$

$g:[1,r-l]$（$g$的范围）

所以求出来区间$[l,mid]$之后可以更新$[mid+1,r]$中$f$的值



列两个多项式：$A(x)$系数为${f_l,f_{l+1}...f_{mid}}$

$B(x)$系数为${g_1,g_2...g_{r-l}}$

假设$A(x)*B(x)=\sum_{i=0}^{r-l+mid}c_ix^x$（$c_i$为系数）

那么最后$f_i+=c_i$（$i\in [mid+1,r]$）



用$NTT$实现多项式乘法

然后依次分治求即可

优化方法：$Multi$函数里面长度不用$r-l+mid=1.5(r-l)$，只需要$0.66(r-l)$即可，因为本来$NTT$或者$FFT$就会把长度扩大到两倍左右（我没验证过，谨慎使用）

###### 5.8.2.1 伪代码：

```c++
void Solve(int l, int r) {
    if(l == r) return {
        if(!l) f[l] = 1;//规定的f[0]=1
        return;
    }
    int mid = (l + r) >> 1;
    Solve(l, mid);//先预处理[l,mid]
    Multi(f:[l->mid], g:[1->r-l],r-l+1+mid);//伪代码，[]代表计算区间，需要用一个新的vector存下来再计算
    merge();//合并新增值
    Solve(mid + 1, r);//再计算[mid+1,r]
    return;
}
```

#### 5.9 任意模数多项式乘法(高精度$FFT$)

假设多项式系数特别大（最后对其取模），并且模数不固定（**即无法确定是否能生成原根**，所以不能用$NTT$），直接用$FFT$​必定掉精度，所以需要用特别的方法

##### 5.9.1 Solution

假设$F(x)=A(x)+d*B(x),\ G(x)=C(x)+d*D(x)$

（即$A(x)$系数为$F(x)\%d$，$B(x)$系数为$F(x)/d$）

那么$F(x)*G(x)=A(x)C(x)+d*(A(x)D(x)+B(x)C(x))+d^2*B(x)D(x)$

若令$T(x)=C(x)+i*D(x)$

那么通过$A(x)*T(x),\ B(x)*T(x)$便是能得到上述式子需要的四个表达式

那么就很简单了

1. 对$A(x),B(x),T(x)$各做一次$DFT$（即$FFT$正运算）
2. $A(x)*=T(x),\ B(x)*=T(x)$
3. 对$A(x),\ B(x)$各做一次$IDFT$（即$FFT$逆运算）
4. 归一化，$A[i].real() / 2^M + 0.5$，其他三个亦是如此
5. $ans[i]=ar+(ai+br)*d+bi*d^2$，其中$ar,ai,br,bi$含义见$code$

**注意！！记得用$long double$，否则精度仍然有问题**

$d$的取值，一般取到$2^{15}$，再大精度可能不准，非必要不取大

##### 5.9.2 Code

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 4e6 + 100, M = 1e9 + 7, INF = 1e13;
const ll D = pow(2, 15);

ll mod, f[N], a[N];
int n, m, Max, cnt;
const long double pi = acos(-1.0);//计算 π的值 
//记得用long double
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}

complex<long double> A[N], B[N], T[N];
void FFT(complex<long double> *a, int type) {//FFT模板
	for (int i = 0; i < Max; ++i) {
        if(i < f[i]) swap(a[i], a[f[i]]);
    }
    for(int mid = 1; mid < Max; mid <<= 1) {
    	complex<long double> W(cos(pi / mid), type * sin(pi / mid));
    	int len = mid << 1;
    	for(int j = 0; j < Max; j += len) { 
    		complex<long double> w(1, 0);
    		for(int k = 0; k < mid; k++, w = w * W) {
    			complex<long double> u = a[j + k];
    			complex<long double> v = w * a[j + k + mid];
    			a[j + k] = u + v;
    			a[j + k + mid] = u - v;
			}
		}
	}
}
complex<long double> Get(complex<long double> x) {
	long double xr = x.real(), xi = x.imag();
	xr = xr / Max + 0.5;
	xi = xi / Max + 0.5;
	//先用long double计算，以免掉精度 
	
	ll xrr = xr, xii = xi;
	xrr %= mod, xii %=mod;
	//+0.5之后能转换为整型，再取模 
	
	x.real(xrr); x.imag(xii);//重新赋值 
	return x;
}
signed main() {
	n = read(), m = read(), mod = read();
	for(int i = 0; i <= n; i++) {
		int x = read();
		A[i].real((x % D));
		B[i].real((x / D));
        //初始化
	}
	for(int i = 0; i <= m; i++) {
		int x = read();
		T[i].real((x % D));
		T[i].imag((x / D));
	}
	Max = 1;
	while(Max <= (n + m)) Max <<= 1, cnt++;
	for(int i = 0; i < Max; i++)
		f[i] = (f[i >> 1] >> 1) | ((i & 1) << (cnt - 1));	
	FFT(A, 1); FFT(B, 1); FFT(T, 1);//正运算

	for(int i = 0; i < Max; i++) {
		A[i] = A[i] * T[i];
		B[i] = B[i] * T[i];
	}
	FFT(A, -1); FFT(B, -1);//逆运算
	for(int i = 0; i <= n + m; i++) {
		A[i] = Get(A[i]);//归一化
		B[i] = Get(B[i]);
		ll ar = A[i].real(), ai = A[i].imag();
		ll br = B[i].real(), bi = B[i].imag();
		ll ans = (ai + br) * D; ans %= mod;
		ans = (ans + ar) % mod;
		ans = (ans + (bi * D * D)) % mod;//计算答案(ans即当前^i的系数)
         a[i] = ans;//记录答案
		cout << ans << " ";//这里不一定需要，视情况而定
	}
	return 0;
}
//月雩·薇嫭 
```



### 6. 拉格朗日插值及应用

假设已知多项式函数$f(x)$的$n$个点$(x_i,y_i)$，$f(x)$最高项为$x^n$，且对于$i\ne j,\ x_i\ne x_j$，那$f(x)$表达式唯一确定，我们需要求的是$f(k)=?$

使用高斯消元时间复杂度为$O(n^3)$且有精度问题，而拉格朗日插值可以把时间复杂度降到$O(n^2)$甚至是$O(n)$，因为求$f(k)$并不用求出系数

#### 6.1 Solution

首先，已知$n$个点一定能推出这个多项式，那么我们只需要构造一个式子，使得$k=x_i$的时候式子恰好等于$y_i$，那这个式子就是$f(x)$

很容易想到$f(x)=\sum_{i=1}^n y_i \cdot \Pi_{j=1,j\ne i}^n \frac{(x-x_j)}{x_i-x_j}$

当$x=x_c$的时候，除了$i=c$的时候，其它项都包含$x-x_c$，所以其它项为0

那么$f(x_c)=y_c\cdot \Pi_{j=1,j\ne c}^n \frac{(x_c-x_j)}{x_c-x_j}=y_c$

**所以这个式子即为$f(x)$，即$f(k)=\sum_{i=1}^n y_i \cdot \Pi_{j=1,j\ne i}^n \frac{(k-x_j)}{x_i-x_j}$**​

直接求的时间复杂度为$O(n^2)$（应该不需要给代码了吧，够简洁了，多算一次$Inv$就行了）

#### 6.2 特殊优化$O(n)$

**注意，当且仅当$x_i=i$时可以优化**

当满足上述条件的时候，原式变为$\Pi_{j=1,j\ne i}^n \frac{k-j}{i-j}$，很显然可以发现是一个关于前缀积，后缀积以及阶乘有关问题，需要注意的是要考虑$i-j\leq0$的时候的奇偶性，需不需要乘以$-1$

#### 6.3 连续点插值与大下标幂和
已知次数至多 $d$ 的 $f$ 在 $0,\ldots,d$ 的值 $y_i$，则

$$f(t)=\sum_{i=0}^dy_i\frac{\prod_{j\ne i}(t-j)}{(-1)^{d-i}i!(d-i)!}.$$

分子用前后缀积，预处理和单次求值均 $O(d)$；$t$ 为采样点时直接返回。素数模数要求 $d<p$；合数模数下互异不保证差值可逆。

固定 $k\ge0$，$F(n)=\sum_{i=1}^ni^k$ 在特征 $0$ 中次数为 $k+1$。模素数且 $k+1<p$ 时，预处理 $F(0),\ldots,F(k+1)$，按 $n\bmod p$ 求值。$k=p-1$ 时整段 $p$ 个整数的幂和为 $-1$，不能丢掉完整段数。

#### 6.4 快速拉格朗日插值·一般优化$O(nlog^2 n)$

考虑另一个多项式$P(x)=\Pi_{i=1}^n (x-x_i)$

那么显然有$P'(x_k)=\Pi_{i=1,i\ne k}^n (x_k-x_i)$

对于$P(x)$显然可以用**分治$FFT$来做**，时间复杂度$O(nlogn)$

**<span style=" color: red; padding: 2px 2px; border-radius: 3px;">后面需要用到多项式多点求值，暂时不会，以后补充</span>**

##### 6.4.1 Code

````c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 4e6 + 100, mod = 998244353, INF = 1e13;	
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
int ksm(int x, int y) {
	int ans = 1;
	x = (x + mod) % mod;
	while(y) {
		if(y & 1) ans = (ans * x) % mod;
		x = (x * x) % mod;
		y >>= 1; 
	}
	return ans;
}
struct DC_FFT {
	static const ll mod = 998244353, g = 3, D = (1ll << 15);
	static vector<int> work(int n, const vector<vector<int>> &_fx) {
		DC_FFT sl;
		fx = _fx;
		wx.resize(42);
		inv_w.resize(42);
		sl.init();
		vector<int> ans = sl.Solve(1, n).second;
		return ans;
	}
	private:
		static vector<int> wx, inv_w;
		static vector<vector<int>> fx;
		static ll ksm(ll x, ll y) {
			ll ans = 1;
			while(y) {
				if(y & 1) ans = (ans * x) % mod;
				x = (x * x) % mod;
				y >>= 1;
			}
			return ans;
		}
		static void init() {
			for(int i = 1; i <= 40; i++) {
				wx[i] = ksm(g, (mod - 1) / (1 << i));
				inv_w[i] = ksm(wx[i], mod - 2);
			}
		}
		static void NTT(vector<ll> &a, int type, int Max, vector<int> &f) {
			for (int i = 0; i < Max; ++i) {
			    if(i < f[i]) swap(a[i], a[f[i]]);
			}
		    for(int mid = 1, tx = 1; mid < Max; mid <<= 1, tx++) { 
		    	ll W = 0;
		    	if(type == 1) W = wx[tx];
		    	else W = inv_w[tx];
		    	ll len = mid << 1;//区间长度 
		    	for(int j = 0; j < Max; j += len) { 
		    		ll w = 1;
		    		for(int k = 0; k < mid; k++) {//每个区间枚举前一半 
		    			ll u = a[j + k];
		    			ll v = (w * a[j + k + mid]) % mod;
		    			a[j + k] = (u + v) % mod;
		    			a[j + k + mid] = (u - v + mod) % mod;
		    			w = (w * W) % mod;
					}
				}
			}
			if(type == -1) {
				ll inv_M = ksm(Max, mod - 2);
				for(int i = 0; i < Max; i++) {
					a[i] = (a[i] * inv_M) % mod;
				}
			}
		}
		static vector<ll> Multi(vector<ll> a, vector<ll> b, int len) {
			int Max = 1;
			int cnt = 0;
			while(Max <= len) Max <<= 1, cnt++;
			a.resize(Max + 3); b.resize(Max + 3);
			vector<int> f;
			f.resize(Max + 1);
			for(int i = 0; i < Max; i++) 
				f[i] = (f[i >> 1] >> 1) | ((i & 1) << (cnt - 1));
			NTT(a, 1, Max, f); NTT(b, 1, Max, f);
			for(int i = 0; i < Max; i++) a[i] = (a[i] * b[i]) % mod;
			NTT(a, -1, Max, f);
			return a;
		}
		static pair<int, vector<ll>> Solve(int l, int r) {
			if(l == r) return {fx[l].size() - 1, fx[l]};//这里注意可能会改成别的值
			int mid = (l + r) >> 1;
			pair<int, vector<int>> ansl = Solve(l, mid);
			pair<int, vector<int>> ansr = Solve(mid + 1, r);
			int len = ansl.first + ansr.first;
			vector<int> ansx = Multi(ansl.second, ansr.second, len);
			ansx.resize(len + 1);
			return {len, ansx};
		    //Multi的len一定不要忘了，否则可能会超时
		}
};
vector<int> DC_FFT::wx;
vector<int> DC_FFT::inv_w;
vector<vector<int>> DC_FFT::fx;

//Poly begin
int rev[N], lim, g[20][N], Max, vv;
void upd(int& a){a += a >> 31 & mod;}
void init(int n){
    int l = -1;
    for(lim = 1; lim < n; lim <<= 1) ++l; Max = l + 1;
    for(int i = 1; i < lim; ++i)
		rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << l);
	vv = ksm(lim, mod - 2);
}
void NTT(int*a,int f){
    for(int i=1;i<lim;++i)if(i<rev[i])std::swap(a[i],a[rev[i]]);
    for(int i=0;i<Max;++i){
        const int*G=g[i],c=1<<i;
        for(int j=0;j<lim;j+=c<<1)
        for(int k=0;k<c;++k){
            const int x=a[j+k],y=a[j+k+c]*(ll)G[k]%mod;
            upd(a[j+k]+=y-mod),upd(a[j+k+c]=x-y);
        }
    }
    if(!f){
        for(int i=0;i<lim;++i)a[i]=(ll)a[i]*vv%mod;
        std::reverse(a+1,a+lim);
    }
}
void INV(const int*a, int*B, int n){
    if(n == 1){
        *B = ksm(*a, mod - 2);
        return;
    }
    INV(a, B, n + 1 >> 1);
    init(n << 1);
    static int A[N];
    for(int i = 0; i < n; ++i) A[i] = a[i];
    for(int i = n; i < lim; ++i) A[i]=0;
    NTT(A, 1), NTT(B, 1);
    for(int i = 0; i < lim; ++i)
		B[i] = B[i] * (2 - (ll)A[i] * B[i] % mod + mod) % mod;
    NTT(B, 0);
    for(int i = n; i < lim; ++i) B[i] = 0;
}
void REV(int*A, int n) {std::reverse(A, A + n + 1);}
void MOD(const int*a, const int*b, int*R, int n, int m){
    static int A[N], B[N], D[N];
    for(int i = 0; i < n << 1; ++i) D[i] = 0;
    for(int i = 0; i <= m; ++i) B[i] = b[i];
    REV(B, m);
    for(int i = n - m + 1; i < n << 1; ++i) B[i] = 0;
    INV(B, D, n - m + 1);
    init(n - m + 1 << 1);
    for(int i = 0; i <= n - m + 1; ++i) A[i] = a[n - i];
    for(int i = n - m + 2; i < lim; ++i) A[i] = 0;
    NTT(A, 1), NTT(D, 1);
    for(int i = 0; i < lim; ++i) D[i] = (ll)D[i] * A[i] % mod;
    NTT(D, 0);
    REV(D, n - m);
    init(n + 1 << 1);
    for(int i = n - m + 1; i < lim; ++i) D[i] = 0;
    for(int i = 0; i < lim; ++i) A[i] = B[i] = 0;
    for(int i = 0; i <= m; ++i) B[i] = b[i];
    for(int i = 0; i <= n; ++i) A[i] = a[i];
    NTT(B, 1), NTT(D, 1);
    for(int i = 0; i < lim; ++i) B[i] = (ll)B[i] * D[i] % mod;
    NTT(B, 0);
    for(int i = 0; i < m; ++i) upd(R[i] = A[i] - B[i]);
}
//Poly end
int A[N], a[N], *P[N], len[N];
void solve(int l, int r, int o){
    if(l == r){
        len[o] = 1;
        P[o] = new int[2];
        upd(P[o][0] =- a[l]), P[o][1] = 1;
        return;
    }
    const int mid = l + r >> 1, L = o << 1, R = L | 1;
    solve(l, mid, L), solve(mid + 1, r, R);
    len[o] = len[L] + len[R];
    P[o] = new int[len[o] + 1];
    init(len[o] + 1 << 1);
    static int A[N], B[N];
    for(int i = len[L]; ~i; --i) A[i] = P[L][i];
    for(int i = len[L] + 1; i < lim; ++i) A[i] = 0;
    for(int i = len[R]; ~i; --i) B[i] = P[R][i];
    for(int i = len[R] + 1; i < lim; ++i) B[i] = 0;
    NTT(A, 1), NTT(B, 1);
    for(int i = 0; i < lim; ++i) A[i] = (ll) A[i] * B[i] % mod;
    NTT(A, 0);
    for(int i = len[o]; ~i; --i) P[o][i] = A[i];
}
int cnt = 0;
vector<int> gxx;
void solve(int l, int r, int o, const int*A){
    if(l == r) {gxx.push_back(*A);return;}
    const int mid = l + r >> 1, L = o << 1, R = L | 1;
    int B[len[o] + 2 << 1];
    MOD(A, P[L], B, len[o] - 1, len[L]);
    solve(l, mid, L, B);
    MOD(A, P[R], B, len[o] - 1, len[R]);
    solve(mid + 1, r, R, B);
}
void work(int _n, int _m, vector<int>& fx, vector<int> x) {
	int n = 0, m = 0;
    for(int i = 0; i < 19; ++i){
        int* G = g[i];
        G[0] = 1;
        const int gi = G[1] = ksm(3, (mod - 1) / (1 << i+1));
        for(int j = 2; j < 1 << i; ++j)
			G[j] = (ll) G[j - 1] * gi % mod;
    }
    n = _n - 1, m = _m;
    for(int i = 0; i <= n; i++){
    	A[i] = fx[i];
	}
    for(int i = 1; i <= m; i++){
    	a[i] = x[i];
	}
    solve(1, m, 1);
    if(n >= m) MOD(A, P[1], A, n, m);
    solve(1, m, 1, A);
}

void Deri(vector<int> &gx) {
	for(int i = 0; i < gx.size() - 1; i++) {
		gx[i] = ((i + 1) * gx[i + 1]) % mod;
	//	cout << gx[i] << " ";
	}//cout << endl;
}
int calc(int k, vector<int> &gg) {
	int sum = 0;
	for(int i = 0; i < gg.size(); i++) {
		int now = 0;
		now = ksm(k, i);
		now = (now * gg[i]) % mod;
		sum = (sum + now) % mod;
	}
	return sum;
}
signed main(){
	//freopen("1.in", "r", stdin);
	int n = read(), k = read();//已知n个点，求f(k) 
	vector<int> x, y;
	x.resize(n + 5);
	y.resize(n + 5);
	vector<vector<int>> fx;
	fx.resize(n + 5);
	for(int i = 1; i <= n; i++) {
		x[i] = read();//输入n个点对(xi,yi) 
		y[i] = read();
		fx[i].push_back(-x[i]);
		fx[i].push_back(1); 
	}
	DC_FFT sol;
	vector<int> gg = sol.work(n, fx);//分治FFT 
	vector<int> gx = gg;
	Deri(gx);//求导 
	gx.resize(gx.size() - 1);
	work(gx.size(), n, gx, x);//多项式多点求值 
	//gxx是g'的具体值
	//f(k)=gg(k)*\sum (yi/gxx(i))*inv(k-xi)
	int ggk = calc(k, gg);//gg(k) 

	int ANS = 0;
	for(int i = 1; i <= n; i++) {//O(nlogn)求和 
		int inv1 = ksm(k - x[i], mod - 2);
		int inv2 = ksm(gxx[i - 1], mod - 2);
		int now = (y[i] * inv2) % mod;
		now = (now * inv1) % mod;
		ANS = (ANS + now) % mod;
	}
	ANS = (ANS * ggk) % mod;
	cout << ANS;
    return 0;
}
//月雩·薇嫭 
/*
941094
*/
````





### 7. 扩展欧几里得、同余方程与 CRT

这里直接讲$a·x+b·y=d$（假设$a,\ b,\ d$都是正整数）​

> [!IMPORTANT]
>
> 如果$b \% \gcd(a, x)\ne 0$那么这组方程无解

$exgcd$求的是$a·x+b·y=\gcd(a,b)$的一组解

#### 7.1 基本代码

```c++
int Exgcd(int a, int b, int &x, int &y) {
	if (!b) {
        x = 1;
        y = 0;
        return a;
    }
  	int d = Exgcd(b, a % b, x, y);
  	int t = x;
  	x = y;
  	y = t - (a / b) * y;
  	return d;
}
void solve(int a, int b, int d) {
    int x, y;
    int g = Exgcd(a, b, x, y);//返回值是gcd，x和y自动赋值
    if(d % g != 0) return false;//无解
    x = x * (d / g); y = y * (d / g);//此时(x, y)即为一组解
}
```

#### 7.2 通解

得到一组解$(x_0,\ y_0)$​之后（通过$exgcd$求得的$(x_0,\ y_0)$记得先 乘上$\frac{d}{g}$才对），可以得到通解：

$\begin{cases}
x = x_0 + t · \frac{b}{g} \\ \\
y = y_0 - t · \frac{a}{g}
\end{cases}$​​

#### 7.3 最小非负整数解

以$x$为例，写出不等式可以有：$x_0+t·\frac{b}{g} >= 0$

于是有$t >= -x_0/(\frac{b}{g})$

这里可以用到向上取整得到最小的$t$​

```c++
int calc_up(int x, int y) {
	if(x % y == 0) return x / y;
	if((x <= 0 && y < 0) || (x >= 0 && y > 0)) //异号时需特判
		return x / y + 1;
	return x / y;
}
```





#### 7.4 带范围的整数解
$a,b$ 不全为 $0$ 时，$ax+by=c$ 有整数解当且仅当 $g=\gcd(a,b)\mid c$。将 $x,y$ 的范围分别变成参数 $t$ 的整数区间并求交，可求解数与线性目标最值。

$a=b=0$ 时仅看 $c=0$；某个系数为 $0$ 时直接约束另一个变量。系数乘 $c/g$ 及中间乘积也要防溢出。

#### 7.5 一元线性同余
对正模数 $m$，令 $g=\gcd(a,m),h=m/g$。$ax\equiv b\pmod m$ 有解当且仅当 $g\mid b$；有解时

$$x_0\equiv\frac bg\left(\frac ag\right)^{-1}\pmod h,\qquad x=x_0+th.$$

$h=1$ 时取 $x_0=0$。模 $m$ 恰有 $g$ 个解；区间 $[L,R]$ 内的解数为

$$\max\left(0,\left\lfloor\frac{R-x_0}{h}\right\rfloor-\left\lceil\frac{L-x_0}{h}\right\rceil+1\right).$$

一次求解 $O(\log m)$。负参数使用数学意义的上下取整，模 $1$ 直接处理。

#### 7.6 中国剩余定理 CRT
模数 $m_i$ 两两互素时，$x\equiv a_i\pmod{m_i}$ 在模 $M=\prod m_i$ 下唯一。令 $M_i=M/m_i$：

$$x\equiv\sum_i a_iM_i(M_i^{-1}\bmod m_i)\pmod M.$$

常用于素数幂下分别求解后合并。常规扩欧实现约 $O(k\log M)$，前提是模数及必要中间量可表示。

#### 7.7 扩展 CRT
已有 $x\equiv r\pmod M$，再合并 $x\equiv a\pmod m$。代入 $x=r+Mt$：

$$Mt\equiv a-r\pmod m.$$

令 $d=\gcd(M,m)$。$d\nmid(a-r)$ 则无解；否则

$$t\equiv\frac{a-r}{d}\left(\frac Md\right)^{-1}\pmod{m/d},\quad L=M(m/d),\quad r'=(r+Mt)\bmod L.$$

$m/d=1$ 时取 $t=0$。负差值规范化；先判断可解再整除，不能直接对原来的 $M$ 模 $m$ 求逆。新模数为 $\operatorname{lcm}(M,m)$，乘积和 lcm 均需防溢出。

### 8. 模运算、离散对数与模方程

#### 8.1 快速乘&快速幂

##### 8.1.1 快速乘

又称：龟速乘

###### 8.1.1.1 用途

- 大数乘法
- 模运算优化
- 避免数值溢出

###### 8.1.1.2 代码

```cpp
long long fast_multiply(long long a, long long b, long long p) {
    long long res = 0;
    a = (a + p) % p;//十分重要！！！
    while (b > 0) {
        if (b & 1) res = (res + a) % p;
        a = (a + a) % p;
        b >>= 1;
    }
    return res;
}
```

##### 8.1.2 快速幂

###### 8.1.2.1 用途

- 大数幂运算
- 模幂运算优化
- 提高幂运算效率

###### 8.1.2.2 代码

```cpp
ll ksm(ll x, ll y) {
    ll ans = 1;
    x = (x + M) % M;
    while(y) {
        if(y & 1) ans = (ans * x) % M;
        x = (x * x) % M;
        y >>= 1;
    }
    return ans;
}
```

#### 8.2 逆元的多种求法

**8.2.7 进阶版可以处理几乎所有情况！**

##### 8.2.1 逆元的适用条件
$a^{-1}\pmod m$ 存在当且仅当 $\gcd(a,m)=1$。扩欧适用于任意正模数；费马法要求素数模数且 $a\not\equiv0$；欧拉法还需先求 $\varphi(m)$。

线性递推 $1\sim n$ 的逆元要求素数模数 $p$ 且 $n<p$，不能直接推广到合数。任意一批数的前缀积求逆法只要求每个数可逆，合数模数也能用；一次求逆后总计 $O(n+\log m)$。

##### 8.2.2 Method 1

正序线性求逆元，时间复杂度$O(n)$

适用：预处理，$n$不是很大的时候

```c++
inv[1] = 1;
for (int i = 2; i <= n; i++) {
    inv[i] = (Mod - Mod / i) * inv[Mod % i] % Mod;
}
```

##### 8.2.3 Method 2

逆序线性求逆元

**但是注意，此处逆元求的是  阶乘  的逆元！！**

**只有在求组合数才会用到**

时间复杂度$O(n)$

```c++
fac[0] = 1;
for(int i = 1; i <= n; i++) fac[i] = (fac[i -1] * i) % mod;
inv_fac[n] = ksm(fac[n], Mod - 2); //费马小定理求逆元
for (int i = n - 1; i >= 0; i--) {
    inv_fac[i] = inv_fac[i + 1] * (i + 1) % Mod;
}
```

##### 8.2.4 Method 3

求单个逆元，时间复杂度$O(log(n))$

**条件：Mod为质数**

```c++
inv = ksm(a, Mod - 2);//a的逆元
```

$a^{\varphi (M)} \equiv 1\ (mod\ M)$​

所以通项为：$inv=ksm(a,\varphi (M)-1)$，条件：$gcd(a,M)=1$

##### 8.2.5 Method 4

**如果模数不为质数，那只能用$method4$或者$method3$的通项公式！**

求单个逆元，时间复杂度$O(log(n))$

**适用于所有情况**

求$a$在$Mod$意义下的逆元

用$Exgcd$求：$a*x+Mod*y = gcd(a,Mod)$令$t=gcd(a,Mod)$，$x$即为逆元

**注意，若t不等于1则a在Mod意义下无逆元**

```c++
void ExGcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return;
    }
    ll x1, y1;
    ExGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
}
ll GetInv(ll a, ll Mod) {
    ll x, y
    ExGcd(a, Mod, x, y);
    if(x < 0) x += Mod;
    return x;
}
```

##### 8.2.6 Method 5

如果需要求$a^0,a^1...a^n$对于$M$(质数)的逆元

```c++
inv[0] = 1;
inv[1] = ksm(a, M - 2);
for(int i = 2; i <= n; i++) {
    inv[i] = inv[i - 1] * inv[1];
    inv[i] %= M;
    //逆元可以相乘
}
```

##### 8.2.7 进阶版：$O(n)$​求$n$个数的逆元

求$n$个数在$mod$意义下的逆元（$n=1e7$​）

现在计算前 n 个数的前缀积， 记为 $s_i= \prod_{j=1}^ia_j=s_{i - 1}*a_i$

然后使用快速幂或扩展欧几里得法计算求 $s_n$ 的逆元，记为 $sv_n$

因为 $sv_n$ 是 $n$ 个数的积的逆元，所以当我们把它乘上 $a_n$ 时，就会和 $a_n$ 的逆元抵消，于是就得到了 $a_i$ 到 $a_{n-1}$ 的积的逆元，记为 $sv_{n-1}$

同理我们可以依次计算出所有的 $sv_i$ 于是 $a_i^{-1}$ 就可以用 $s_{i-1} \times sv_{i}$ 求得

时间复杂度：$O(n+\log(mod))$

```c++
for(int i = 1; i <= n; i++) cin >> a[i];
s[0] = 1;
for (int i = 1; i <= n; ++i) s[i] = s[i - 1] * a[i] % p;
sv[n] = ksm(s[n], p - 2);
for (int i = n; i >= 1; --i) sv[i - 1] = sv[i] * a[i] % p;
for (int i = 1; i <= n; ++i) inva[i] = sv[i] * s[i - 1] % p;
```



#### 8.3 分母不可逆时的除法
1. 先在整数式中约分，再判断分母是否可逆。
2. 改成 $Bx\equiv A\pmod m$，按线性同余求解；结果可能不唯一。
3. 已知 $B>0,B\mid A$，可提升模数：

$$r=A\bmod(Bm),\quad0\le r<Bm,\qquad\frac AB\bmod m=\frac rB.$$

4. 模素数幂时，先抵消分子、分母的 $p$ 因子，只对单位部分求逆。

仅知 $A\bmod m$ 通常不能恢复商；提升后的模数和中间乘积也不能溢出。

#### 8.4 快速幂同步求等比和
同时求 $P_n=a^n,S_n=\sum_{i=0}^{n-1}a^i$，初值 $(P_0,S_0)=(1,0)$：

$$P_{2n}=P_n^2,\quad S_{2n}=S_n(1+P_n),\qquad P_{2n+1}=aP_{2n},\quad S_{2n+1}=S_{2n}+P_{2n}.$$

$O(\log n)$ 次环运算，任意正模数均可，分母 $a-1$ 无需可逆。

#### 8.5 欧拉定理、降幂与 Carmichael 函数

##### 8.5.1 前置：欧拉定理

伟大的公式：$a^{\varphi (M)} \equiv 1\ (mod\ M)$

（**当$gcd(a,M)=1$的时候成立**）

##### 8.5.2 欧拉降幂

众所周知，当$a^b$非常大的时候，可以运用快速幂计算

但若是$b$也非常大呢？

假设我们需要求一个式子：$a^b\ mod\ M=?$

假设$gcd(a,M)=1$，那么显然$a^b mod\ M=a^{b\%\varphi (M)} mod\ M$

若$gcd(a,M)!=1$，那么直接给出答案（我也不会推）

通项公式：**$a^b mod\ M=a^{b\%\varphi (M) + \varphi (M)} mod\ M$​**

特殊情况（一般都是特殊情况）：**当$M$为质数的时候，$a^b mod\ M = a^{b\%(M-1)} mod\ M$**

```c++
\varphi 欧拉函数
```

##### 8.5.3 费马小定理与 Carmichael 函数
素数 $p$ 满足 $a^p\equiv a\pmod p$，$p\nmid a$ 时 $a^{p-1}\equiv1$。单位群的统一最小周期为 Carmichael 函数 $\lambda(m)$，且 $\lambda(m)\mid\varphi(m)$：

$$\lambda\left(\prod p_i^{e_i}\right)=\operatorname{lcm}_i\lambda(p_i^{e_i}),\qquad\lambda(p^e)=p^{e-1}(p-1)\ (p\text{ 为奇素数}),$$
$$\lambda(2)=1,\quad\lambda(4)=2,\quad\lambda(2^e)=2^{e-2}\ (e\ge3).$$

求这些函数通常先分解模数，分解成本另计。



#### 8.6 乘法阶
$\gcd(a,m)=1$ 时，$\operatorname{ord}_m(a)$ 是使 $a^d\equiv1\pmod m$ 的最小正整数：

$$\operatorname{ord}_m(a)\mid\lambda(m)\mid\varphi(m),\quad a^k\equiv1\iff\operatorname{ord}_m(a)\mid k,\quad\operatorname{ord}_m(a^k)=\frac{\operatorname{ord}_m(a)}{\gcd(\operatorname{ord}_m(a),k)}.$$

已知阶的倍数 $D$ 及其分解，从 $d=D$ 开始，对每个质因子 $q$，只要 $q\mid d$ 且 $a^{d/q}\equiv1$ 就除去 $q$。每次快速幂 $O(\log m)$。

常用于循环节、全 $1$ 数整除、最小指数。非互素幂序列可能有非循环前缀。

#### 8.7 BSGS
求最小 $x\ge0$，使 $a^x\equiv b\pmod m$。标准 BSGS 要求 $\gcd(a,m)=1$；此时 $b$ 不可逆则无解，无需整个模数存在原根。

搜索 $0\le x<U$，令 $s=\lceil\sqrt U\rceil,x=is+j$：

$$a^j\equiv b(a^{-s})^i\pmod m,\qquad0\le j<s.$$

存 baby step $a^j$，相同余数保留最小 $j$；按 $i$ 递增查 giant step，检查 $is+j<U$。可取 $U=m$，已知阶或其上界时进一步缩小。哈希期望时间、空间 $O(\sqrt U)$。

$b\equiv1$ 时先看 $x=0$；$m\approx10^{18}$ 时 $\sqrt m$ 的存储量通常不可接受。

#### 8.8 exBSGS
保留原底数 $a$，维护模数 $m$、右端 $b$、系数 $c=1$、剥离次数 $k=0$，始终对应

$$c\,a^{x-k}\equiv b\pmod m,\qquad x\ge k.$$

先检查 $x=0$，然后反复取 $d=\gcd(a,m)>1$：

1. 若 $c\equiv b\pmod m$，返回 $k$；若 $d\nmid b$，无解。
2. 更新 $m\leftarrow m/d,b\leftarrow b/d,c\leftarrow c(a/d)\bmod m,k\leftarrow k+1$，再检查前缀解；$m=1$ 返回 $k$。
3. 最终互素后，BSGS 解 $a^y\equiv bc^{-1}\pmod m$，答案 $y+k$。

缩模至多 $O(\log m_{original})$ 次，最终 BSGS 由缩小后的模数决定。$a=0$ 的 $x=0$ 与 $x\ge1$ 情况单独处理。





## 五. 图论

### 1. 图论·一些定义

#### 1.1 重链

在一棵树中，会被分为$k$条不相交的链。详细的，从顶点开始，若子节点$u$连接的子树拥有的节点最多，那选择$u$作为“重”节点，有多个符合条件的只选一个。其他的被称为“轻”节点。

如下图：

```c++
      A
     /  \
    C    B
   / \     \
  F   E     D
A->C->F, E, B->D 是一组重链
```



---

### 2. 存图与拓扑排序

邻接表适合稀疏图；无向边存两次，涉及桥、欧拉路时保留边编号。重边、自环是否保留由题意决定。

拓扑排序：入度为 $0$ 的点入队，依次删除出边。处理数量不足 $n$ 说明有环；求字典序最小拓扑序把队列换成小根堆。时间 $O(n+m)$。

```cpp
std::vector<int> topo_sort(const std::vector<std::vector<int>> &g) {
    int n = g.size();
    std::vector<int> deg(n), order;
    for(int u = 0; u < n; u++) for(int v : g[u]) deg[v]++;
    std::queue<int> q;
    for(int i = 0; i < n; i++) if(!deg[i]) q.push(i);
    while(!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for(int v : g[u]) if(--deg[v] == 0) q.push(v);
    }
    if((int)order.size() != n) return {};
    return order;
}
```

### 3. 最短路

| 边权与问题 | 算法 | 时间 |
| --- | --- | --- |
| 全为 $1$ | BFS | $O(n+m)$ |
| 仅 $0,1$ | 0-1 BFS | $O(n+m)$ |
| 非负 | 堆优化 Dijkstra | $O((n+m)\log(n+m))$ |
| 可有负边 | Bellman–Ford | $O(nm)$ |
| 稠密图、全源 | Floyd | $O(n^3)$ |

下面均为 $0$ 下标邻接表，元素是 `(终点,边权)`；有限距离小于 $INF$。

#### 3.1 Dijkstra

每次确定当前最小的未确定距离，依赖非负边权。允许重复入堆，弹出时跳过旧距离。

```cpp
std::vector<int> dijkstra(const std::vector<std::vector<std::pair<int, int>>> &g, int s) {
    const int INF = (1LL << 62);
    std::vector<int> dis(g.size(), INF);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                        std::greater<std::pair<int, int>>> q;
    dis[s] = 0; q.push({0, s});
    while(!q.empty()) {
        auto [d, u] = q.top(); q.pop();
        if(d != dis[u]) continue;
        for(auto [v, w] : g[u]) {
            if(w >= INF - d || dis[v] <= d + w) continue;
            dis[v] = d + w;
            q.push({dis[v], v});
        }
    }
    return dis;
}
```

#### 3.2 0-1 BFS

松弛 $0$ 边放队首、$1$ 边放队尾。队列按距离分层，不能像普通 BFS 那样首次入队后永不更新。

```cpp
std::vector<int> bfs01(const std::vector<std::vector<std::pair<int, int>>> &g, int s) {
    const int INF = (1LL << 62);
    std::vector<int> dis(g.size(), INF);
    std::deque<std::pair<int, int>> q;
    dis[s] = 0; q.push_back({0, s});
    while(!q.empty()) {
        auto [d, u] = q.front(); q.pop_front();
        if(d != dis[u]) continue;
        for(auto [v, w] : g[u]) {
            if(dis[v] <= d + w) continue;
            dis[v] = d + w;
            if(w == 0) q.push_front({dis[v], v});
            else q.push_back({dis[v], v});
        }
    }
    return dis;
}
```

#### 3.3 Bellman–Ford、负环与 Floyd

Bellman–Ford 每轮用所有边松弛；第 $n$ 轮仍有更新，说明源点可达负环。不可达点不参与加法。要找全图负环，可加超级源点，或把初始距离全设为 $0$。

Floyd：初始化 $d_{i,i}=0$，重边取最小；循环顺序必须是中转点 $k$ 在最外层。仅在 $d_{i,k},d_{k,j}$ 均有限时相加。结束后 $d_{k,k}<0$ 表示负环，能经过该负环的点对没有有限最短路。

最短路计数要区分“路径”与“游走”；最短路子图有零权环时，按普通 Dijkstra 弹出顺序累加计数未必成立。

### 4. 差分约束

$x_v-x_u\le w$ 连边 $u\to v$，权 $w$。所有约束有解当且仅当约束图无负环，加超级源点后求最短路可得到一组满足上界的解。

要求下界 $x_v-x_u\ge w$ 时改写为 $x_u-x_v\le-w$。等式拆成两条不等式；整数严格不等式 $x_v-x_u<w$ 改成 $\le w-1$。求目标变量最大、最小值前，先明确锚定变量与边的方向。


---

### 5. 强连通分量与缩点

有向图中互相可达的点属于同一 SCC。Tarjan 维护 DFS 序与栈内最低可达位置；$low_u=dfn_u$ 时弹出一个分量。缩点后是 DAG，时间、空间 $O(n+m)$。

```cpp
struct SCC {
    int n, timer = 0, cnt = 0;
    std::vector<std::vector<int>> g;
    std::vector<int> dfn, low, stk, col;
    std::vector<bool> in;
    SCC(int n) : n(n), g(n), dfn(n), low(n), col(n, -1), in(n) {}
    void dfs(int u) {
        dfn[u] = low[u] = ++timer;
        stk.push_back(u); in[u] = true;
        for(int v : g[u]) {
            if(!dfn[v]) { dfs(v); low[u] = std::min(low[u], low[v]); }
            else if(in[v]) low[u] = std::min(low[u], dfn[v]);
        }
        if(low[u] != dfn[u]) return;
        while(true) {
            int v = stk.back(); stk.pop_back();
            in[v] = false; col[v] = cnt;
            if(v == u) break;
        }
        cnt++;
    }
    void run() { for(int i = 0; i < n; i++) if(!dfn[i]) dfs(i); }
};
```

一次构造、一次 `run`。该编号按弹栈顺序产生，缩点边从较大编号指向较小编号；换编号方式后不能照搬相关比较。

### 6. 桥、割点与双连通分量

无向图 DFS 树边 $u\to v$：$low_v>dfn_u$ 则为桥；$low_v\ge dfn_u$ 时，非根 $u$ 为割点。DFS 根有至少两个树儿子才是割点。

**跳过父边编号，不能跳过所有父节点。**否则重边会误判成桥。下面 `edges` 每条无向边只输入一次，返回桥标记与割点标记，支持重边、自环、非连通图。

```cpp
std::pair<std::vector<bool>, std::vector<bool>> cuts(
    int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for(int i = 0; i < (int)edges.size(); i++) {
        auto [u, v] = edges[i];
        g[u].push_back({v, i}); g[v].push_back({u, i});
    }
    std::vector<int> dfn(n), low(n);
    std::vector<bool> bridge(edges.size()), cut(n);
    int timer = 0;
    std::function<void(int, int)> dfs = [&](int u, int pe) {
        dfn[u] = low[u] = ++timer;
        int children = 0;
        for(auto [v, id] : g[u]) {
            if(id == pe) continue;
            if(!dfn[v]) {
                children++; dfs(v, id);
                low[u] = std::min(low[u], low[v]);
                if(low[v] > dfn[u]) bridge[id] = true;
                if(pe != -1 && low[v] >= dfn[u]) cut[u] = true;
            } else low[u] = std::min(low[u], dfn[v]);
        }
        if(pe == -1 && children >= 2) cut[u] = true;
    };
    for(int i = 0; i < n; i++) if(!dfn[i]) dfs(i, -1);
    return {bridge, cut};
}
```

边双：删除桥后求连通块，缩成森林。点双：维护边栈，在 $low_v\ge dfn_u$ 时弹出一个点双；割点可属于多个点双。每个点双加一个方点，连接其中原点，得到圆方树；孤立点单独处理。

### 7. 欧拉路

- 无向图：所有有边的点连通，奇度点数为 $0$ 或 $2$；两个奇点时从其中一个出发。
- 有向图：所有有边的点在忽略方向后连通；全点入度等于出度，或恰有一个点出度多 $1$、一个点入度多 $1$，其余相等。
- Hierholzer：沿未用边前进，无边可走时加入答案，最后反转。记录每点当前边指针，无向边用同一个边编号标记，$O(n+m)$。

空边图由题目约定输出；结束检查实际使用了全部边。


---

### 8. LCA的求法

**$LCA:$两个点的最近公共祖先**

非常基础的内容，很多地方都需要用到

单次求$LCA$时间复杂度$O(log N)$，预处理时间复杂度$O(N log N)$

#### 8.1 预处理

首先倍增求$st$​表以及深度

**$dep$记得从$1$开始！！**

```c++
void dfs(int u, int fa, int d) {
    dep[u] = d; f[u][0] = fa;//深度和父亲节点
    for(int i = fi[u]; i; i = ne[i]) {
        int v = to[i];
        if(v == fa) continue;//对于树，只要不走“回头路”即不会重复查询
        len[v] = len[u] + w[i];//w是边长
        dfs(v, u, d + 1);
    }
}
void init() {
    dfs(1, 0, 1);
    for(int j = 1; j <= 20; j++) {//20对应深度为1e6
    	for(int i = 1; i <= n; i++) {
            f[i][j] = f[f[i][j - 1]][j - 1];
        }
    }
}
```

#### 8.2 求LCA

第一步：使得$dep[x]$一定**大于**$dep[y]$，这样只考虑移动$x$

第二步：倍增移动$x$使得$dep[x]=dep[y]$

第三步：同时向上移动$x,y$求出$LCA$

```c++
int lca(int x, int y) {
    if(dep[x] < dep[y]) swap(x, y);
    for(int i = 20; i >= 0; i--) { //20对应log(1e6)
        if(dep[f[x][i]] >= dep[y]) {
            x = f[x][i];
        }
    }
    if(x == y) return x;//一定注意这里需要判断！！否则后面会出问题
    for(int i = 20; i >= 0; i--) {
        if(f[x][i] != f[y][i]) {
            x = f[x][i];
            y = f[y][i];
        }
    }
    //这里的x和y差一个相等，所以返回x的father
    return f[x][0];
}
```

#### 8.3 求任意两点x到y距离

$d=len_x + len_y - 2 * len_{LCA(x,y)}$​

**注意是$len$不是$dep$​，因为有一些题目边长不是默认为1**



#### 8.4 LCA 高阶求法

##### 8.4.1 欧拉序优化

当你需要 $O(1)$ 查询 $LCA$ 的时候，那传统的做法就不可取了，需要用到其他做法

```c++
const int N = 1e5 + 5, LOG = 20;
vector<int> g[N];
int first[N], euler[N * 2], dep[N * 2], st[N * 2][LOG], tot;

void dfs(int u, int fa, int d) {
    first[u] = ++tot;
    dep[tot] = d;
    euler[tot] = u;
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs(v, u, d + 1);
        euler[++tot] = u;//A*，解释见下
        dep[tot] = d;
    }
}

void build_st() {
    for (int i = 1; i <= tot; i++) st[i][0] = i;
    for (int j = 1; (1 << j) <= tot; j++)
        for (int i = 1; i + (1 << j) - 1 <= tot; i++) {
            int a = st[i][j - 1], b = st[i + (1 << (j - 1))][j - 1];
            st[i][j] = dep[a] < dep[b] ? a : b;
        }
}

int lca(int u, int v) {
    int l = first[u], r = first[v];
    if (l > r) swap(l, r);
    int k = __lg(r - l + 1);
    int a = st[l][k], b = st[r - (1 << k) + 1][k];
    return euler[dep[a] < dep[b] ? a : b];
}
```

$tot$ 用来记录欧拉序（从 $v$ 返回 $u$ 的时候也要记录当前经过了 $u$，见代码中 $A*$​）

每个 $tot$ 要记录经过了哪个点，深度是多少

用 $first$ 记录第一次经过 $u$ 的时候 $tot$ 是多少

那么假设求 $u, v$ 的 $lca$， $[first_u, first_v]$ 这个区间（欧拉序区间）对应的深度最小的点即为它们的 $lca$

因为在这个欧拉序区间内只有可能经过 $lca(u,v)$ 的子树，那么对应的深度最小的当然就是 $lca(u,v)$ 了

用 $RMQ$ 预处理一下即可

##### 8.4.2 分块

如果你的树满足以下几个条件，那么就必须用分块来做 $LCA$

1. 满足 $fa_i<i$，即父亲节点编号一定小于自身编号
2. 每次都需要修改 $[l,r]$ 这个区间内的点的父亲节点编号
3. 需要求两个点之间的 $LCA$

时间复杂度：$O((n+q)\sqrt{n})$​





---

### 9. 最小生成树

#### 9.1 $Kruskal$算法

按照边的权值排序，根据并查集判断是否在同一连通块内进行合并

时间复杂度$O(mlogm+m)$

```c++
sort();
for(i: 1~m)
    if fa_u!=fa_v
        merge()
```

#### 9.2 $Prim$算法

核心思想：只维护一个连通块，假设$u$属于连通块，$v$不属于，那每次需要找到$d_{u,v}$最小的一个，把$v$加入即可

$dis[u]$表示在最小生成树内，把$u$加入这棵树的最短边

每次使用在连通块内，且未使用的点进行更新。枚举这个点的所有边，按边权大小进行更新

（**也有$O(N^2)$的算法，用数组$d$记录其他点到连通块的最短距离，每次选择距离连通块最近的点，然后更新其他点的距离$d$即可**）

时间复杂度$O((n+m)logn)$

```c++
priority_queue<pair<int, int>> q;
long long solve() {
	for(int i = 1; i <= n; i++) {
        dis[i] = INF;
        vis[i] = false;
        //初始化
    }
    dis[1] = 0;//起点无边
    q.push({0, 1});
    int cnt = 0;
    while(!q.empty()) {
        if(cnt >= n) break;//已经找到n个点
        int u = q.top().second;
        int d = -q.top().first;
        q.pop();
        if(vis[u]) continue;//已经走过，不用再走
        vis[u] = true;
        cnt++;
        ans += d;//更新答案
        for(int i = fi[u]; i; i = ne[i]) {
            int v = to[i];
            if(dis[v] > w[i]) {
                dis[v] = w[i];
                q.push({-w[i], v});
            }
        }
    }
    if(cnt < n) ans = INF;//如果无法形成最小生成树
    return ans;
}
```





---

#### 9.3 最小生成树的扩展

严格次小生成树：对每条非树边，考虑替换树上路径的一条边。需要区分严格小于该边权的最大路径边，路径最大值相等时常需同时维护严格次大值。

判断某边能否属于某棵 MST：Kruskal 按相同边权分组，先检查该组边在更小权边缩成的图中的连接关系，再统一合并。组内边不能提前互相影响判断。


---

### 10. 简单环 & 有向图判环 & 最小环

简单环定义：在无向图中的一个环，且环内无环套环

最小环：整个图中长度最小的环

#### 10.1 简单环求法

显而易见简单环非常多，所以这里讲的是**经过某条特定边的简单环**

1. 把这条边断开，假设这条边连接的节点是$s$和$t$
2. 从$s$出发，用$bfs$找到到达$t$的最短路径，记录每个节点的$fa$，方便回溯

##### 10.1.1 Code

```c++
for(int i = 1; i <= n; i++) {
    fa[i] = d[i] = 0;
}
queue<int> q;
q.push(s);
d[s] = 1;//记住是从1开始的
while(!q.empty()) {
    int u = q.front();
    q.pop();
    for(auto v: p[u]) {
        if(u == s && v == t) continue;
        if(u == t && v == s) continue;//断开s-t这条边
        if(d[v]) continue;//d[v]>0代表访问过
        d[v] = d[u] + 1;
        fa[v] = u;//最后从t往上回溯到s即可，无法回溯说明找不到环
        q.push(v);
    }
}
```

时间复杂度$O(n+m)$​

#### 10.2 有向图判环

如果是有向图需要判断有没有环，那需要用到 $dfs$​​ 三色法

因为只用 $dfs$ 的话，比如说 A->B->C, A->C，那可能会误判

颜色为 0 代表没经过，颜色为 1 代表正在遍历从这个点出发的边，颜色为 2 代表已经走完了所有从这个点出发的边

```c++
bool dfs(int u, int fa) {
    color[u] = 1;               // 灰色：当前递归栈中
    pos[u] = top;
    stk[top++] = u;

    for (int i = fi[u]; i != -1; i = ne[i]) {
        int v = to[i];
        if (v == fa) continue;  // 无向图简单图：跳过父节点

        if (color[v] == 0) {            // 白色：继续递归
            if (dfs(v, u)) return true;
        } else if (color[v] == 1) {     // 灰色：找到环
            cycle.clear();
            for (int j = pos[v]; j < top; ++j) {
                cycle.push_back(stk[j]);
            }
            cycle.push_back(v);         // 闭合环，首尾相同
            return true;
        }
        // color[v] == 2：黑色，已完成，跳过
    }

    color[u] = 2;               // 黑色：已完成
    --top;                      // 出栈
    return false;
}
```





#### 10.3 最小环求法

最小环稍微麻烦一点

首先枚举起点，代表这个环的起点

然后每个起点做一次$bfs$，每次$bfs$​找到经过起点的最小简单环

具体来说，记录$d[u]$代表到起点的深度，如果$d[v]$存在代表访问过，说明能构成一个环（从其他方向能到$v$，从$u$这个方向也能到$v$​，那这就是一个环）

如果是一个非简单环（环套环），那一定能找到一个更小环，根据此原理进行更新，最后找到的一定是最小简单环

**时间复杂度：$O(n^2+nm)$**

注意，如果只进行一次$bfs$，那么找到的环可能如下图（带了一条链），所以回溯的时候需要用到类似于$lca$那样回溯，具体见代码：

<img src="ACM算法大全.assets/最小简单环.png" alt="最小简单环" style="zoom:50%;" />

##### 10.3.1 Code

```c++
int Min = INF, s1, s2, sp;
void bfs(int s) {
    queue<int> q;
    for(int i = 1; i <= n; i++) {
        fa_now[i] = d_now[i] = 0;
    }
    q.push(s);
    d_now[s] = 1;//注意从1开始赋值
    int minn = INF, t1 = 0, t2 = 0, tp = 0;
    //t1,t2代表环闭合的位置，tp代表起始点
    while(!q.empty()) {
        int u = q.front();
        q.pop();
        for(auto v: p[u]) {
            if(v == fa_now[u]) continue;//不能又找回去了
            if(d_now[v]) {
                int len = d_now[u] + d_now[v] - 1;//len代表环的长度
                if(len <= 2) continue;//len<=2不成环
                if(len < minn) {//找到更小环
                    minn = len, t1 = u, t2 = v, tp = s;
                }
                continue;
            }
            d_now[v] = d_now[u] + 1;
            fa_now[v] = u;
            q.push(v);
        }
    }
    if(minn < Min) {
        Min = minn, s1 = t1, s2 = t2, sp = tp;
        for(int i = 1; i <= n; i++) {
            fa[i] = fa_now[i];
            d[i] = d_now[i];
        }
        //每次结束后更新全局最小环
    }
}
void solve() {
    Min = INF, s1 = s2 = sp = 0;
    for(int i = 1; i <= n; i++) bfs(i);
    int now1 = s1, now2 = s2;
    vis[s1] = vis[s2] = 1;//标记为环
    while(true) {//回溯过程，类似于lca，谁更深谁先跳
        if(d[now1] > d[now2]) {
            now1 = fa[now1];
            vis[now1] = 1;//vis=1，代表是环
        }
        else if(d[now2] > d[now1]) {
            now2 = fa[now2];
            vis[now2] = 1;
        }
        else {//深度相同
            if(now1 != now2) {//now1不等于now2，说明now1和now2还在环上
                now1 = fa[now1];
                now2 = fa[now2];
                vis[now1] = vis[now2] = 1;
                //放在now=fa[now]下面进行标记，可以保证跳到第一个now1=now2的时候也标记为环
            }
            else {//now1=now2说明已经跳出环，在链上
             	if(now1 == sp) break; //到sp说明到终点了，break  
                now1 = fa[now1];
                now2 = fa[now2];
                vis[now1] = vis[now2] = 2;//vis=2，代表是sp到环的链
            }
        }
    }
}
```



---

### 11. 二分图

#### 11.1 二分图最大匹配（最小顶点覆盖）

定理：**最大匹配数=最小顶点覆盖数**

最小顶点覆盖：二分图中，选最少的点使得每条边至少有一个顶点包含在被选点集合里

时间复杂度：$O(m\sqrt{n})$

```c++
#include<bits/stdc++.h>
#define int long long
using namespace std;
struct BipartiteGraph {
    int n1, n2;                       // number of vertices in X and Y, resp.
    std::vector<std::vector<int>> g;  // edges from X to Y
    std::vector<int> ma, mb;  // matches from X to Y and from Y to X, resp.
    std::vector<int> dist;    // distance from unsaturated vertices in X.

    BipartiteGraph(int n1, int n2)
      : n1(n1), n2(n2), g(n1), ma(n1, -1), mb(n2, -1) {}

    // Add an edge from u in X to v in Y.
    void add_edge(int u, int v) { g[u].emplace_back(v); }

    // Build the level graph.
    bool bfs() {
    dist.assign(n1, -1);
    std::queue<int> q;
    for (int u = 0; u < n1; ++u) {
      if (ma[u] == -1) {
        dist[u] = 0;
        q.emplace(u);
      }
    }
    // Build the level graph for all reachable vertices.
    bool succ = false;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : g[u]) {
        if (mb[v] == -1) {
          succ = true;
        } else if (dist[mb[v]] == -1) {
          dist[mb[v]] = dist[u] + 1;
          q.emplace(mb[v]);
        }
      }
    }
    return succ;
    }

    // Find an augmenting path starting at u.
    bool dfs(int u) {
    for (int v : g[u]) {
      if (mb[v] == -1 || (dist[mb[v]] == dist[u] + 1 && dfs(mb[v]))) {
        ma[u] = v;
        mb[v] = u;
        return true;
      }
    }
    dist[u] = -1;  // Mark this point as inreachable after one visit.
    return false;
    }

    // Hopcroft-Karp maximum matching algorithm.
    std::vector<std::pair<int, int>> hopcroft_karp_maximum_matching() {
    // Build the level graph and then find a blocking flow.
    while (bfs()) {
      for (int u = 0; u < n1; ++u) {
        if (ma[u] == -1) {
          dfs(u);
        }
      }
    }
    // Collect the matched pairs.
    std::vector<std::pair<int, int>> matches;
    matches.reserve(n1);
    for (int u = 0; u < n1; ++u) {
      if (ma[u] != -1) {
        matches.emplace_back(u, ma[u]);
      }
    }
    return matches;
    }
};

signed main() {
    int n1, n2, m;
    std::cin >> n1 >> n2 >> m;
    BipartiteGraph gr(n1 + 3, n2 + 3);//注意这里是0-base
    //左边编号为0~n1-1
    //右边编号为0~n2-1
    //两边一共m条边
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        gr.add_edge(u, v);
          //只连单向边
    }
    auto res = gr.hopcroft_karp_maximum_matching();
    std::cout << res.size() << '\n';//最大匹配数
    for (int i = 0; i < res.size(); ++i) {
    	std::cout << res[i].first << ' ' << res[i].second << '\n';
      	//最大匹配方案
    }
    return 0;
}
```

**注意，此模板$0-base$！！**



---

### 12. 2-sat(并查集/$tarjan$，$m$对$bool$关系)

#### 12.1 总思路

如果遇到：给你$m$对关系，那大概率就要用$2-sat$了。

如果关系是$A\ or\ B$，那么需要把$or$转变为$and$，这样一来就能连边了，一定是单向边

如果关系是$A\ and\ B$，那么就需要的是双向边

#### 12.2 情况1

假设有$n$个$bool$型变量$p_i$，有$m$个条件，第$i$个条件要求：**要么第$a_i$个数为$0$要么第$b_i$个数为$1$**，或者**要么第$a_i$个数为$1$要么第$b_i$个数为$1$**等等等等。**即有$m$组关系，$(x_i\ or\ y_i)$，满足其中一个就行**

求是否有可行解，输出一组可行解

##### 12.2.1 经典思路

首先，$2-sat$用到的是图论，假设$1\sim n$号点代表$p_i$为0，$n+1\sim 2\cdot n$号点代表$p_{i}$为1

现在如果有一组条件是：$(X=\{p_{a_i}=1\}\ or\ Y=\{p_{b_i}=0\})$，注意$X,Y$是逻辑事件，那么需要建立两条边，$(\neg X\to Y)$和$(\neg Y\to X)$，代表如果$\neg X$的话就必须$Y$​，反之亦然

**注意，是单向边！！！**所以这种情况只能用$tarjan$

就如上例子，应该往$(a_i,\to b_i)$和$(b_i+n\to a_i+n)$分别建边，即如果满足了$p_{a_i}=0$那么$p_{b_i}$必须为$0$；如果$p_{b_i}=1$那么$p_{a_i}$必须为$1$​

##### 12.2.2 可行性判断

可行性可以用$tarjan$，如果发现某个$i$和$i+n$在一个连通块，说明有冲突，答案为$False$​，否则一定有解

(如果用$tarjan$，那么就判断$col_i=col_{i+n}?$，$col$是连通块编号，一定在tarjan中按照顺序来)

##### 12.2.3 一组可行解

如果有解，根据如下规则可以构造一组可行解：

假设$1\sim n$号点代表答案为$f1$，$n+1\sim 2n$代表答案为$f2$

如果$col_i>col_{i+n}$，那么$ans_i=f1$，反之$ans_i=f2$

**注意，这里的意思是，判断谁的拓扑序更大，谁更大就赋值为谁，$1\sim n$号点代表答案为$f1$，$n+1\sim 2n$代表答案为$f2$，谁的$col$​更大就赋值为谁**

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 4e6 + 10, M = 1e9 + 7, INF = 1e14;
// 注意所有东西都要开两倍空间，因为每个变量存了两次
int n, m, f[N], to[N], ne[N], num, dfn[N], scc[N], low[N];
int vis[N], st[N], tot, top, cntx;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void add(int x,int y)
{
	ne[++num]=f[x];
	f[x]=num;
	to[num]=y;
}
void tarjan(int x)
{
	dfn[x]=low[x]=++tot;
	vis[x]=1;st[++top]=x;
	for(int i=fi[x];i;i=ne[i])
	{
		int v=to[i];
		if(!dfn[v])
		{
			tarjan(v);
			low[x]=min(low[x],low[v]);
		}
		else if(vis[v])low[x]=min(low[x],dfn[v]);
	}
	int temp;
	if(low[x]==dfn[x])
	{
        ++cntx;//一定要从0开始加，这样才是拓扑序
		while((temp=st[top--]))
        {
            vis[temp]=0;
            scc[temp]=cntx;//此处scc为连通块编号
            if(x==temp)break;
        }
	}
}
void solve() {
	n = read(), m = read();
	for(int i = 1; i <= m; i++) {
		int x = read(), f1 = read();
		int y = read(), f2 = read();
		if(f1 && f2) {
			add(x, y + n);
			add(y, x + n);
		}
		if(f1 && !f2) {
			add(x, y);
			add(y + n, x + n);
		}
		if(!f1 && f2) {
			add(x + n, y + n);
			add(y, x);
		}
		if(!f1 && !f2) {
			add(x + n, y);
			add(y + n, x);
		}
	}
	for(int i = 1; i <= 2 * n; i++) {
		if(!dfn[i]) tarjan(i);
	}
    //注意scc是从0开始的
	for(int i = 1; i <= n; i++) {
		if(scc[i] == scc[i + n]) {
			cout << "IMPOSSIBLE";
			exit(0);
		}
	}
	cout << "POSSIBLE\n";
	for(int i = 1; i <= n; i++) {
		if(scc[i] > scc[i + n]) cout << 1 << " ";//谁大选谁
		else cout << 0 << " ";
	}
}
signed main() {
	solve();
	return 0;
}
//月雩·薇嫭 
```



#### 12.3 情况2

有一种伪$2-sat$问题，同样给你$m$组关系，**但是每组关系需要满足：$(x_i\ \&\ y_i)$或$(\neg x_i\ \&\ \neg y_i)$**（情况1是$(x_i\ or\ y_i)$）

这样一来，需要的就是**双向边**，就能用**并查集或者$tarjan$**

连边方法：$(x_i-y_i)$和$(\neg x_i-\neg y_i)$

##### 12.3.1 可行性判断

并查集和$tarjan$皆可

##### 12.3.2 答案数计

那么答案数就为$2^{c/2}$，$c$是连通块数量（**显然连通块一定是有对称性的**）

#### 12.4 例题1（伪$2-sat$求答案数）

见 $2023ICPC济南\to G$

大致题意：

有一个 $01$ 矩阵，有多少种翻转方案，使得选择一些行进行翻转之后每一列至多只有一个 $1$？

假设对于第 $i$ 行和第 $j$ 行它们在某一列（或者中心对称的列上）上都有 $1$，如果它们的 $1$ 在同一列，那么这两行翻转关系应该一致，即 $(i,j)$ 和 $(i+n,j+n)$ 连边

否则则不一致，即 $(i,j+n)$ 和 $(i+n,j)$ 连边

最后计算即可



---

### 13. 分层图(注意事项)

$BFS$中分层图很简单，但是有小细节：

1. 比较的时候，一定要每层对照着比较，不能第一层和第二层比较
2. **★★★★★**最后如果比如说是找路径，**最后一定要确保回到的是最初的那一层！**很重要，被坑了4hour。**比如说起点对应的是$s$点的第$0$层，那返回的时候找到的如果是$s$点的第$1$层就不行**



---

### 14. 网络流

#### 14.1 网络流-最大流

假设存在一张图，每条边有容量限制

现在增加起始点（源点）和终点（汇点）

起点可以流出无限量的流量，终点最终能得到多少？

最优解为：**$HLPP$预流推进算法，时间复杂度$O(N^2\sqrt{m})$​**

**注意，如果图是特定构造了源点+左边节点+右边节点+汇点这种结构，并且容量=1，那么最优解是 $Dinic$，时间复杂度是 $O(M \sqrt{N})$​**（因为这是二分图匹配）

不过，只要发现是网络流，那$99\%$概率是能使用 $dinic$ 的做法通过的

##### 14.1.1 使用条件

遇到：**不能超过**、**容量**等有限制类型的词的时候，大概率就是网络流

#### 14.2 最大流算法

##### 14.2.1 Edmonds–Karp算法（不推荐）

1. 每次寻找一条从源点到汇点的路，路径上每条边都还有剩余流量，最后要使得搜寻到汇点时最小的剩余流量，用的是$BFS$寻找经过边数最少的路径。（不会证明正确性）
2. 每条有向边不仅要记录当前剩余可以使用流量，同时还要**新增一条反向边，剩余可使用流量设置为0，这样做的机制是有反悔机制，从正着走过去还可以反着回来**
3. 正向边的$num$为奇数，反向边的$num$为正向边$+1$，这样假设正向边的编号为$i$，那么$i\oplus1$即为反向边，很方便。**所以$num=1$才是初始条件！！！**
4. 时间复杂度：$O(NM^2)$（$O(|V||E|^2)$）

###### 14.2.1.1 Code

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 1e4 + 10, M = 998244353, INF = 1e18;
int num = 1, fa[N], ne[N], to[N], fi[N], w[N], n, m, vis[N];
int s, t, d[N], ans, f[1010][1010];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void add(int u, int v, int val) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = val;//正向边边剩余流量 
	
	swap(u, v);//记录反向边 
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = 0;//反向边最开始剩余流量为0 
}
queue<int> q;
bool BFS() {//Ek增广路 
	vis[s] = true;
	d[s] = INF;
	q.push(s);
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = fi[u]; i; i = ne[i]) {
			int v = to[i];
			if(w[i] <= 0) continue;//剩余流量<=0则不能走
			if(vis[v]) continue; //是否查找过
			d[v] = min(d[u], w[i]);//d[v]为从源点到v这个点路径上能使用的最小的流量（木桶短板效应）
			fa[v] = i;//记录前驱边的编号 
			vis[v] = true;
			q.push(v);
			if(v == t) return true;//找到就返回1
		}
	}
	return false;//不存在返回0 
}
void update() {
	int now = t;
	while(true) {
		if(now == s) break;
		w[fa[now]] -= d[t];//正向边减少d[t]流量
		w[fa[now] ^ 1] += d[t];//反向边增加d[t]流量
		now = to[fa[now] ^ 1];
	}
	ans += d[t];//d[t]为这条路径能增加的流量
}
void init() {
	while(!q.empty()) q.pop();
	for(int i = 1; i <= nn; i++) //注意这里n可能不是正确的节点个数！请自行判断
        vis[i] = 0;
}
signed main() {
	n = read(), m = read();
	s = read(), t = read();
	for(int i = 1; i <= m; i++) {
		int u = read(), v = read(), val = read();
		if(!f[u][v]) {//如果有重边，注意记录 
			add(u, v, val);
			f[u][v] = num;
		}
		else {
			w[f[u][v] - 1] += val;//有重边，则正向边的总剩余流量增加
		}
	}
	while(true) {
		if(BFS()) update();
		else break;
		init();
	}
	cout << ans;
	return 0;
}
//月雩·薇嫭 
```

##### 14.2.2 Dinic算法（下面还有更优解）

1. $Dinic$一次增广能找到多条增广路径，所以可以加速

2. 判断是否存在增广路径还是用$BFS$，但是$Update$改成了$DFS$，同时在$BFS$的时候，记录当前可用网络（去除掉剩余流量为$0$的边，或者叫**残量网络**）每个节点的层数（编号）$h_v=h_u+1$
3. 在$Dinic$算法中，采用分层图来使得一次性能找到多条路径。在$DFS$中，只有$h[v]=h[u]+1$（**分层图条件**）的才能继续往下搜。（同样不知道怎么证明正确性）
4. **当前弧优化：**寻找过的边就不用继续找了，所以用$nowfi_u$来表示最新的$fi_u$，找过的就不用找了
5. 时间复杂度：$O(N^2M)$（$O(|V|^2|E|)$）

###### 14.2.2.1 Code

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 1e4 + 10, M = 998244353, INF = 1e18;
int num = 1, ne[N], to[N], fi[N], w[N], n, m, vis[N];
int s, t, nowfi[N], h[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
void add(int u, int v, int val) {
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = val;//正向边边剩余流量 
	
	swap(u, v);//记录反向边 
	ne[++num] = fi[u];
	fi[u] = num;
	to[num] = v;
	w[num] = 0;//反向边最开始剩余流量为0 
}
queue<int> q;
bool BFS() {//Ek增广路，这一部分几乎无变化
	vis[s] = true;
	h[s] = 1;
	q.push(s);
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = fi[u]; i; i = ne[i]) {
			int v = to[i];
			if(w[i] <= 0) continue;
			if(vis[v]) continue; 
			h[v] = h[u] + 1;
			vis[v] = true;
			q.push(v);
			if(v == t) return true;
		}
	}
	return false;//不存在返回0 
}
int dfs(int u, int flow) {
	//sum是从源点到u路径上能使用的最小流量
	//同时flow也是当前从u出发能使用的最大流量 
	if(u == t) return flow;
	int sum = 0;
	for(int i = nowfi[u]; i; i = ne[i]) {
		int v = to[i];
		nowfi[u] = i;//已经查找过边i，就不用继续找 
		if(w[i] <= 0) continue;//剩余流量<=0则continue 
		if(h[v] == h[u] + 1) {//满足分层图条件才能往下搜 
			int now = dfs(v, min(flow - sum, w[i])); 
			//因为已经使用了sum的流量，所以要减去
			//下一层能使用的就是min(flow-sum,w[i]) 
			w[i] -= now;//正向边剩余流量-now
			w[i ^ 1] += now;//反向边+now
			sum += now;//当前从u出发使用了多少流量
			if(sum == flow) break;//使用完可以提前退出查找 
		}
	}
	return sum;//返回u用了多少流量 
}
void init() {
	while(!q.empty()) q.pop();
	for(int i = 1; i <= nn; i++) {//注意这里n可能不是正确的节点个数！请自行判断
		vis[i] = 0;
		nowfi[i] = fi[i];//重置nowfi 
		h[i] = 0;//重置深度 
	}
}
signed main() {
	n = read(), m = read();
	s = read(), t = read();
	for(int i = 1; i <= m; i++) {
		int u = read(), v = read(), val = read();
        //注意，这是有向边
		if(!f[u][v]) {//如果有重边，注意记录 
			add(u, v, val);
			f[u][v] = num;
		}
		else {
			w[f[u][v] - 1] += val;
		}
	}
    int ans = 0;
	while(true) {
		if(BFS()) ans += dfs(s, INF);//update改成dfs
		else break;
		init();
	}
	cout << ans;
	return 0;
}
//月雩·薇嫭 
```

##### 14.2.3 $HLPP$ 预流推进算法

没看过，但是**建图方式一样**，所以可以直接套用

时间复杂度$O(N^2\sqrt{m})$

###### 14.2.3.1 Code

```c++
#include <cstdio>
#include <cstring>
#include <queue>
#include <stack>
using namespace std;
constexpr int N = 1200, M = 120000, INF = 0x3f3f3f3f;
int n, m, s, t;

struct qxx {
  int nex, t;
  long long v;
};

qxx e[M * 2 + 1];
int h[N + 1], cnt = 1;

void add_path(int f, int t, long long v) {
  e[++cnt] = qxx{h[f], t, v}, h[f] = cnt;
}

void add_flow(int f, int t, long long v) {
  add_path(f, t, v);
  add_path(t, f, 0);
}

int ht[N + 1];        // 高度;
long long ex[N + 1];  // 超额流;
int gap[N];           // gap 优化. gap[i] 为高度为 i 的节点的数量
stack<int> B[N];      // 桶 B[i] 中记录所有 ht[v]==i 的v
int level = 0;        // 溢出节点的最高高度

int push(int u) {      // 尽可能通过能够推送的边推送超额流
  bool init = u == s;  // 是否在初始化
  for (int i = h[u]; i; i = e[i].nex) {
    const int &v = e[i].t;
    const long long &w = e[i].v;
    // 初始化时不考虑高度差为1
    if (!w || (init == false && ht[u] != ht[v] + 1) || ht[v] == INF) continue;
    long long k = init ? w : min(w, ex[u]);
    // 取到剩余容量和超额流的最小值，初始化时可以使源的溢出量为负数。
    if (v != s && v != t && !ex[v]) B[ht[v]].push(v), level = max(level, ht[v]);
    ex[u] -= k, ex[v] += k, e[i].v -= k, e[i ^ 1].v += k;  // push
    if (!ex[u]) return 0;  // 如果已经推送完就返回
  }
  return 1;
}

void relabel(int u) {  // 重贴标签（高度）
  ht[u] = INF;
  for (int i = h[u]; i; i = e[i].nex)
    if (e[i].v) ht[u] = min(ht[u], ht[e[i].t]);
  if (++ht[u] < n) {  // 只处理高度小于 n 的节点
    B[ht[u]].push(u);
    level = max(level, ht[u]);
    ++gap[ht[u]];  // 新的高度，更新 gap
  }
}

bool bfs_init() {
  memset(ht, 0x3f, sizeof(ht));
  queue<int> q;
  q.push(t), ht[t] = 0;
  while (q.size()) {  // 反向 BFS, 遇到没有访问过的结点就入队
    int u = q.front();
    q.pop();
    for (int i = h[u]; i; i = e[i].nex) {
      const int &v = e[i].t;
      if (e[i ^ 1].v && ht[v] > ht[u] + 1) ht[v] = ht[u] + 1, q.push(v);
    }
  }
  return ht[s] != INF;  // 如果图不连通，返回 0
}

// 选出当前高度最大的节点之一, 如果已经没有溢出节点返回 0
int select() {
  while (level > -1 && B[level].size() == 0) level--;
  return level == -1 ? 0 : B[level].top();
}

long long hlpp() {            // 返回最大流
  if (!bfs_init()) return 0;  // 图不连通
  memset(gap, 0, sizeof(gap));
  for (int i = 1; i <= n; i++)
    if (ht[i] != INF) gap[ht[i]]++;  // 初始化 gap
  ht[s] = n;
  push(s);  // 初始化预流
  int u;
  while ((u = select())) {
    B[level].pop();
    if (push(u)) {  // 仍然溢出
      if (!--gap[ht[u]])
        for (int i = 1; i <= nn; i++)//这里n可能不是实际的节点数！请自行判断
          if (i != s && ht[i] > ht[u] && ht[i] < n + 1)
            ht[i] = n + 1;  // 这里重贴成 n+1 的节点都不是溢出节点
      relabel(u);
    }
  }
  return ex[t];
}

int main() {
  scanf("%d%d%d%d", &n, &m, &s, &t);
  for (int i = 1, u, v, w; i <= m; i++) {
    scanf("%d%d%d", &u, &v, &w);
    add_flow(u, v, w);
  }
  printf("%lld", hlpp());
  return 0;
}
```



---

#### 14.3 最小费用流

在残量网络中找费用最短的增广路，沿路增广，反向边容量增加、费用取反。下面支持负费用边，要求初始残量网络无源点可达负费用环；容量为非负整数，距离、费用乘流量均在 long long 内。

模板使用 SPFA 找增广路，增广 $A$ 次的通常最坏界写为 $O(Anm)$；大图可改用初始最短路势能加 Dijkstra。

```cpp
struct MinCostFlow {
    struct Edge { int v, rev, cap, cost; };
    int n;
    std::vector<std::vector<Edge>> g;
    MinCostFlow(int n) : n(n), g(n) {}
    void add(int u, int v, int cap, int cost) {
        int a = g[u].size(), b = g[v].size();
        g[u].push_back({v, b + (u == v), cap, cost});
        g[v].push_back({u, a, 0, -cost});
    }
    std::pair<int, int> flow(int s, int t, int limit) { // s!=t
        const int INF = (1LL << 62);
        int sent = 0, cost = 0;
        while(sent < limit) {
            std::vector<int> dis(n, INF), pv(n, -1), pe(n, -1);
            std::vector<bool> in(n);
            std::queue<int> q;
            dis[s] = 0; q.push(s); in[s] = true;
            while(!q.empty()) {
                int u = q.front(); q.pop(); in[u] = false;
                for(int i = 0; i < (int)g[u].size(); i++) {
                    Edge e = g[u][i];
                    if(e.cap <= 0 || dis[e.v] <= dis[u] + e.cost) continue;
                    dis[e.v] = dis[u] + e.cost;
                    pv[e.v] = u; pe[e.v] = i;
                    if(!in[e.v]) { q.push(e.v); in[e.v] = true; }
                }
            }
            if(pv[t] == -1) break;
            int f = limit - sent;
            for(int v = t; v != s; v = pv[v]) f = std::min(f, g[pv[v]][pe[v]].cap);
            for(int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= f; g[v][e.rev].cap += f;
            }
            sent += f; cost += f * dis[t];
        }
        return {sent, cost};
    }
};
```

势能 $h$ 下重标边权 $w'(u,v)=w(u,v)+h_u-h_v$；保证可达残量边非负后使用 Dijkstra，更新可达点势能。求最大费用可把费用取反。

#### 14.4 上下界网络流

每条边下界 $l$、上界 $r$：残余容量设为 $r-l$，同时 $bal_u-=l,bal_v+=l$。$bal_v>0$ 连超级源点 $S\to v$，$bal_v<0$ 连 $v\to T$，容量分别为对应绝对值。

无源汇可行流：超级源的边全满则可行，原边流量为“下界加新增流量”。有源汇时先加 $t\to s$ 的大容量边，转成循环流；可行后记录这条边流量，再删除超级源汇及这条辅助边的正反残量边，按题目要求继续增广或退流。

#### 14.5 最小割与建模

- 最大流结束，从源点沿正残量边可达的点集为割的一侧，原图跨到另一侧的边构成一个最小割。
- 二选一代价：源边、汇边分别表示放到两侧的损失；冲突/一致性限制用适当有向边表达。
- 最大权闭合子图：正权连源、负权连汇，依赖 $u\Rightarrow v$ 连大容量边 $u\to v$，答案为正权和减最小割。
- 点容量限制：拆点 $v_{in}\to v_{out}$，容量设为点容量；原边从出点连向入点。
- “无穷容量”只需大于任何有限割的上界，不能让累计流量和费用溢出。


---

### 15. 树上差分

树上选择$m$条路径，每次选择一条$u$到$v$的路径

求最后每个点经过了多少次

那么可以用差分思想：$cnt_u+1,\ cnt_v+1,\ cnt_{fa[lca(u,v)]}-2$​

再从叶子节点往上求和即可





---

### 16. 树上距离、虚树与点分治

#### 16.1 树上距离与倍增

根到点的边权距离为 $depw$，则 $dist(u,v)=depw_u+depw_v-2depw_{lca(u,v)}$。倍增表可同步存路径最大值、和、矩阵等；运算不交换时区分路径方向。

#### 16.2 虚树

一次询问只有 $k$ 个关键点：按 DFS 序排序，加入相邻关键点的 LCA，再排序去重；用祖先栈连最近的祖先。节点数不超过 $2k-1$，边代表原树一段路径，可附带长度、最小边权等信息。

单次排序 $O(k\log k)$，LCA 查询成本另计。只清空本次出现的点，避免每次 $O(n)$ 清空。

#### 16.3 点分治

找当前连通块的重心，统计经过重心的路径，再递归处理删去重心后的连通块。每层访问总点数 $O(n)$，深度 $O(\log n)$，额外排序或容器操作另计。

统计点对时：先查询当前儿子子树与之前子树的配对，再将当前子树加入；或者“整块统计减去各儿子块内部统计”。不能把同一儿子子树内部路径算成经过重心。

## 六. 计算几何

### 1. 向量叉积

有两个向量$\vec{a}=(ax,ay),\vec{b}=(bx,by)$

令$p=\mathbf{\vec{a}} \times \mathbf{\vec{b}}=ax\cdot by-ay\cdot bx$​

#### 1.1 表示含义

1. 表示三角形面积

2. 若$p>0$，代表$\vec{a}$通过逆时针旋转$(0,\pi)$的角度到$\vec{b}$;      

   $p=0$，$\vec{a},\vec{b}$​共线;       

   $p<0$，$\vec{a}$通过顺时针旋转$(0,\pi)$的角度到$\vec{b}$​





---

### 2. 点、直线与线段

下面使用 `long double`。排序直接按坐标比较，不在比较器里加误差；几何判定再用 `eps`，其大小结合坐标尺度决定。

```cpp
const long double eps = 1e-12L;
struct Point {
    long double x, y;
    Point operator+(Point b) const { return {x + b.x, y + b.y}; }
    Point operator-(Point b) const { return {x - b.x, y - b.y}; }
    Point operator*(long double k) const { return {x * k, y * k}; }
};
long double dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }
long double cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
long double norm2(Point a) { return dot(a, a); }
int sgn(long double x) { return (x > eps) - (x < -eps); }
bool on_segment(Point p, Point a, Point b) {
    return sgn(cross(b - a, p - a)) == 0 && sgn(dot(p - a, p - b)) <= 0;
}
bool segment_intersect(Point a, Point b, Point c, Point d) { // 包含端点、重叠
    if(on_segment(a, c, d) || on_segment(b, c, d) ||
       on_segment(c, a, b) || on_segment(d, a, b)) return true;
    return sgn(cross(b - a, c - a)) * sgn(cross(b - a, d - a)) < 0 &&
           sgn(cross(d - c, a - c)) * sgn(cross(d - c, b - c)) < 0;
}
std::pair<bool, Point> line_intersection(Point a, Point b, Point c, Point d) {
    Point u = b - a, v = d - c;
    long double det = cross(u, v);
    if(sgn(det) == 0) return {false, {0, 0}}; // 平行或重合
    return {true, a + u * (cross(c - a, v) / det)};
}
long double point_segment_distance(Point p, Point a, Point b) {
    Point v = b - a;
    if(norm2(v) == 0) return std::sqrt(norm2(p - a));
    long double t = dot(p - a, v) / norm2(v);
    t = std::max(0.0L, std::min(1.0L, t));
    return std::sqrt(norm2(p - (a + v * t)));
}
```

直线交点来自 $a+tu=c+sv$，两侧叉乘 $v$ 消去 $s$。点到直线的垂足为 $a+v\frac{(p-a)\cdot v}{v\cdot v}$，线段距离再将参数限制到 $[0,1]$。

#### 2.1 多边形面积与点的位置

按边界顺序排列的简单多边形：$2S=|\sum_i P_i\times P_{i+1}|$。有向和的正负给出方向，不能先把每条边的叉积取绝对值再相加。

点在简单多边形内可用绕数：向上跨过射线且点在边左侧时加一，向下跨过且点在右侧时减一；绕数非零为内部。边界先单独判定，时间 $O(n)$。

```cpp
int point_in_polygon(Point p, const std::vector<Point> &a) { // 0 外，1 内，2 边界
    int n = a.size(), winding = 0;
    for(int i = 0; i < n; i++) {
        Point u = a[i], v = a[(i + 1) % n];
        if(on_segment(p, u, v)) return 2;
        int x = sgn(u.y - p.y), y = sgn(v.y - p.y);
        int c = sgn(cross(v - u, p - u));
        if(x <= 0 && y > 0 && c > 0) winding++;
        if(y <= 0 && x > 0 && c < 0) winding--;
    }
    return winding != 0;
}
```

凸多边形点定位可固定一个顶点，先二分扇区，再判断三角形，单次 $O(\log n)$。


---

<<<<<<< Updated upstream
## 4. $Trie$

```c++
struct Trie {
    int son[30], cnt, fail;
} tr[N];
void build(string s) {
    int u = 0;
    for(int i = 0; i < s.size(); i++) {
        int c = s[i] - 'a';//注意这里减的是'a'
        if(!tr[u].son[c]) tr[u].son[c] = ++num;
        u = tr[u].son[c];
    }
    tr[u].cnt++;//结尾标记
}
```



## 5. $AC$自动机

$AC$​自动机解决的是 多模式串匹配问题

**比如，有多少个模式串在文本串中出现过**

```c++
步骤：
    1. 建立Trie树
    2. 用fail数组记录最长后缀（类似于kmp）
    3. 求答案
第二步：如果tr[fail[i]][c]存在，fail[i]=tr[fail[fa[i]]][c]
struct Trie {
	int son[30], cnt, fail;
} tr[N];
void build(string s) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';//注意这里减的是'a'
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
	}
	tr[u].cnt++;
}
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                //now的后缀和fail[now]的后缀一样
                //所以tr[now][i]的后缀和tr[fail[now]][i]的后缀一样
                //（如果存在的话）
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
             //如果tr[now][i]不存在，那么
            //相当于构建一个虚拟的点，这个点指向tr[fail[now]][i]
            //这样会一直跳知道遇到一个符合条件的位置
		}
	}
}
int solve(string t) {//求解答案，t是文本串
    //跟kmp一样，不断往前跳，直到找到一个模式串
    //然后清空模式串数量
	int ans = 0, u = 0;
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';//注意这里减的是'a'
         u = tr[u].son[c];//放在这里
		for(int j = u; j && tr[j].cnt != -1; j = tr[j].fail) {
            //tr[j].cnt=-1说明已经来过，直接退出
			ans += tr[j].cnt;
			tr[j].cnt = -1;
            //有些时候也不用.cnt=-1退出
        }
	}
	return ans;
}
```

### 5.1 $AC$自动机的优化

用$j$不断往上跳$fail$的时间复杂度很大，有时候会$TLE$

可以发现$fail$​构建的其实是一棵树，所以用拓扑序计算答案即可线性时间内求出答案

**求的是$n$个不同模式串在文本串中各自出现了多少次**

```c++
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                  tr[tr[tr[u].fail].son[i]].ru++;//新增项，指向tr[tr[u].fail].son[i]的入度+1
                //拓扑序需要
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void solve(string t) {
	int ans = 0, u = 0;
    //初状态赋值
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';//注意这里减的是'a'
        u = tr[u].son[c];
        tr[u].w++;//初始值
	}
}    
void topu() {
    queue<int> q;
    for(int i = 0; i <= num; i++) {
        if(!tr[i].ru) {
            q.push(i);
            //把入度为0的初始点加入队列
        }
    }
    while(!q.empty()) {
        int u = q.front();
        int v = tr[u].fail;//这是当前点指向的父亲节点
        q.pop();
        ans[tr[u].id] = tr[u].w;//答案赋值，每个串出现了多少次
        tr[v].w += tr[u].w;//往前相当于前缀和
        tr[v].ru--;//去掉这条边
        if(!tr[v].ru) q.push(v);//入度为0入队
    }
}
build(s[1], s[2]...);
getfail();
solve(t);//注意和前面的不同
topu();//根据拓扑序往上求答案
```

### 5.3 优化版本各种求法

#### 5.3.1 每个模式串在文本串出现次数

#### Code

在$solve$里面给$tr[u].w$赋值

```c++
map<string, int> mp;
struct Trie {
	int son[30], cnt, fail, id, w, ru;
} tr[N];
void build(string s, int id) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
	}
	tr[u].id = id;
}
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                tr[tr[tr[u].fail].son[i]].ru++;//新增项，指向tr[tr[u].fail].son[i]的入度+1
                //拓扑序需要
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void solve(string t) {
	int u = 0;
    //初状态赋值
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';
        u = tr[u].son[c];
        tr[u].w++;//初始值
	}
}   
void topu () {
    queue<int> q;
    for(int i = 0; i <= num; i++) {
        if(!tr[i].ru) {
            q.push(i);
            //把入度为0的初始点加入队列
        }
    }
    while(!q.empty()) {
        int u = q.front();
        int v = tr[u].fail;//这是当前点指向的父亲节点
        q.pop();
        ans[tr[u].id] = tr[u].w;//答案赋值
        tr[v].w += tr[u].w;//往前相当于前缀和
        tr[v].ru--;//去掉这条边
        if(!tr[v].ru) q.push(v);//入度为0入队
    }
}
signed main() {
	//freopen("1.in", "r", stdin);
	string t = "";
	n = read();
	for(int i = 1; i <= n; i++) {
		cin >> s[i];
		if(!mp[s[i]]) mp[s[i]] = i;
		else continue;
		build(s[i], i);
	}
	getfail();
	cin >> t;
	solve(t);
	topu();
	for(int i = 1; i <= n; i++) {
		int t = mp[s[i]];
		cout << ans[t] << endl;
	}
    return 0;
}
```

#### 5.3.2 无文本串，每个模式串在所有模式串出现次数

#### Code

在$build$里面给每个$tr[u].w$赋值

```c++
#include<bits/stdc++.h>
#define ll long long
#define int long long 
using namespace std;
const int N = 1e6 + 200, INF = 2e18;
int n, cnt, ans[N], to[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Trie {
	int son[30], id, fail, ru, w;
} tr[N];
void init() {
	for(int i = 1; i <= n; i++) {
		ans[i] = 0;
	}
	for(int i = 0; i <= cnt; i++) {
		tr[i].w = 0;
	}
}

void build(string s, int id) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int v = s[i] - 'a';
		if(!tr[u].son[v]) tr[u].son[v] = ++cnt;
		u = tr[u].son[v]; 
		tr[u].w++;//在这里++
	}
	tr[u].id = id;
	to[id] = u;
}
void getfail() {
	queue<int> q;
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
				tr[tr[tr[u].fail].son[i]].ru++;
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void topu() {
    queue<int> q;
    for(int i = 0; i <= cnt; i++) {
        if(!tr[i].ru) {
            q.push(i);
            //把入度为0的初始点加入队列
        }
    }
    while(!q.empty()) {
        int u = q.front();
        int v = tr[u].fail;//这是当前点指向的父亲节点
        q.pop();
        ans[u] = tr[u].w;//答案赋值，每个串出现了多少次
        //字典树上从0到u这个字符串出现的次数
        tr[v].w += tr[u].w;//往前相当于前缀和
        tr[v].ru--;//去掉这条边
        if(!tr[v].ru) q.push(v);//入度为0入队
    }
}
signed main() {
	//freopen("1.in", "r", stdin);
	n = read();
	string s[202];
	for(int i = 1; i <= n; i++) {
		cin >> s[i];
		build(s[i], i); 
	}
	getfail();
	topu();
	for(int i = 1; i <= n; i++) {
		cout << ans[to[i]] << endl; 
	}
    return 0;
}
```



1. 如果只需要判断以文本串第$i$位作为结尾是否能匹配到某个模式串，那用不到优化，也不需要$j=fail[j]$​这个操作，直接判断就行了

```c++
struct Trie {
	int son[30], cnt, fail;
} tr[N];
void build(string s) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';//注意这里减的是'a'
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
	}
	tr[u].cnt++;
}
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                //now的后缀和fail[now]的后缀一样
                //所以tr[now][i]的后缀和tr[fail[now]][i]的后缀一样
                //（如果存在的话）
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
             //如果tr[now][i]不存在，那么
            //相当于构建一个虚拟的点，这个点指向tr[fail[now]][i]
            //这样会一直跳知道遇到一个符合条件的位置
		}
	}
}
int solve(string t) {//求解答案，t是文本串
    //跟kmp一样，不断往前跳，直到找到一个模式串
    //然后清空模式串数量
	int ans = 0, u = 0;
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';//注意这里减的是'a'
         u = tr[u].son[c];//放在这里
		if(tr[u].id) {
            //说明这里能匹配到一个模式串
        }
	}
	return ans;
}
```



1. （需要精准到每个模式串的计数则需要优化，否则其实根本不需要回溯$fail$）

## 6. 回文自动机（$PAM$）

经典结论：一个字符串，所有不同的回文串最多只有$n$个。

证明：以$s_i$结尾的次长回文串，一定能在以$s_i$结尾的最长回文串中翻转，从而在前面找到一个一样的回文串，所以每个位置贡献最多+1

而回文自动机可以找到所有本质不同的字符串，以及以这个字符串结尾的最长回文后缀是哪个字符串

回文自动机可以完成的操作：

1. **一个字符串中，所有回文串有哪些，以及每种回文串出现的次数**
2. **以$s_i$结尾的回文串有多少个**

可以很显然的发现，**当把回文串取半之后，往前只需要找到最长后缀就能不断回溯，这和$AC$自动机是一样的**，所以树上挂的边是一半的回文串

唯一区别在于，$PAM$需要分一下长度是奇数还是偶数

需要记录的数组（都是在树上）：

$Len_u$：以$u$​结尾的回文串有多长

$fail_u$：失配指针，和$AC$​​​自动机一样，最长的后缀能匹配到的前缀，**在回文自动机里的含义是以$u$结尾的次大回文后缀的位置**

$cnt_u$：以$u$作为结尾的回文串有多少个，显然每次刚好增加$1$

注意，初始状态有两个根节点，$0$代表长度为偶数，$1$代表长度为奇数，还有$fail_0=1$，即$0$号点指向$1$号点，$len_1=-1$

```c++
#include<bits/stdc++.h>
#define ll long long
#define int long long 
using namespace std;
const int N = 1e6 + 200, INF = 2e18;
int n;
string s;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Trie {
	int cnt, son[30], fail, len, w;
} tr[N];
int getfail(int u, int t) {
	while(true) {
		if(t - tr[u].len - 1 >= 0 && s[t - tr[u].len - 1] == s[t]) {
			//找到符合条件的最长的 
			break;
		}
		u = tr[u].fail;//否则回溯 
	}
	return u;
}
int num = 1;//注意，从1开始，因为一开始就有两个根节点了 
void build() {
	tr[0].fail = 1;
	tr[0].len = 0;
	tr[1].fail = 0;
	tr[1].len = -1;
	num = 1;//因为有两个根节点，所以从1开始 
    cin >> s;
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int v = s[i] - 'a';
		int p = getfail(u, i);//找到以i结尾的最长回文位置
		//即最大的后缀回文 
		if(!tr[p].son[v]) {
			//如果不存在，那么只能新建一个点
			tr[++num].fail = tr[getfail(tr[p].fail, i)].son[v];
			tr[p].son[v] = num;//这个必须放在后面！！ 
			//fail指向的是次大的后缀回文 
			tr[num].len = tr[p].len + 2;//回文长度
			tr[num].cnt = tr[tr[num].fail].cnt + 1; //以i结尾的回文串的个数
            //比如：0102010，以最后一位结尾的回文串有010和0102010，所以cnt=2
		}
		u = tr[p].son[v];
		cout << tr[u].cnt << " ";//以i结尾的回文串的个数
		tr[u].w++;//代表有以u结尾的最长的回文串出现次数
        //最后拓扑序搜一下就能得到所有回文串各自出现次数
	}
    for(int i = num; i >= 2; i--) {
        //枚举所有回文串，一定要从n开始枚举，这样才正确
        tr[tr[i].fail].w += tr[i].w;//相当于拓扑序
        //比如010010的fail指向1001
        //那么1001不仅在别处出现了，也在010010出现了，所以1001出现次数+=010010出现次数
    }
}
signed main() {
	build();
    return 0;
}
```

**根据需求使用，$cnt$是以某一位结尾的回文串有多少，$w$是整个字符串中，某个回文出现了多少次**



# 九. 计算几何

## 1. 扫描线

题目：[P5490 【模板】扫描线 & 矩形面积并](https://www.luogu.com.cn/problem/P5490)

运用了差分思想

假设有一条无限长的线，从$y=0$开始向上扫描

那么扫到$y=i$的时候增加的面积即为从$y=i$到$y=i+1$中间被占据的长度

<img src="ACM算法集合.assets/扫描线.png" alt="扫描线" style="zoom: 50%;" />

那么这个长度我们可以用线段树维护，从下到上不断更新，用差分思想

先离散化，假设$L_i$表示离散化后的$l$值

**假设线段树区间为$[l,r]$，那么说明是$L_l\to L_{r+1}$的范围（$L_i$是点，线段树代表的区间，需要分辨）**

假设有一个矩形从$(x1,y1)$到$(x2,y2)$其中$x1<x2,\ y1<y2$

那么在扫到$y=y1$时，将$(x1,x2)$增加$1$

在扫到$y=y2$的时候，将$(x1,x2)$减少$1$

在$y=y_i$扫描完之后，答案增加$(y_{i+1}-y_i)*sum[1]$（$sum[1]$为当前长度）

**注意：** **本题并不需要$pushdown$**，原因如下：

假设我们令$sumx_p$表示编号为$p$的子树被完全覆盖了多少次，$sum_p$为当前区间答案

那么假如$sumx_p>0$，显然这段区间全都应该加上，$sum_p=L_{r+1}-L_l$

假如$sumx_p=0$，那么$sum_p=sum_{p*2}+sum_{p*2+1}$

在更新节点时，$sumx_p$无法也无需由子树更新，原因如下：

假如$p$所在区间未更新，而$p$的子树有（减少）更新，那说明$p$所在区间至少还有一条线能全覆盖，否则就该轮到$p$这个区间减少更新了，所以子树的更新对父亲节点没任何影响

### 1.1 注意！

排序的$cmp$函数不仅要对$r$进行排序，$r$相同的时候还要考虑需不需要对其他变量排序，以取得最大值 $or$ 需要求的值等等

**（这个问题 参见线段树例题，$P1502$窗口的星星​）**

### 1.2 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 6e6 + 100, M = 998244353, CN = 2e5;
ll sum[N], sumx[N], pd[N], n, m, fr[N], ls[N];
ll ans;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
map<int, int> mp;
struct Point{
	int l1, r;
	int c, l2;
} s[N];
bool cmp(Point x, Point y) {
	return x.r < y.r;
    //本题不用考虑x.r==y.r的情况
    //一定要按顺序来，从下往上搜才不会出错
}
void update_sum(int l, int r, int p, int c) {
    sumx[p] += c;
    if(sumx[p] > 0) sum[p] = fr[r + 1] - fr[l];
	else sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
void update(int l, int r, int lx, int rx, int p, int c) {
	if(rx < l || r < lx) return;
	if(lx <= l && r <= rx) {
		update_sum(l, r, p, c);
		return;
	}
	int mid = (l + r) >> 1;
	update(l, mid, lx, rx, p * 2, c);
	update(mid + 1, r, lx, rx, p * 2 + 1, c); 
	update_sum(l, r, p, 0);//搜完之后记得更新
}
int main() {
	n = read(); int t = 0, num = 0;
	for(int i = 1; i <= n; i++) {
		int l1 = read(), r1 = read();
		int l2 = read(), r2 = read();
		if(l1 > l2) swap(l1, l2);
		if(r1 > r2) swap(r1, r2);
        //保证大小顺序
		s[i].l1 = l1, s[i].l2 = l2, s[i].r = r1;
		s[i + n].l1 = l1, s[i + n].l2 = l2, s[i + n].r = r2;
		s[i].c = 1, s[i + n].c = -1;
		ls[++t] = l1;
		ls[++t] = l2;
	}
	sort(ls + 1, ls + t + 1);
	sort(s + 1, s + 2 * n + 1, cmp);
	for(int i = 1; i <= t; i++) {//离散化
		if(!mp[ls[i]]) mp[ls[i]] = ++num;
		fr[mp[ls[i]]] = ls[i];
	}
	for(int i = 1; i <= 2 * n; i++) {//离散化
		s[i].l1 = mp[s[i].l1];
		s[i].l2 = mp[s[i].l2];
	}
    s[2 * n + 1].r = s[2 * n]; //边注意界
	for(int i = 1; i <= 2 * n; i++) {
		update(1, CN, s[i].l1, s[i].l2 - 1, 1, s[i].c);
		ans += (s[i + 1].r - s[i].r) * sum[1];
	}
	cout << ans;
	return 0;
}
//月雩·薇嫭
```



## 2. 二维凸包
=======
### 3. 二维凸包
>>>>>>> Stashed changes

**定义：**二维平面上$n$个点，用一根橡皮筋把它们包围住（即使得面积最小且能包住所有点）的多边形称为凸包

显然凸包由这$n$个点的某些点构成

**注意，凸包的边在某些情况下可能是圆弧**

#### 3.1 方法1. 模拟法

找到$y$值最小的一个点，以它为中心展开一条$k=0$的直线，然后不断逆时针旋转，以碰到的第一个点为新的中心，继续旋转，知道$p_{new}=p_1$为止。如果同时有$\geq 2$个点都是同时出现，选择离当前点最远的点为新的中心。

缺点：代码复杂度极高，且遇到$k=INF$则基本上没办法正常工作

#### 3.2 方法2. $Graham$算法

$step1:$去重

$step2:$选取$y$最小（若有多个，选$x$最小）的点设为$P_1$

$step3:$其它的点按照对于$P_1$的[极角](#polar-angle)排序，依此为$p_{2...n}$​，如下：

​	**即，令其它点坐标为$(p_{ix}-p_{1x},p_{iy}-p_{1y})$，然后计算$atan2(y,x)$（极角）**

![HDJxANk8IqrWcE1](ACM算法集合.assets/HDJxANk8IqrWcE1.png)

$step4:$按照顺序依次加入（入栈）。不难发现，若当前搜寻到$i$，那第$i$​个点一定会成为凸包上的一个点

$step5:$假设当前把第$i$个点加入凸包，假设现在栈内如下：$[p_i,p_j,p_k]$，如果发现$p_j$在$p_i$和$p_k$所连的线的下面，则说明$p_j$不应该在凸包上，将$p_j$删掉（判断$\mathbf{\vec{p_k p_j}} \times \mathbf{\vec{p_j p_i}}$的大小，$\leq0$代表需要弹出栈）

$step6:$​不断搜寻，直至结束，栈内即为凸包上的点

**时间复杂度：$O(NlogN)$**

##### 3.2.1 Code

```c++
#include<bits/stdc++.h>
#include<cmath>
#define ll long long
#define int long long
using namespace std;
const ll N = 1e5 + 100, M = 1e9 + 7, INF = 1e16;	
int n;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Point {//点集都用结构体存 
	double x, y;
} s[N], st[N];
//st: 栈 
double calc_Len(Point a, Point b) {//计算两点距离 
	double dx = a.x - b.x;
	double dy = a.y - b.y;
	return sqrt(dx * dx + dy * dy);
}
double calc_S(Point a, Point b) {
	double ans = (a.x * b.y - a.y * b.x);
	ans = ans / 2.0;
	return ans;
}
double check(Point a1, Point a2, Point b1, Point b2) {
	//向量a1->a2和向量b1->b2 
	double ux = a2.x - a1.x;
	double uy = a2.y - a1.y;
	double vx = b2.x - b1.x;
	double vy = b2.y - b1.y;
	return ux * vy - uy * vx;
	//返回向量叉乘积 
}
bool cmp(Point a, Point b) {
	double now = check(s[1], a, s[1], b);//这里顺序不要错了！！ 
	//通过叉乘来替代极角，避免浮点误差 
	if(now > 0) return true;
	else if(now < 0) return false;
	//如果共线 
	return calc_Len(s[1], a) < calc_Len(s[1], b);//近的排前面 
}
void Printf(double x, int L) {
	cout << fixed << setprecision(L) << x << endl;
}
signed main(){
	n = read();	
	int new_n = 0, num = 0;
	double Minx = 1e18, Miny = 1e18;//这里记得根据实际情况调整！！！！！
	for(int i = 1; i <= n; i++) {
		double x, y;
		cin >> x >> y;
		
		//将(x,y)压入s 
		s[++new_n].x = x;
		s[new_n].y = y;
		if(new_n >= 2) {//令s[1]为基准点，找到符合条件基准点 
			if(s[new_n].y < s[1].y) {
				swap(s[new_n], s[1]);
			}
			else if(s[new_n].y == s[1].y) {
				if(s[new_n].x < s[1].x) {
					swap(s[new_n], s[1]);
				}
			}
		}
	}
	n = new_n;
	sort(s + 2, s + n + 1, cmp);//按照极角排序
	//从第二个开始，第一个是基准点 
	
	s[0].x = s[1].x - 1;//保证不同 
	for(int i = 1; i <= n; i++) {//依次入栈 
		if(s[i].x == s[i - 1].x && s[i].y == s[i - 1].y) 
			continue;//去重 
		while(num >= 2) {
			if(check(st[num - 1], st[num], st[num], s[i]) <= 0) {
				num--;
				//这里check顺序不要写错了！！！！！ 
			} 
			else break;
		}
		st[++num] = s[i];
	}
	st[++num] = s[1];//最后一个和第一个相同，形成循环 
	double C = 0, S = 0;//周长 和 面积 
	for(int i = 1; i < num; i++) {
		C += calc_Len(st[i], st[i + 1]);//计算凸包周长
		S += calc_S(st[i], st[i + 1]);
	}
	Printf(C, 2);//四舍五入两位输出 
	cout << endl;
	printf("%.2lf\n", S);//保留两位输出
	return 0;
}
//月雩·薇嫭 
```

#### 3.3 凸包进阶-凸包数量

给定位于**第一象限**的 $n$ 个点，保证无三点共线，求有多少个点集中的点能构成凸多边形（无凹边）？

代码有点长有点复杂

$dp_{i,j}$ 表示以 $j$ 为最后一个点，$i$ 为倒数第二个点的情况数

从第 124 行（初始化）那里才是真正开始计算，前面都是预处理，是固定的步骤

如果有需要更改 $dp$ 的需求，只用关注从 124 行开始

```c++
#include<bits/stdc++.h>
#define int long long
const long long MOD = 998244353;
const double PI = acos(-1.0);

struct Point {
    long long x, y;
};

// 叉积，返回 __int128 避免溢出
__int128 cross(const Point& a, const Point& b) {
    return (__int128)a.x * b.y - (__int128)a.y * b.x;
}

// 用于极角排序的比较器，按相对于 origin 的角度升序
struct AngleCmp {
    Point o;
    AngleCmp(Point _o) : o(_o) {}
    bool operator()(const Point& a, const Point& b) const {
        Point va = {a.x - o.x, a.y - o.y};
        Point vb = {b.x - o.x, b.y - o.y};
        __int128 cr = cross(va, vb);
        if (cr != 0) return cr > 0; // 逆时针角度更小
        // 共线时按距离排序（确保稳定性）
        long long da = (a.x - o.x) * (a.x - o.x) + (a.y - o.y) * (a.y - o.y);
        long long db = (b.x - o.x) * (b.x - o.x) + (b.y - o.y) * (b.y - o.y);
        return da < db;
    }
};

void solve() {
	int n;
    std::cin >> n;
    std::vector<Point> pts(n);
    for (int i = 0; i < n; i++) {
        std::cin >> pts[i].x >> pts[i].y;
    }

    // 按 (y, x) 升序，保证唯一最低点
    std::vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    std::sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (pts[a].y != pts[b].y) return pts[a].y < pts[b].y;
        return pts[a].x < pts[b].x;
    });

    // 预计算：每个点 j 按极角排序的其他点，以及每个点的排名
    std::vector<std::vector<int>> order(n);
    std::vector<std::vector<int>> rank(n, std::vector<int>(n, -1));
    std::vector<std::vector<double>> angles(n);

    for (int j = 0; j < n; j++) {
        std::vector<std::pair<double, int>> tmp;
        for (int i = 0; i < n; i++) {
            if (i == j) continue;
            double ang = atan2((double)(pts[i].y - pts[j].y), (double)(pts[i].x - pts[j].x));
            if (ang < 0) ang += 2.0 * PI;
            tmp.push_back({ang, i});
        }
        std::sort(tmp.begin(), tmp.end());
        order[j].resize(n-1);
        angles[j].resize(n-1);
        for (int k = 0; k < n-1; k++) {
            order[j][k] = tmp[k].second;
            rank[j][tmp[k].second] = k;
            angles[j][k] = tmp[k].first;
        }
    }

    // 预计算每对 (j, k) 的区间端点 [L, R) (在复制后的角度数组中)
    std::vector<std::vector<int>> L(n, std::vector<int>(n, 0)), R(n, std::vector<int>(n, 0));
    for (int j = 0; j < n; j++) {
        int m = n - 1;
        if (m == 0) continue;
        std::vector<double> ang2(2 * m);
        for (int i = 0; i < m; i++) {
            ang2[i] = angles[j][i];
            ang2[i + m] = angles[j][i] + 2.0 * PI;
        }
        for (int k = 0; k < n; k++) {
            if (k == j) continue;
            double theta = atan2((double)(pts[k].y - pts[j].y), (double)(pts[k].x - pts[j].x));
            if (theta < 0) theta += 2.0 * PI;
            // 区间 (theta, theta + PI)
            int l = upper_bound(ang2.begin(), ang2.end(), theta) - ang2.begin();
            int r = lower_bound(ang2.begin(), ang2.end(), theta + PI) - ang2.begin();
            L[j][k] = l;
            R[j][k] = r;
        }
    }

    long long ans = 0;

    // 枚举最低点 s
    for (int sidx = 0; sidx < n; sidx++) {
        int s = ord[sidx];
        Point sp = pts[s];

        // 候选点：排在 s 后面的点（y更大，或 y相同但 x更大）
        std::vector<int> cand;
        for (int i = sidx + 1; i < n; i++) {
            int idx = ord[i];
            if (pts[idx].y > sp.y || (pts[idx].y == sp.y && pts[idx].x > sp.x)) {
                cand.push_back(idx);
            }
        }
        int m = cand.size();
        if (m < 2) continue;

        // 按相对于 s 的极角排序候选点
        sort(cand.begin(), cand.end(), [&](int a, int b) {
            Point va = {pts[a].x - sp.x, pts[a].y - sp.y};
            Point vb = {pts[b].x - sp.x, pts[b].y - sp.y};
            __int128 cr = cross(va, vb);
            if (cr != 0) return cr > 0;
            long long da = (pts[a].x - sp.x) * (pts[a].x - sp.x) + (pts[a].y - sp.y) * (pts[a].y - sp.y);
            long long db = (pts[b].x - sp.x) * (pts[b].x - sp.x) + (pts[b].y - sp.y) * (pts[b].y - sp.y);
            return da < db;
        });

        // dp[i][j] 表示以 s 开头，最后两个点是 cand[i], cand[j] 的链数
        std::vector<std::vector<long long>> dp(m, std::vector<long long>(m, 0));

        // 初始化：三角形 s, i, j
        for (int i = 0; i < m; i++) {
            for (int j = i + 1; j < m; j++) {
                Point vi = {pts[cand[i]].x - sp.x, pts[cand[i]].y - sp.y};
                Point vj = {pts[cand[j]].x - pts[cand[i]].x, pts[cand[j]].y - pts[cand[i]].y};
                if (cross(vi, vj) > 0) {
                    dp[i][j] = 1;
                }
            }
        }

        // DP 转移
        for (int j = 0; j < m; j++) {
            int cur = cand[j];
            // 构建 val 数组：按全局 rank 存储 dp[i][j]
            int total = n - 1; // 每个点的邻居数量
            std::vector<long long> val(total, 0);
            for (int i = 0; i < j; i++) {
                int pre = cand[i];
                int rk = rank[cur][pre]; // pre 相对于 cur 的排名
                val[rk] = (val[rk] + dp[i][j]) % MOD;
            }
            // 构建前缀和 (复制一份处理环形)
            std::vector<long long> pref(2 * total + 1, 0);
            for (int t = 0; t < total; t++) {
                pref[t + 1] = (pref[t] + val[t]) % MOD;
            }
            for (int t = 0; t < total; t++) {
                pref[t + total + 1] = (pref[t + total] + val[t]) % MOD;
            }

            for (int k = j + 1; k < m; k++) {
                int nxt = cand[k];
                int l = L[cur][nxt];
                int r = R[cur][nxt];
                long long sum = (pref[r] - pref[l] + MOD) % MOD;
                dp[j][k] = (dp[j][k] + sum) % MOD;
            }
        }

        // 累加所有以 s 为最低点的凸多边形
        for (int i = 0; i < m; i++) {
            for (int j = i + 1; j < m; j++) {
                ans = (ans + dp[i][j]) % MOD;
            }
        }
    }

    std::cout << ans << "\n";
}
signed main() {
	int T = 1; 
	std::cin >> T;
	while(T--) {
		solve();
	}
	return 0;
}
```













---

### 4. 旋转卡壳求凸包直径

凸包按逆时针排列，无重复首尾点、无连续共线点。固定边时，对边面积最大的点随边旋转单调前进；枚举对踵点即可得到最远点对，$O(n)$。

```cpp
long double convex_diameter2(const std::vector<Point> &p) { // 返回距离平方
    int n = p.size();
    if(n <= 1) return 0;
    if(n == 2) return norm2(p[0] - p[1]);
    long double ans = 0;
    int j = 1;
    for(int i = 0; i < n; i++) {
        int next = (i + 1) % n;
        auto area = [&](int k) { return cross(p[next] - p[i], p[k] - p[i]); };
        while(area((j + 1) % n) > area(j) + eps) j = (j + 1) % n;
        ans = std::max({ans, norm2(p[i] - p[j]), norm2(p[next] - p[j])});
        int k = (j + 1) % n;
        if(std::fabs(area(k) - area(j)) <= eps)
            ans = std::max({ans, norm2(p[i] - p[k]), norm2(p[next] - p[k])});
    }
    return ans;
}
```

最小宽度：对每条凸包边求最远点到支撑线距离，再取最小。最小面积外接矩形还要维护沿边方向的两个极值，不能只求高度。

### 5. 平面最近点对

按 $x$ 分治，左右分别求最优距离 $d$；跨区间只检查距中线小于 $d$ 的条带。子问题返回时按 $y$ 排序，用归并保证总复杂度 $O(n\log n)$。

```cpp
long double closest_pair2(std::vector<Point> a) { // 返回距离平方；至少两个点
    std::sort(a.begin(), a.end(), [](Point u, Point v) {
        return u.x != v.x ? u.x < v.x : u.y < v.y;
    });
    std::vector<Point> tmp(a.size());
    std::function<long double(int, int)> solve = [&](int l, int r) -> long double {
        if(r - l <= 3) {
            long double ans = std::numeric_limits<long double>::infinity();
            for(int i = l; i < r; i++) for(int j = i + 1; j < r; j++)
                ans = std::min(ans, norm2(a[i] - a[j]));
            std::sort(a.begin() + l, a.begin() + r,
                      [](Point u, Point v) { return u.y < v.y; });
            return ans;
        }
        int mid = (l + r) / 2;
        long double x = a[mid].x;
        long double ans = std::min(solve(l, mid), solve(mid, r));
        std::merge(a.begin() + l, a.begin() + mid, a.begin() + mid, a.begin() + r,
                   tmp.begin() + l, [](Point u, Point v) { return u.y < v.y; });
        std::copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
        std::vector<Point> strip;
        for(int i = l; i < r; i++) if((a[i].x - x) * (a[i].x - x) < ans) {
            for(int j = (int)strip.size() - 1; j >= 0; j--) {
                long double dy = a[i].y - strip[j].y;
                if(dy * dy >= ans) break;
                ans = std::min(ans, norm2(a[i] - strip[j]));
            }
            strip.push_back(a[i]);
        }
        return ans;
    };
    return solve(0, a.size());
}
```


---

### 6. 扫描线

题目：[P5490 【模板】扫描线 & 矩形面积并](https://www.luogu.com.cn/problem/P5490)

运用了差分思想

假设有一条无限长的线，从$y=0$开始向上扫描

那么扫到$y=i$的时候增加的面积即为从$y=i$到$y=i+1$中间被占据的长度

<img src="ACM算法集合.assets/扫描线.png" alt="扫描线" style="zoom: 50%;" />

那么这个长度我们可以用线段树维护，从下到上不断更新，用差分思想

先离散化，假设$L_i$表示离散化后的$l$值

**假设线段树区间为$[l,r]$，那么说明是$L_l\to L_{r+1}$的范围（$L_i$是点，线段树代表的区间，需要分辨）**

假设有一个矩形从$(x1,y1)$到$(x2,y2)$其中$x1<x2,\ y1<y2$

那么在扫到$y=y1$时，将$(x1,x2)$增加$1$

在扫到$y=y2$的时候，将$(x1,x2)$减少$1$

在$y=y_i$扫描完之后，答案增加$(y_{i+1}-y_i)*sum[1]$（$sum[1]$为当前长度）

**注意：** **本题并不需要$pushdown$**，原因如下：

假设我们令$sumx_p$表示编号为$p$的子树被完全覆盖了多少次，$sum_p$为当前区间答案

那么假如$sumx_p>0$，显然这段区间全都应该加上，$sum_p=L_{r+1}-L_l$

假如$sumx_p=0$，那么$sum_p=sum_{p*2}+sum_{p*2+1}$

在更新节点时，$sumx_p$无法也无需由子树更新，原因如下：

假如$p$所在区间未更新，而$p$的子树有（减少）更新，那说明$p$所在区间至少还有一条线能全覆盖，否则就该轮到$p$这个区间减少更新了，所以子树的更新对父亲节点没任何影响

#### 6.1 注意！

排序的$cmp$函数不仅要对$r$进行排序，$r$相同的时候还要考虑需不需要对其他变量排序，以取得最大值 $or$ 需要求的值等等

**（这个问题 参见线段树例题，$P1502$窗口的星星​）**

#### 6.2 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 6e6 + 100, M = 998244353, CN = 2e5;
ll sum[N], sumx[N], pd[N], n, m, fr[N], ls[N];
ll ans;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
map<int, int> mp;
struct Point{
	int l1, r;
	int c, l2;
} s[N];
bool cmp(Point x, Point y) {
	return x.r < y.r;
    //本题不用考虑x.r==y.r的情况
    //一定要按顺序来，从下往上搜才不会出错
}
void update_sum(int l, int r, int p, int c) {
    sumx[p] += c;
    if(sumx[p] > 0) sum[p] = fr[r + 1] - fr[l];
	else sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
void update(int l, int r, int lx, int rx, int p, int c) {
	if(rx < l || r < lx) return;
	if(lx <= l && r <= rx) {
		update_sum(l, r, p, c);
		return;
	}
	int mid = (l + r) >> 1;
	update(l, mid, lx, rx, p * 2, c);
	update(mid + 1, r, lx, rx, p * 2 + 1, c); 
	update_sum(l, r, p, 0);//搜完之后记得更新
}
int main() {
	n = read(); int t = 0, num = 0;
	for(int i = 1; i <= n; i++) {
		int l1 = read(), r1 = read();
		int l2 = read(), r2 = read();
		if(l1 > l2) swap(l1, l2);
		if(r1 > r2) swap(r1, r2);
        //保证大小顺序
		s[i].l1 = l1, s[i].l2 = l2, s[i].r = r1;
		s[i + n].l1 = l1, s[i + n].l2 = l2, s[i + n].r = r2;
		s[i].c = 1, s[i + n].c = -1;
		ls[++t] = l1;
		ls[++t] = l2;
	}
	sort(ls + 1, ls + t + 1);
	sort(s + 1, s + 2 * n + 1, cmp);
	for(int i = 1; i <= t; i++) {//离散化
		if(!mp[ls[i]]) mp[ls[i]] = ++num;
		fr[mp[ls[i]]] = ls[i];
	}
	for(int i = 1; i <= 2 * n; i++) {//离散化
		s[i].l1 = mp[s[i].l1];
		s[i].l2 = mp[s[i].l2];
	}
    s[2 * n + 1].r = s[2 * n]; //边注意界
	for(int i = 1; i <= 2 * n; i++) {
		update(1, CN, s[i].l1, s[i].l2 - 1, 1, s[i].c);
		ans += (s[i + 1].r - s[i].r) * sum[1];
	}
	cout << ans;
	return 0;
}
//月雩·薇嫭
```





---

### 7. 圆

设圆心 $O$、半径 $r\ge0$。点在圆内比较 $|P-O|^2$ 与 $r^2$；直线与圆先求垂足 $H$，再沿直线方向移动 $\sqrt{r^2-|H-O|^2}$。

两圆圆心距 $d$：大于 $r_1+r_2$ 外离，小于 $|r_1-r_2|$ 内含；等号为相切。同心时单独处理。

```cpp
std::pair<int, std::vector<Point>> circle_intersections(Point a, long double r,
                                                       Point b, long double R) {
    long double d = std::sqrt(norm2(b - a));
    if(d <= eps) {
        if(std::fabs(r - R) > eps) return {0, {}};
        if(r <= eps) return {1, {a}};
        return {-1, {}}; // 重合，交点无穷多
    }
    if(d > r + R + eps || d < std::fabs(r - R) - eps) return {0, {}};
    long double x = (d * d + r * r - R * R) / (2 * d);
    long double h2 = r * r - x * x;
    if(h2 < -eps) return {0, {}};
    Point dir = (b - a) * (1 / d), mid = a + dir * x;
    if(h2 <= eps) return {1, {mid}};
    Point off = Point{-dir.y, dir.x} * std::sqrt(h2);
    return {2, {mid + off, mid - off}};
}
```

两圆公共面积：相离为 $0$，内含为小圆面积；其余用两扇形减两三角形：

$$\alpha=2\arccos\frac{d^2+r^2-R^2}{2dr},\qquad
\beta=2\arccos\frac{d^2+R^2-r^2}{2dR},$$

$$S=\frac{r^2}2(\alpha-\sin\alpha)+\frac{R^2}2(\beta-\sin\beta).$$

调用 `acos` 前将参数夹到 $[-1,1]$。最小覆盖圆可随机打乱后增量维护，边界由至多三个点确定；三点共线时用最远两点的直径圆。


---




---

## 七. 字符串

### 1. 双模数哈希(降低冲突率)

使用哈希的时候，一个模数必然能构造出冲突样例

所以如果真的有某道题卡你哈希，那请一定使用双模数哈希

#### 1.1 具体做法

其实非常非常的简单。使用两个模数即可，冲突概率呈指数级下降

```c++
h1[i] = (h1[i - 1] * p + s[i]) % M1;
h2[i] = (h2[i - 1] * p + s[i]) % M2;//第二个模数
```

只有在两个模数下都相同才能说明相同



---

### 2. $KMP$

$KMP$本质是用于找字符串前缀函数

**前缀函数：对于字符串$s$，假设$p_i=x(x<i)$，那么$s[1...x]=s[i-x+1...i]$（子串）**，且$p_i$是满足条件中最大值

可以发现，如果$s_i=s_{p_{i-1}+1}$，那么$p_i=p_{i-1}+1$（比较$s_{i-1}$的最大前缀）

由于$s[1...p_{i-1}]=s[i-p_{i-1}...i-1]$，那么对于$s_{p_{i-1}}$，可以继续比较它的前缀+1是否和$s_i$相等（相当于比较$s_{i-1}$的次大前缀）

```c++
p[1] = 0;//第一个设置为0，否则会出错
for(int i = 2; i <= n; i++) {
    int j = p[i - 1];//初始判断i-1的前缀
    while(true) {
        if(s[j + 1] == s[i] || !j) break;//匹配成功或者匹配到头
        j = p[j];//匹配不成功，往前跳
    }
    if(s[j + 1] == s[i]) j++;
    p[i] = j;
}
```

$t$为文本串，$s$为匹配串，需要求$s$在$t$中出现的位置

那么先对$s$进行一次$KMP$，然后再用$t$求在$s$中的最大前缀即可

```c++
cin >> t >> s;
n = s.size();
m = t.size();
t = " " + t;
s = " " + s;
p[1] = 0;//第一个设置为0，否则会出错
for(int i = 2; i <= n; i++) {
    int j = p[i - 1];//初始判断i-1的前缀
    while(true) {
        if(s[j + 1] == s[i] || !j) break;//匹配成功或者匹配到头
        j = p[j];//匹配不成功，往前跳
    }
    if(s[j + 1] == s[i]) j++;
    p[i] = j;
}
int j = 0;//这里无法更新t对于s的前缀，所以在循环外定义
for(int i = 1; i <= m; i++) {
    while(true) {
        if(!j || s[j + 1] == t[i]) break;
        j = p[j];
    }
    if(s[j + 1] == t[i]) j++;
    if(j == n) {
        cout << i - j + 1 << endl;
    }
}
```



---

### 3. Z 函数

$z_i$ 为后缀 $s[i\ldots]$ 与整个串的最长公共前缀长度，以下 $0$ 下标、约定 $z_0=n$。维护最右匹配段 $[l,r)$，段内复用已有结果，再暴力扩展，$O(n)$。

```cpp
std::vector<int> z_function(const std::string &s) {
    int n = s.size(), l = 0, r = 0;
    std::vector<int> z(n);
    if(n) z[0] = n;
    for(int i = 1; i < n; i++) {
        if(i < r) z[i] = std::min(r - i, z[i - l]);
        while(i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if(i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}
```

模式匹配使用 `pattern + 分隔符 + text`，分隔符不能出现在原字符集中；后半段 $z_i$ 至少为模式长度即匹配。两个串直接求匹配长度也可用扩展 KMP，避免依赖分隔符。


---

### 4. $Trie$

```c++
struct Trie {
    int son[30], cnt, fail;
} tr[N];
void build(string s) {
    int u = 0;
    for(int i = 0; i < s.size(); i++) {
        int c = s[i] - 'a';//注意这里减的是'a'
        if(!tr[u].son[c]) tr[u].son[c] = ++num;
        u = tr[u].son[c];
    }
    tr[u].cnt++;//结尾标记
}
```





---

### 5. $AC$自动机

$AC$​自动机解决的是 多模式串匹配问题

**比如，有多少个模式串在文本串中出现过**

```c++
步骤：
    1. 建立Trie树
    2. 用fail数组记录最长后缀（类似于kmp）
    3. 求答案
第二步：如果tr[fail[i]][c]存在，fail[i]=tr[fail[fa[i]]][c]
struct Trie {
	int son[30], cnt, fail;
} tr[N];
void build(string s) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';//注意这里减的是'a'
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
	}
	tr[u].cnt++;
}
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                //now的后缀和fail[now]的后缀一样
                //所以tr[now][i]的后缀和tr[fail[now]][i]的后缀一样
                //（如果存在的话）
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
             //如果tr[now][i]不存在，那么
            //相当于构建一个虚拟的点，这个点指向tr[fail[now]][i]
            //这样会一直跳知道遇到一个符合条件的位置
		}
	}
}
int solve(string t) {//求解答案，t是文本串
    //跟kmp一样，不断往前跳，直到找到一个模式串
    //然后清空模式串数量
	int ans = 0, u = 0;
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';//注意这里减的是'a'
         u = tr[u].son[c];//放在这里
		for(int j = u; j && tr[j].cnt != -1; j = tr[j].fail) {
            //tr[j].cnt=-1说明已经来过，直接退出
			ans += tr[j].cnt;
			tr[j].cnt = -1;
            //有些时候也不用.cnt=-1退出
        }
	}
	return ans;
}
signed main() {
    for(int i = 1; i <= n; i++) build();
    getfail();
    for(int i = 1; i <= m; i++) solve();
}
```

#### 5.1 $AC$自动机的优化

用$j$不断往上跳$fail$的时间复杂度很大，有时候会$TLE$

可以发现$fail$​构建的其实是一棵树，所以用拓扑序计算答案即可线性时间内求出答案

**求的是$n$个不同模式串在文本串中各自出现了多少次**

```c++
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                  tr[tr[tr[u].fail].son[i]].ru++;//新增项，指向tr[tr[u].fail].son[i]的入度+1
                //拓扑序需要
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void solve(string t) {
	int ans = 0, u = 0;
    //初状态赋值
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';//注意这里减的是'a'
        u = tr[u].son[c];
        tr[u].w++;//初始值
	}
}    
void topu() {
    queue<int> q;
    for(int i = 0; i <= num; i++) {
        if(!tr[i].ru) {
            q.push(i);
            //把入度为0的初始点加入队列
        }
    }
    while(!q.empty()) {
        int u = q.front();
        int v = tr[u].fail;//这是当前点指向的父亲节点
        q.pop();
        ans[tr[u].id] = tr[u].w;//答案赋值，每个串出现了多少次
        tr[v].w += tr[u].w;//往前相当于前缀和
        tr[v].ru--;//去掉这条边
        if(!tr[v].ru) q.push(v);//入度为0入队
    }
}
build(s[1], s[2]...);
getfail();
solve(t);//注意和前面的不同
topu();//根据拓扑序往上求答案
```

#### 5.2 优化版本各种求法

##### 5.2.1 每个模式串在文本串出现次数

###### 5.2.1.1 Code

在$solve$里面给$tr[u].w$赋值

```c++
map<string, int> mp;
struct Trie {
	int son[30], cnt, fail, id, w, ru;
} tr[N];
void build(string s, int id) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
	}
	tr[u].id = id;
}
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                tr[tr[tr[u].fail].son[i]].ru++;//新增项，指向tr[tr[u].fail].son[i]的入度+1
                //拓扑序需要
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void solve(string t) {
	int u = 0;
    //初状态赋值
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';
        u = tr[u].son[c];
        tr[u].w++;//初始值
	}
}   
void topu () {
    queue<int> q;
    for(int i = 0; i <= num; i++) {
        if(!tr[i].ru) {
            q.push(i);
            //把入度为0的初始点加入队列
        }
    }
    while(!q.empty()) {
        int u = q.front();
        int v = tr[u].fail;//这是当前点指向的父亲节点
        q.pop();
        ans[tr[u].id] = tr[u].w;//答案赋值
        tr[v].w += tr[u].w;//往前相当于前缀和
        tr[v].ru--;//去掉这条边
        if(!tr[v].ru) q.push(v);//入度为0入队
    }
}
signed main() {
	//freopen("1.in", "r", stdin);
	string t = "";
	n = read();
	for(int i = 1; i <= n; i++) {
		cin >> s[i];
		if(!mp[s[i]]) mp[s[i]] = i;
		else continue;
		build(s[i], i);
	}
	getfail();
	cin >> t;
	solve(t);
	topu();
	for(int i = 1; i <= n; i++) {
		int t = mp[s[i]];
		cout << ans[t] << endl;
	}
    return 0;
}
```

##### 5.2.2 无文本串，每个模式串在所有模式串出现次数

###### 5.2.2.1 Code

在$build$里面给每个$tr[u].w$赋值

```c++
#include<bits/stdc++.h>
#define ll long long
#define int long long 
using namespace std;
const int N = 1e6 + 200, INF = 2e18;
int n, cnt, ans[N], to[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Trie {
	int son[30], id, fail, ru, w;
} tr[N];
void init() {
	for(int i = 1; i <= n; i++) {
		ans[i] = 0;
	}
	for(int i = 0; i <= cnt; i++) {
		tr[i].w = 0;
	}
}

void build(string s, int id) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int v = s[i] - 'a';
		if(!tr[u].son[v]) tr[u].son[v] = ++cnt;
		u = tr[u].son[v]; 
		tr[u].w++;//在这里++
	}
	tr[u].id = id;
	to[id] = u;
}
void getfail() {
	queue<int> q;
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
				tr[tr[tr[u].fail].son[i]].ru++;
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
		}
	}
}
void topu() {
    queue<int> q;
    for(int i = 0; i <= cnt; i++) {
        if(!tr[i].ru) {
            q.push(i);
            //把入度为0的初始点加入队列
        }
    }
    while(!q.empty()) {
        int u = q.front();
        int v = tr[u].fail;//这是当前点指向的父亲节点
        q.pop();
        ans[u] = tr[u].w;//答案赋值，每个串出现了多少次
        //字典树上从0到u这个字符串出现的次数
        tr[v].w += tr[u].w;//往前相当于前缀和
        tr[v].ru--;//去掉这条边
        if(!tr[v].ru) q.push(v);//入度为0入队
    }
}
signed main() {
	//freopen("1.in", "r", stdin);
	n = read();
	string s[202];
	for(int i = 1; i <= n; i++) {
		cin >> s[i];
		build(s[i], i); 
	}
	getfail();
	topu();
	for(int i = 1; i <= n; i++) {
		cout << ans[to[i]] << endl; 
	}
    return 0;
}
```



1. 如果只需要判断以文本串第$i$位作为结尾是否能匹配到某个模式串，那用不到优化，也不需要$j=fail[j]$​这个操作，直接判断就行了

```c++
struct Trie {
	int son[30], cnt, fail;
} tr[N];
void build(string s) {
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int c = s[i] - 'a';//注意这里减的是'a'
		if(!tr[u].son[c]) tr[u].son[c] = ++num;
		u = tr[u].son[c];
	}
	tr[u].cnt++;
}
void getfail() {
    //bfs一层一层求
    //fail求的是最长后缀
	queue<int> q;
	for(int i = 0; i <= 25; i++) {
		if(tr[0].son[i]) {
			q.push(tr[0].son[i]);
		}
	}
    //第一层的fail全为0，从第二层开始
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		for(int i = 0; i <= 25; i++) {
            //下一层
			if(tr[u].son[i]) {
				q.push(tr[u].son[i]);
				tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                //now的后缀和fail[now]的后缀一样
                //所以tr[now][i]的后缀和tr[fail[now]][i]的后缀一样
                //（如果存在的话）
			}
			else tr[u].son[i] = tr[tr[u].fail].son[i];
             //如果tr[now][i]不存在，那么
            //相当于构建一个虚拟的点，这个点指向tr[fail[now]][i]
            //这样会一直跳知道遇到一个符合条件的位置
		}
	}
}
int solve(string t) {//求解答案，t是文本串
    //跟kmp一样，不断往前跳，直到找到一个模式串
    //然后清空模式串数量
	int ans = 0, u = 0;
	for(int i = 0; i < t.size(); i++) {
		int c = t[i] - 'a';//注意这里减的是'a'
         u = tr[u].son[c];//放在这里
		if(tr[u].id) {
            //说明这里能匹配到一个模式串
        }
	}
	return ans;
}
```



1. （需要精准到每个模式串的计数则需要优化，否则其实根本不需要回溯$fail$）



---

### 6. Manacher-马拉车算法（回文字符串）

定义：$r[i]$表示$[i-r[i],i+r[i]]$都是回文串且$[i-r[i]-1,i+r[i]+1]$不是

初始化：

e.g. 原字符串是$“abcd”$，现初始化为$“@\#a\#b\#c\#d\#\&”$

前后的$@\$$是为了防止越界，中间的隔板$\#$是为了更方便的计算$r[i]$

对于某一点$mid$，若当前点$i$在$mid$的回文串内（$i<=mid+r[mid]$）

那么$r[i]$的初始值可以根据$mid$对称过去，即$r[i]=r[2*mid-i]$

但是$i-r[i]$之前的不在$mid$的回文内，所以如果$i+r[i]>mid+r[mid]$就不行

所以有：

```c++
if(i<=mid+r[mid])r[i]=min(r[2*mid-i],mid+r[mid]-i+1);
else r[i]=1;
```

后面就一个一个的往外跳

```c++
while(s[i-r[i]]==s[i+r[i]])r[i]++;
```

#### 6.1 核心循环

```c++
for(int i=2;i<=L-2;i++){
	if(i<=mid+r[mid])r[i]=min(r[2*mid-i],mid+r[mid]-i+1);
	else r[i]=1;
    while(s[i-r[i]]==s[i+r[i]])r[i]++;
    r[i]--;//r[i]最后会多一位
    if(i+r[i]>mid+r[mid])mid=i;//更新最后的回文
    ans=max(ans,r[i]);//更新答案
}
```

#### 6.2 完整代码

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e7+2e6+10,M=1e9+7;
int n,ans,f[N],num;
string s1;
char s[N];
ll read(){
	ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void Pre(){
	s[0]='&';
	s[1]='#';
	int L=s1.size();
	num=1;
	for(int i=0;i<L;i++)s[++num]=s1[i],s[++num]='#';
	s[++num]='^';
}
int main(){
	getline(cin,s1)
	Pre();int mid=0;
	for(int i=2;i<=num-2;i++){
		if(i<=mid+f[mid])f[i]=min(f[2*mid-i],mid+f[mid]-i+1);
		else f[i]=1;
		while(s[i-f[i]]==s[i+f[i]])f[i]++;
		f[i]--;
		if(i+f[i]>mid+f[mid])mid=i;
		ans=max(ans,f[mid]);
	}
	cout<<ans;
	return 0;
}
```



---

### 7. 回文自动机（$PAM$）

经典结论：一个字符串，所有不同的回文串最多只有$n$个。

证明：以$s_i$结尾的次长回文串，一定能在以$s_i$结尾的最长回文串中翻转，从而在前面找到一个一样的回文串，所以每个位置贡献最多+1

而回文自动机可以找到所有本质不同的字符串，以及以这个字符串结尾的最长回文后缀是哪个字符串

回文自动机可以完成的操作：

1. **一个字符串中，所有回文串有哪些，以及每种回文串出现的次数**
2. **以$s_i$结尾的回文串有多少个**

可以很显然的发现，**当把回文串取半之后，往前只需要找到最长后缀就能不断回溯，这和$AC$自动机是一样的**，所以树上挂的边是一半的回文串

唯一区别在于，$PAM$需要分一下长度是奇数还是偶数

需要记录的数组（都是在树上）：

$Len_u$：以$u$​结尾的回文串有多长

$fail_u$：失配指针，和$AC$​​​自动机一样，最长的后缀能匹配到的前缀，**在回文自动机里的含义是以$u$结尾的次大回文后缀的位置**

$cnt_u$：以$u$作为结尾的回文串有多少个，显然每次刚好增加$1$

注意，初始状态有两个根节点，$0$代表长度为偶数，$1$代表长度为奇数，还有$fail_0=1$，即$0$号点指向$1$号点，$len_1=-1$

```c++
#include<bits/stdc++.h>
#define ll long long
#define int long long 
using namespace std;
const int N = 1e6 + 200, INF = 2e18;
int n;
string s;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Trie {
	int cnt, son[30], fail, len, w;
} tr[N];
int getfail(int u, int t) {
	while(true) {
		if(t - tr[u].len - 1 >= 0 && s[t - tr[u].len - 1] == s[t]) {
			//找到符合条件的最长的 
			break;
		}
		u = tr[u].fail;//否则回溯 
	}
	return u;
}
int num = 1;//注意，从1开始，因为一开始就有两个根节点了 
void build() {
	tr[0].fail = 1;
	tr[0].len = 0;
	tr[1].fail = 0;
	tr[1].len = -1;
	num = 1;//因为有两个根节点，所以从1开始 
    cin >> s;
	int u = 0;
	for(int i = 0; i < s.size(); i++) {
		int v = s[i] - 'a';
		int p = getfail(u, i);//找到以i结尾的最长回文位置
		//即最大的后缀回文 
		if(!tr[p].son[v]) {
			//如果不存在，那么只能新建一个点
			tr[++num].fail = tr[getfail(tr[p].fail, i)].son[v];
			tr[p].son[v] = num;//这个必须放在后面！！ 
			//fail指向的是次大的后缀回文 
			tr[num].len = tr[p].len + 2;//回文长度
			tr[num].cnt = tr[tr[num].fail].cnt + 1; //以i结尾的回文串的个数
            //比如：0102010，以最后一位结尾的回文串有010和0102010，所以cnt=2
		}
		u = tr[p].son[v];
		cout << tr[u].cnt << " ";//以i结尾的回文串的个数
		tr[u].w++;//代表有以u结尾的最长的回文串出现次数
        //最后拓扑序搜一下就能得到所有回文串各自出现次数
	}
    for(int i = num; i >= 2; i--) {
        //枚举所有回文串，一定要从n开始枚举，这样才正确
        tr[tr[i].fail].w += tr[i].w;//相当于拓扑序
        //比如010010的fail指向1001
        //那么1001不仅在别处出现了，也在010010出现了，所以1001出现次数+=010010出现次数
    }
}
signed main() {
	build();
    return 0;
}
```

**根据需求使用，$cnt$是以某一位结尾的回文串有多少，$w$是整个字符串中，某个回文出现了多少次**





---

### 8. 后缀数组

`sa[i]` 是排名第 $i$ 的后缀起点，`rk[pos]` 是该后缀的排名，`height[i]` 是相邻后缀 `sa[i-1]、sa[i]` 的 LCP。下面全部 $0$ 下标，`height[0]=0`。

倍增：已知长度 $2^k$ 的排名，用前后两段排名对长度 $2^{k+1}$ 排序。加入唯一最小哨兵后，可按循环位移做计数排序，时间 $O(n\log n)$，空间 $O(n)$；最后删除哨兵后缀。

```cpp
struct SuffixArray {
    std::vector<int> sa, rk, height;
    SuffixArray(const std::string &s) {
        int m = s.size(), n = m + 1;
        std::vector<int> a(n), p(n), c(n), np(n), nc(n), cnt(std::max(n, 257LL));
        for(int i = 0; i < m; i++) a[i] = (unsigned char)s[i] + 1;
        for(int x : a) cnt[x]++;
        for(int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
        for(int i = n - 1; i >= 0; i--) p[--cnt[a[i]]] = i;
        int classes = 1;
        for(int i = 1; i < n; i++) {
            if(a[p[i]] != a[p[i - 1]]) classes++;
            c[p[i]] = classes - 1;
        }
        for(int len = 1; len < n && classes < n; len <<= 1) {
            for(int i = 0; i < n; i++) {
                np[i] = p[i] - len;
                if(np[i] < 0) np[i] += n;
            }
            std::fill(cnt.begin(), cnt.begin() + classes, 0);
            for(int x : np) cnt[c[x]]++;
            for(int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
            for(int i = n - 1; i >= 0; i--) p[--cnt[c[np[i]]]] = np[i];
            nc[p[0]] = 0;
            int next_classes = 1;
            for(int i = 1; i < n; i++) {
                int u = p[i], v = p[i - 1];
                if(c[u] != c[v] || c[(u + len) % n] != c[(v + len) % n]) next_classes++;
                nc[u] = next_classes - 1;
            }
            c.swap(nc); classes = next_classes;
        }
        sa.assign(p.begin() + 1, p.end());
        rk.resize(m); height.resize(m);
        for(int i = 0; i < m; i++) rk[sa[i]] = i;
        int k = 0;
        for(int i = 0; i < m; i++) {
            if(rk[i] == 0) { k = 0; continue; }
            int j = sa[rk[i] - 1];
            while(i + k < m && j + k < m && s[i + k] == s[j + k]) k++;
            height[rk[i]] = k;
            if(k) k--;
        }
    }
};
```

两个不同后缀，设排名为 $l<r$，其 LCP 为 $\min(height[l+1\ldots r])$，可接 ST 表。相同后缀直接返回剩余长度。

不同子串数：$n(n+1)/2-\sum height_i$。最长重复子串：$\max height_i$。至少出现 $k$ 次的最长子串：在连续 $k$ 个后缀的窗口中取相邻 LCP 最小值，再取最大。


---

### 9. 后缀自动机 SAM

一个状态对应相同 `endpos` 集合的若干子串，长度范围为 $(len_{link},len]$。从初态出发的路径恰好对应原串所有子串；转移图按长度递增，无环。

每次在末尾加入一个字符，新建状态表示当前完整前缀；若已有转移不满足长度关系，则复制状态，拆开它所代表的长度区间。非空串至多 $2n$ 个状态，固定字符集时构建 $O(n)$。

```cpp
struct SAM {
    struct Node {
        std::array<int, 26> next{};
        int link = -1, len = 0, occ = 0;
    };
    std::vector<Node> tr = std::vector<Node>(1);
    int last = 0;
    void extend(char ch) { // 小写字母
        int c = ch - 'a', cur = tr.size();
        tr.push_back(Node());
        tr[cur].len = tr[last].len + 1;
        tr[cur].occ = 1;
        int p = last;
        while(p != -1 && !tr[p].next[c]) { tr[p].next[c] = cur; p = tr[p].link; }
        if(p == -1) tr[cur].link = 0;
        else {
            int q = tr[p].next[c];
            if(tr[p].len + 1 == tr[q].len) tr[cur].link = q;
            else {
                Node copy = tr[q];
                int clone = tr.size();
                tr.push_back(copy);
                tr[clone].len = tr[p].len + 1;
                tr[clone].occ = 0;
                while(p != -1 && tr[p].next[c] == q) {
                    tr[p].next[c] = clone; p = tr[p].link;
                }
                tr[q].link = tr[cur].link = clone;
            }
        }
        last = cur;
    }
    void build_occurrences() { // 全串插完后调用一次，之后不再 extend
        std::vector<int> cnt(tr[last].len + 1), order(tr.size());
        for(auto &v : tr) cnt[v.len]++;
        for(int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
        for(int i = (int)tr.size() - 1; i >= 0; i--) order[--cnt[tr[i].len]] = i;
        for(int i = (int)order.size() - 1; i > 0; i--) {
            int v = order[i];
            tr[tr[v].link].occ += tr[v].occ;
        }
    }
    int distinct_substrings() {
        int ans = 0;
        for(int i = 1; i < (int)tr.size(); i++) ans += tr[i].len - tr[tr[i].link].len;
        return ans;
    }
    int count(const std::string &s) { // 非空模式串，先 build_occurrences
        int p = 0;
        for(char ch : s) {
            p = tr[p].next[ch - 'a'];
            if(!p) return 0;
        }
        return tr[p].occ;
    }
};
```

`occ` 先只在真实前缀状态加一，克隆状态置零，再沿 suffix link 按长度降序累加。最长出现至少 $k$ 次的子串为 $\max_{occ_v\ge k}len_v$。

两串最长公共子串：用第一串建 SAM，在第二串上维护当前状态与匹配长度；失配时沿 link 回退并缩短长度，再尝试转移。每个字符均摊 $O(1)$。

多串 LCS：每个串求各状态的最大匹配长度，沿 link 降序传播时截到父状态的最大长度，最后对所有串取最小。统计第 $k$ 小子串则在转移 DAG 上预处理可达路径数，按字符顺序跳过整块。


---

## 八. 博弈论

### 1. 博弈论

无上准则：对于当前操作的选手，必须要选择对于$ta$来说最优解

何为最优解？若进行某一步操作之后，劣势增大，则绝对不是最优解

常见最优解：1. 和上一位选手进行一样的操作   2. 通过这次操作，使得某些数据的总和为特定的数（比如这一次和上一次取数的总数为3，之类的）  3. 模仿上一位选手的操作，比如上一位选手选择最大/最小，那本次操作选当前集合的最大/最小

因为是博弈论，两者最优解**一定是相同的**

所以**操作具有同质化**

**同时，很重要的一点，在博弈论中，数据有两种分类：无效数据和有效数据**

**如果某个数据对双方影响为$0$，即双方都有方法使得这个数据无影响，那这个数据就称为无效数据**

**反之，有效数据一定对答案有贡献。那么只需要判断有效数据的最优选择方式即可**



#### 1.1 总结

1. 双方最优解具有同质化特征，若推断出双方操作方法大不相同，则几乎可以肯定是错的
2. 计算最优解之前，一定要先判断什么数据是**无效数据**，即双方一定能通过某种操作达到平衡的数据





---

### 2. 必胜态与必败态

以下默认：两人轮流操作、完全信息、无随机因素、无平局，不能操作的人输。

- 必败态 P：所有后继都是必胜态；无后继的终态也是 P。
- 必胜态 N：至少能走到一个必败态。

先列小状态，再找规律；对称、配对、奇偶只是证明策略的工具。一个策略要同时说明“我能走到目标状态”和“对方无法一直停留在目标状态”。

### 3. Nim

若干堆石子，每次选择一堆，拿走任意正数。所有堆大小异或为 $0$ 时先手败，否则先手胜。

证明：异或为零时改变一堆必变成非零；非零时取异或和最高的 $1$ 所在位，存在某堆 $a_i$ 该位为 $1$，将它改成 $a_i\oplus X<a_i$，即可把总异或变成零。

```cpp
std::pair<int, int> nim_move(const std::vector<int> &a) {
    int x = 0;
    for(int v : a) x ^= v;
    if(x == 0) return {-1, 0};
    for(int i = 0; i < (int)a.size(); i++)
        if((a[i] ^ x) < a[i]) return {i, a[i] - (a[i] ^ x)};
    return {-1, 0}; // 返回堆下标、拿走数量
}
```

#### 3.1 反 Nim

规则改为拿走最后一颗的人输。至少有一堆非空时：若所有非空堆都是 $1$，堆数为偶数时先手胜；否则仍按总异或是否非零判定。不能把普通 Nim 的取法直接执行到最后，需在只剩一堆大于 $1$ 时控制留下的单石堆奇偶。

### 4. SG 函数与组合游戏

适用于有限、无环的公平组合游戏：同一局面下双方可选操作相同。定义

$$SG(u)=mex\{SG(v):u\to v\},$$

其中 mex 是最小未出现非负整数，终态 SG 为 $0$。SG 为零等价于必败态。

若一次只能操作一个独立子游戏，各部分状态互不影响，则总 SG 为各部分 SG 的异或。独立性与“一次只选一个”都不能省略。

#### 4.1 减法游戏

一堆 $n$ 颗，每次取走集合 $S$ 中一个正数。$SG_n=mex\{SG_{n-s}:s\in S,s\le n\}$。

```cpp
std::vector<int> subtraction_sg(int n, const std::vector<int> &moves) {
    std::vector<int> sg(n + 1), seen(moves.size() + 1);
    for(int i = 1; i <= n; i++) {
        for(int x : moves) if(x > 0 && x <= i) seen[sg[i - x]] = i;
        while(seen[sg[i]] == i) sg[i]++;
    }
    return sg;
}
```

每个局面的 mex 不超过合法后继数量，时间 $O(n|S|)$，空间 $O(n+|S|)$。有限取法集合的 SG 序列最终周期，但不能只凭短前缀就确定周期起点与长度。

### 5. 常见经典模型

#### 5.1 巴什博弈

一堆石子，每次取 $1\sim k$ 颗，最后取完者胜。必败态是 $n\equiv0\pmod{k+1}$；对方取 $x$，补取 $k+1-x$。若取法不是连续区间，该结论不直接适用。

#### 5.2 威佐夫博弈

两堆，每次取一堆任意正数，或两堆同时取相同正数。令 $a\le b,k=b-a$，必败态为

$$a=\lfloor k\varphi\rfloor,\quad b=\lfloor k\varphi^2\rfloor,
\qquad\varphi=\frac{1+\sqrt5}{2}.$$

前几组：$(0,0),(1,2),(3,5),(4,7),(6,10)$。大范围直接浮点取整可能错在边界，判定实现需匹配数值范围。

#### 5.3 斐波那契博弈

一堆 $n$ 颗，第一手可取 $1\sim n-1$，之后每次最多取上一步的两倍，取完者胜。$n$ 是斐波那契数时先手败；否则由 Zeckendorf 分解取最小的斐波那契项，可进入对应的控制策略。

斐波那契数取 $1,2,3,5,8,\ldots$。规则中的“首手不能全取”和“后手至多两倍”任一改变，都要重新分析。

#### 5.4 欧几里得博弈

两个正整数，每次用较大者减去较小者的正整数倍，不能减成负数，出现零后无法操作的一方输。令 $a\le b$：$a=b$ 或 $b\ge2a$ 时当前方必胜；否则只能减一次，转成 $(b-a,a)$ 并交换胜负。

```cpp
bool euclid_first_win(int a, int b) { // a,b>0
    bool first = true;
    while(true) {
        if(a > b) std::swap(a, b);
        if(a == b || b / a >= 2) return first;
        b -= a;
        first = !first;
    }
}
```

#### 5.5 阶梯 Nim

第 $i$ 级有 $a_i$ 个石子，每次从某一级移动任意正数个到前一级，第 $0$ 级视为移出。结论为奇数级 $a_1\oplus a_3\oplus\cdots$；偶数级的操作可通过相邻奇数级的应对抵消。

#### 5.6 树上删边游戏

有根树，每次删一条边并删去与根断开的部分，不能操作者输。子树 SG 满足

$$SG_u=\bigoplus_{v\text{ 为 }u\text{ 的儿子}}(SG_v+1).$$

叶子 SG 为 $0$。这是删边模型；若改成删点、只允许删叶子或允许选不同连通块，不能直接沿用。

### 6. 有向图上的输赢与平局

棋子沿有向边移动，不能走的人输；允许无限走则为平局。终点为败态，败态的任意前驱为胜态；一个点的所有后继均为胜态时，该点为败态。反图上队列传播，剩余未知点为平局，$O(n+m)$。

```cpp
std::vector<int> graph_game(const std::vector<std::vector<int>> &g) {
    int n = g.size();
    std::vector<std::vector<int>> rev(n);
    std::vector<int> left(n), state(n); // -1 败，1 胜，0 平局
    std::queue<int> q;
    for(int u = 0; u < n; u++) {
        left[u] = g[u].size();
        for(int v : g[u]) rev[v].push_back(u);
        if(left[u] == 0) { state[u] = -1; q.push(u); }
    }
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(int v : rev[u]) {
            if(state[v]) continue;
            if(state[u] == -1) { state[v] = 1; q.push(v); }
            else if(--left[v] == 0) { state[v] = -1; q.push(v); }
        }
    }
    return state;
}
```

有环时不能直接递归求普通 SG；题目另有限制步数时，把剩余步数加入状态即可形成有向无环的状态依赖。

### 7. 策略恢复与打表

总 SG 非零时，选一个子游戏，把它的 SG 改为目标异或值；目标值小于原 SG 时，mex 定义保证存在对应后继，具体操作仍需在原游戏中寻找。

小数据打表优先记录胜负、SG、最优操作，再看差分、周期、同余与对称性。发现规律后证明必败集合的两条性质：集合内部没有合法转移，集合外总能走入集合。


---

## 九. 杂项

### 1. 莫队

#### 1.1 莫队阅读须知

**用莫队别开$define\ int\ long\ long$!!**

你是否因为暴力不够优雅而苦恼？那就快试试莫队吧！

使用条件：

$a. $ 对于$n,m\le 5e5$的数据

$b. $ 如果是区间离线求答案

那么可以用莫队

众所周知，莫队通过改变区间顺序从而降低复杂度

那么询问区间排序方法到底是什么？

假如某个题的排序需要用到$x=2\ or\ 3$个关键字

$A.$ 对于前$2$个关键字，一定是先$L$然后$R$

$B.$ 对于前$x-1$个关键字，一定是所在块的编号，最后一个关键字则为本身大小

可以对比带修莫队和普通莫队

#### 1.2 莫队(基础版)

使用条件：

$A.\ O(n*sqrt(min(n,m)))$满足时间限制

$B.\ $求的是区间问题，并且$[l,r]$的答案能转移到$[l+1,r],\ [l-1,r],\ [l,r+1],\ [l,r-1]$

莫队本质上就是**暴力的优化**（条件$B$很好的说明了这一点）

那么满足条件后，证明时间复杂度可以见[$Oi-Wiki$(莫队)](https://oi-wiki.org/misc/mo-algo/)

**前排提醒：当$m<<n$的时候，块的区间长度为$n/\sqrt m$（分成$\sqrt{m}$ 块）是最优解**

##### 1.2.1 解法

$A.$ 首先找到区间之间的关系

$B.$ **然后以查询区间的$L$所在块编号作为第一关键字排序，以$R$作为第二关键字排序**

（最重要的一条，这样使得时间复杂度成立）

$C.$ 令$[l,r]$表示当前区间，然后**暴力**计算。需要注意的是$l,r$如何变换

**特别注意！！第一关键字和第二关键字有区别！！**

```c++
bool cmp1(Mo x, Mo y) {
	if(vis[x.l] == vis[y.l]) 
		return x.r < y.r;//第二关键字字是R！！注意
	return vis[x.l] < vis[y.l];
}
```

**特别注意！！有可能出现$l > r$，考虑这种情况下$add$和$sub$函数会不会出问题，这点非常重要！！**

##### 1.2.2 Code

```c++
int l = 1, r = 0;
for(int i = 1; i <= m; i++) {
    while(l > s[i].l) Solve(--l);
    while(l < s[i].l) Solve(l++);
    while(r > s[i].r) Solve(r--);
    while(r < s[i].r) Solve(++r);
}
```

$A.$ 从$[l,r]$到$[l-1,r]$：需要加上 $l-1$ 位置上的贡献，所以是$--l$

$B.$ 从$[l,r]$到$[l+1,r]$：需要减去 $l$ 位置上的贡献，所以是$l++$

$C.$ 从$[l,r]$到$[l,r-1]$：需要减去 $r$ 位置上的贡献，所以是$r--$

$D.$ 从$[l,r]$到$[l,r+1]$：需要加上 $r+1$ 位置上的贡献，所以是$++r$

根据变化规则，所以$l$和$r$的初始值分别是$1,0$（可以验算一下）

例题：[小 Z 的袜子](https://www.luogu.com.cn/problem/P1494)

##### 1.2.3 Solution & Code

首先把式子推一下，发现$[L,R]$区间假如：

有$a,b,c...$颜色的袜子，数量分别为$x,y,z...$

那么$ans=(x*(x-1)/2+y*(y-1)/2+...)/((R-L+1)*(R-L)/2)$

即$ans=(x^2+y^2+z^2+...-(x+y+...))/((R-L+1)*(R-L)/2)$

所以$ans=((\sum num_i^2)-(R-L+1))/((R-L+1)*(R-L))$

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e5 + 100, M = 998244353, INF = 1e9 + 10;
ll ans1, num[N];
int n, m, a[N], vis[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Mo {
	int l, r, id;
} s[N];
struct Ans {
	ll ans1, ans2;
} ans[N];
bool cmp1(Mo x, Mo y) {
	if(vis[x.l] == vis[y.l]) 
		return x.r < y.r;
	return vis[x.l] < vis[y.l];
}
void update(int x, ll y) {
	ans1 = ans1 + 2ll * num[a[x]] * y + 1;
	num[a[x]] += y;
}
int main() {
	n = read(), m = read(); 
	for(int i = 1; i <= n; i++) a[i] = read();
	int Len = sqrt(min(n, m)), L = 0, R = 0, t = 0;
	while(true) {
		t++;
		L = R + 1;
		R = min(L + Len - 1, n);
		for(int i = L; i <= R; i++) vis[i] = t;
		if(R == n) break;
	}
	for(int i = 1; i <= m; i++) {
		s[i].l = read();
		s[i].r = read();
		s[i].id = i;
	}
	sort(s + 1, s + m + 1, cmp1);//排序
	int l = 1, r = 0;
	for(int i = 1; i <= m; i++) {
		while(l > s[i].l) update(--l, 1);
		while(l < s[i].l) update(l++, -1);
		while(r > s[i].r) update(r--, -1);
		while(r < s[i].r) update(++r, 1);
		ll Lx = s[i].r - s[i].l + 1, u = 0, v = 0;
		u = ans1 - Lx;
		v = Lx * (Lx - 1);
		if(s[i].l == s[i].r) {
			ans[s[i].id].ans1 = 0;
			ans[s[i].id].ans2 = 1;
			continue;
		}
		ll g = __gcd(u, v);
		u /= g, v /= g;
		ans[s[i].id].ans1 = u; ans[s[i].id].ans2 = v;
	}
	for(int i = 1; i <= m; i++) {
		printf("%lld/%lld\n", ans[i].ans1, ans[i].ans2);
	}
	return 0;
}
```

#### 1.3 回滚莫队

有时候发现进行**“减”**操作的时候，无法回溯到上一个状态

那么这个时候就要用到回滚莫队

具体来说

$A.$ 假如查询的区间都在一个块内，那直接暴搜即可

（**注意暴搜的所有数据和莫队数据是分开的，以防数据污染！**）

$B.$ 假如不在一个块内，**那么必然$R$所在块的编号大于$L$所在块的编号**

$I.$ 假如当前搜索的区间的$l$（左端点）所在的块和上一次搜索的不一样，那么把区间重置

（假设$l$所在块的右端点为$R$，假设当前查询区间为$[l,r]$）

步骤：

①把$l,r$分别移动到$R+1$和$R$，移动的同时把所有数据清零

（**这里显然$l$必定会往后移，而$r$不确定如何移动，所以都需要写上**）

②$ans$清零，同时令$last\_block=block[l]$（更新上一次查找$\ l$所在的块）

**由于排序的时候，按照同一个块内$r$从小到大排序，所以可以保存$[R,r]$的答案**

**每一次更新答案从这个区间更新**（$l$每次都从$R$往前加，$r$从上一次的$r$往后加，如此保证了**“减”操作的时候根本不需要更新答案！**），最后把区间从$[l,r]$又减回$[R,r]$即可，减的时候不用更新答案

可以证明时间复杂度依然为$O(N^{\frac{3}{2}})$

**尤其需要注意！！！**

$A.$ 排序以$r$的大小为第二关键字，而不是$r$所在块编号！！！

$B.$ 每次$ansx$更新$[R,r]$的答案，而$ansy$更新当前询问的答案，需要分开！！

$C.$ 每次搜寻完之后需要令$\ l\ $**回滚**到$l=R$

关键部分代码：

```c++
void add(int x, int y) {
    //进行更改
    if(y == 1) //更新 ansx
	if(y == 2) //更新 ansy
	if(y == 3) //不需要更新答案，因为只是区间重置，反正最后答案也会清空
}
void sub(int x) {
    //回溯
}
for(int i = 1; i <= m; i++) {
    if(s[i].lbl == s[i].rbl) {//s[i].rbl为l所在块的编号
        int __ansx = 0;
        //暴搜
        ans[s[i].id] = __ansx;
        continue;
    }

    if(s[i].lbl != last_block) { //s[i].lbl为l所在块的编号
        last_block = s[i].lbl;
        while(r > BR[s[i].lbl]) sub(r--);//BR为某个块的右端点位置
        while(r < BR[s[i].lbl]) add(++r, 3);
        while(l < BR[s[i].lbl] + 1) sub(l++);
        ansx = 0;
    }
    while(r < s[i].r) add(++r, 1);
    int lx = l; ansy = ansx;
    while(lx > s[i].l) add(--lx, 2);
    ans[s[i].id] = ansy;
    while(lx < l) sub(lx++);//用lx进行回滚
}
```

##### 1.3.1 例题：回滚莫队&不删除莫队

**题目地址：**[回滚莫队&不删除莫队](https://www.luogu.com.cn/problem/P5906)

###### 1.3.1.1 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e6 + 100, M = 998244353, INF = 1e9 + 10;
int n, m, bl[N], a[N], ans[N], ansx, ansy;
int NowL[N], NowR[N], ToL[N], ToR[N], BR[N], __NowL[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
map<int, int> mp;
struct Mo {
	int l, r, id;
	int lbl, rbl;
} s[N];
bool cmp(Mo x, Mo y) {
	if(bl[x.l] == bl[y.l]) 
		return x.r < y.r;
	return bl[x.l] < bl[y.l];
}
void add(int x, int y) {
	if(NowL[a[x]] > x) NowL[a[x]] = x;
	if(NowR[a[x]] < x) NowR[a[x]] = x;
	if(y == 1) ansx = max(ansx, NowR[a[x]] - NowL[a[x]]);
	else ansy = max(ansy, NowR[a[x]] - NowL[a[x]]);
}
void sub(int x) {
	if(NowL[a[x]] == x) NowL[a[x]] = ToR[x];
	if(NowR[a[x]] == x) NowR[a[x]] = ToL[x];
}
int main() {
	n = read(); int cnt = 0;
	for(int i = 1; i <= n; i++) {
		a[i] = read();
		if(!mp[a[i]]) mp[a[i]] = ++cnt;
		a[i] = mp[a[i]];//离散化
	}
	//ToR,ToL分别求i处这个数右边，左边跟它最近的相同的数的下标
	mp.clear();
	for(int i = 1; i <= n; i++) {
		if(mp[a[i]]) ToL[i] = mp[a[i]];
		mp[a[i]] = i;
	}
	mp.clear();
	for(int i = n; i >= 1; i--) {
		ToR[i] = n + 1;
		if(mp[a[i]]) ToR[i] = mp[a[i]];
		mp[a[i]] = i;
	}
	
	int Len = pow(n, 1.0 / 2.0);
	int L = 0, R = 0, px = 0;
	while(true) {
		px++;
		L = R + 1;
		R = min(L + Len - 1, n);
		BR[px] = R;
		for(int i = L; i <= R; i++) bl[i] = px;
		if(R == n) break;
	}
	
	m = read();
	for(int i = 1; i <= m; i++) {
		s[i].l = read();
		s[i].r = read();
		s[i].id = i;
		s[i].lbl = bl[s[i].l];
		s[i].rbl = bl[s[i].r];
	}

	sort(s + 1, s + m + 1, cmp);
	int l = 1, r = 0, last_block = 0;
	for(int i = 1; i <= n; i++) NowL[i] = n + 1;//NowL,NowR为某个数在区间内最右边和最左边的位置
	int F = 0;
	for(int i = 1; i <= m; i++) {
		if(s[i].lbl == s[i].rbl) {
			int __ansx = 0;
			for(int j = s[i].l; j <= s[i].r; j++)
				__NowL[a[j]] = n + 1;
			for(int j = s[i].l; j <= s[i].r; j++) {
				if(__NowL[a[j]] == n + 1) __NowL[a[j]] = j;
				__ansx = max(__ansx, j - __NowL[a[j]]);
			}
			ans[s[i].id] = __ansx;
			continue;
		}
		if(s[i].lbl != last_block) {
			last_block = s[i].lbl;
			while(r > BR[s[i].lbl]) sub(r--);
			while(r < BR[s[i].lbl]) add(++r, 3);
			while(l < BR[s[i].lbl] + 1) sub(l++);
			ansx = 0;
		}
		while(r < s[i].r) add(++r, 1);
		int lx = l; ansy = ansx;
		while(lx > s[i].l) add(--lx, 2);
		ans[s[i].id] = ansy;
		while(lx < l) sub(lx++);

	}
	for(int i = 1; i <= m; i++) cout << ans[i] << endl;
	return 0;
}

```

##### 1.3.2 例题2：历史研究

**题目地址：**[历史研究](https://loj.ac/p/2874)

###### 1.3.2.1 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e6 + 100, M = 998244353, INF = 1e9 + 10;
ll n, m, bl[N], a[N], ans[N], ansx, ansy, num[N];
ll BR[N], _num[N], b[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
map<int, int> mp;
struct Mo {
	int l, r, id;
	int lbl, rbl;
} s[N];
bool cmp(Mo x, Mo y) {
	if(bl[x.l] == bl[y.l]) 
		return x.r < y.r;
	return bl[x.l] < bl[y.l];
}
void add(int x, int y) {
	num[a[x]]++;
	if(y == 1) ansx = max(ansx, num[a[x]] * b[a[x]]);
	else ansy = max(ansy, num[a[x]] * b[a[x]]);
}
void sub(int x) {
	num[a[x]]--;
}
int main() {
	n = read();	m = read(); int cnt = 0;
	for(int i = 1; i <= n; i++) {
		a[i] = read();
		if(!mp[a[i]]) mp[a[i]] = ++cnt, b[cnt] = a[i];
		a[i] = mp[a[i]];//离散化
	}
	int Len = pow(n, 1.0 / 2.0);
	ll L = 0, R = 0, px = 0;
	while(true) {
		px++;
		L = R + 1;
		R = min(L + Len - 1, n);
		BR[px] = R;
		for(int i = L; i <= R; i++) bl[i] = px;
		if(R == n) break;
	}

	for(int i = 1; i <= m; i++) {
		s[i].l = read();
		s[i].r = read();
		s[i].id = i;
		s[i].lbl = bl[s[i].l];
		s[i].rbl = bl[s[i].r];
	}
	sort(s + 1, s + m + 1, cmp);
	ll l = 1, r = 0, last_block = 0;
	for(int i = 1; i <= m; i++) {
		if(s[i].lbl == s[i].rbl) {
			ll _ansx = 0;
			for(int j = s[i].l; j <= s[i].r; j++) _num[a[j]] = 0;
			for(int j = s[i].l; j <= s[i].r; j++) {
				_num[a[j]]++;
				_ansx = max(_ansx, _num[a[j]] * b[a[j]]);
			}
			ans[s[i].id] = _ansx;
			continue;
		}
		if(s[i].lbl != last_block) {
			last_block = s[i].lbl;
			while(r > BR[s[i].lbl]) sub(r--);
			while(r < BR[s[i].lbl]) add(++r, 3);
			while(l < BR[s[i].lbl] + 1) sub(l++);
			ansx = 0;
		}
		while(r < s[i].r) add(++r, 1);
		int lx = l; ansy = ansx;
		while(lx > s[i].l) add(--lx, 2);
		ans[s[i].id] = ansy;
		while(lx < l) sub(lx++);

	}
	for(int i = 1; i <= m; i++) cout << ans[i] << endl;
	return 0;
}
```

#### 1.4 带修莫队(带修改)

说实话感觉用处不是特别大，限制比较多

带修莫队和普通莫队区别不大

因为带了修改，那么我们考虑把修改也看成一维（当作时间节点来算）（原先的$[l,r]$算作两维）

同时记录$[l,r]$所处的时间，这样修改$[l,r]$的时候同时就能知道该怎么修改了

设置区间长度为$n^{\frac{2}{3}}$为最优解，**时间复杂度为$O(n^{\frac{5}{3}})$（所以限制很大）**

**注意！！带修莫队 仅支持 单点修改！！**

##### 1.4.1 New Code

新增代码：

```c++
void timeUp()
void timeDown()
int t = 0;//t和r差不多
for(int i = 1; i <= q; i++) {
    while(t < s[i].t) timeUp(++t, l, r);
    while(t > s[i].t) timeDown(t--, l, r);
}
```

$timeUp$和$timeDown$都有两个操作

$A.$ **判断修改区间是否被当前区间包含(这一步也比较重要)**，若不包含则无需修改当前答案

$B.$ 无论是否在区间内，都必须交换修改条件（详情见下）

**注意：$timeUp$和$timeDown$修改的时候需要$swap$一下**

比如，操作是把$a_i$的值改成$b_j$，那么需要$swap(a_i,b_j)$

这样操作能满足必要条件：

$A.$ $a_i$的值一定正确，是最新状态的值

**还有一点，用$swap$的$compare(cmp)$的时候，$time$维度放在最后一层**

**注意！！和普通莫队cmp不一样**

```c++
bool cmp(Mo x, Mo y) {
	if(bl[x.l] == bl[y.l]) {
		if(bl[x.r] == bl[y.r]) 
			return x.t < y.t;
		return bl[x.r] < bl[y.r];
	}
	return bl[x.l] < bl[y.l];
}
```



##### 1.4.2 例题：数颜色 / 维护队列

**题目地址：**[数颜色 / 维护队列](https://www.luogu.com.cn/problem/P1903)

###### 1.4.2.1 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e6 + 100, M = 998244353, INF = 1e9 + 10;
int n, m, bl[N], num[N], a[N], ans[N], ansx;
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
struct Mo {
	int l, r, t, id;
} s[N];
struct R {
	int p, c;
} rc[N];
bool cmp(Mo x, Mo y) {
	if(bl[x.l] == bl[y.l]) {
		if(bl[x.r] == bl[y.r]) 
			return x.t < y.t;
		return bl[x.r] < bl[y.r];
	}
	return bl[x.l] < bl[y.l];
}
void add(int x) {
	if(!num[x]) ansx++;
	num[x]++;
}
void sub(int x) {
	num[x]--;
	if(!num[x]) ansx--;
}
void timeup(int x, int l, int r) {
	if(rc[x].p >= l && rc[x].p <= r) {//需要在区间才能修改
		add(rc[x].c);
		sub(a[rc[x].p]);
	}
	swap(a[rc[x].p], rc[x].c);//必须swap
}
void timedown(int x, int l, int r) {
	if(rc[x].p >= l && rc[x].p <= r) {
		add(rc[x].c);
		sub(a[rc[x].p]);
	}	
	swap(a[rc[x].p], rc[x].c);
}
int main() {
	n = read(), m = read();
	for(int i = 1; i <= n; i++) a[i] = read();
	int Len = pow(n, 2.0 / 3.0), L = 0, R = 0, px = 0;
	while(true) {
		px++;
		L = R + 1;
		R = min(L + Len - 1, n);
		for(int i = L; i <= R; i++) bl[i] = px;
		if(R == n) break;
	}
	int cntr = 0, cntq = 0;
	for(int i = 1; i <= m; i++) {
		string x; int l = 0, r = 0;
		cin >> x;
		l = read(), r = read(); 
		if(x[0] == 'Q') {
			s[++cntq].l = l, s[cntq].r = r;
			s[cntq].id = cntq, s[cntq].t = cntr;
            //当前存了多少修改即可看做当前的时间
		}
		else {
            //询问和修改分开保存            
			rc[++cntr].p = l, rc[cntr].c = r;
		}
	}
	sort(s + 1, s + cntq + 1, cmp);
	int l = 1, r = 0, t = 0;
	for(int i = 1; i <= cntq; i++) {
		while(l < s[i].l) sub(a[l++]);
		while(l > s[i].l) add(a[--l]);
		while(r < s[i].r) add(a[++r]);
		while(r > s[i].r) sub(a[r--]);
        //新增维度：时间维度
		while(t < s[i].t) timeup(++t, l, r);
		while(t > s[i].t) timedown(t--, l, r);
		ans[s[i].id] = ansx;
	}
	for(int i = 1; i <= cntq; i++) {
		printf("%d\n", ans[i]);
	}
	return 0;
}
```

#### 1.5 莫队·例题

##### 1.5.1 大爷的字符串题

**题目地址：**[大爷的字符串题](https://www.luogu.com.cn/problem/P3709)

###### 1.5.1.1 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e6 + 100, M = 998244353, INF = 1e9 + 10;
int n, m, bl[N], ansx = 0, a[N], num[N], ans[N], numx[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
map<int, int> mp;
struct Mo {
	int l, r, id;
} s[N];
bool cmp(Mo x, Mo y) {
	if(bl[x.l] == bl[y.l]) 
		return x.r < y.r;
	return bl[x.l] < bl[y.l];
}
void add(int x) {
	numx[num[a[x]]]--;
	num[a[x]]++;
	numx[num[a[x]]]++;
	ansx = max(ansx, num[a[x]]);
}
void sub(int x) {
	numx[num[a[x]]]--;
	if(num[a[x]] == ansx) {
		if(!numx[num[a[x]]]) ansx--;
	}
	num[a[x]]--;
	numx[num[a[x]]]++;
}
int main() {
	n = read(), m = read();
	int Len = pow(min(n, m), 1.0 / 2.0);
	int L = 0, R = 0, blt = 0, cnt = 0;
	for(int i = 1; i <= n; i++) {
		a[i] = read();
		if(!mp[a[i]]) mp[a[i]] = ++cnt;
		a[i] = mp[a[i]];
	}
	while(true) {
		blt++;
		L = R + 1;
		R = min(L + Len - 1, n);
		for(int i = L; i <= R; i++) bl[i] = blt;
		if(R == n) break;
	}
	for(int i = 1; i <= m; i++) {
		s[i].l = read();
		s[i].r = read();
		s[i].id = i;
	}
	sort(s + 1, s + m + 1, cmp);
	int l = 1, r = 0;
	numx[0] = INF;
	for(int i = 1; i <= m; i++) {
		while(l < s[i].l) sub(l++);
		while(l > s[i].l) add(--l);
		while(r < s[i].r) add(++r);
		while(r > s[i].r) sub(r--);
		ans[s[i].id] = ansx;
	}
	for(int i = 1; i <= m; i++) printf("%d\n", -ans[i]);
	return 0;
}
```

##### 1.5.2 小清新人渣的本愿

**题目地址：**[小清新人渣的本愿](https://www.luogu.com.cn/problem/P3674)

###### 1.5.2.1 Solution

考虑莫队

思考一个问题：假设我们已知区间$[l,r]$中出现过哪些数，如何验证是否存在两个数$a,\ b$（可以重复选择）满足$a+b=x$或者$a-b=x$或者$a*b=x$

对于$a*b=x$很好做，直接$O(\sqrt{x})$暴搜即可做

对于$a+b=x$和$a-b=x$，可以发现$a,b$都非常小，所以可以直接**用$BitSet$做**

**其实这种思想还挺模板化的**

用$bitset$记录哪些数出现过（假设为$bitset<N + 10> bs1, bs2;$，$bs2[i]=bs1[N-i]$）

$A.$ 对于$a-b=x$是否存在，验证：

```c++
bs3 = bs1 & (bs1 >> x) 
```

若$bs3$不等于$0$，那么说明至少存在一组$a,b$满足$a-b=x$

$B. $ 对于$a+b=x$是否存在，验证：

```c++
bs3 = bs1 & (bs2 >> (N - x))
```

 若$bs3$不等于$0$，那么说明至少存在一组$a,b$满足$a+b=x$

![1749738432791-screenshot](ACM算法集合.assets/1749738432791-screenshot.png)

###### 1.5.2.2 Code

```c++
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N = 1e5 + 100, M = 998244353, INF = 1e9 + 10, Nx = 1e5;
int n, m, bl[N], ansx = 0, a[N], num[N], ans[N], ansy, cnt[4];
int BR[N], _vis[N];
ll read() {
	ll x = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
	while(ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return x * f;
}
bitset<N> bt1, bt2;
struct Mo {
	int l, r, id, x, op;
} s[N];
bool cmp(Mo x, Mo y) {
	if(bl[x.l] == bl[y.l]) 
		return x.r < y.r;
	return bl[x.l] < bl[y.l];
}

void add(int x) {
	num[a[x]]++;
	bt1[a[x]] = true;
	bt2[Nx - a[x]] = true;
}
void sub(int x) {
	num[a[x]]--;
	if(!num[a[x]]) {
		bt1[a[x]] = false;
		bt2[Nx - a[x]] = false;
	}
}

void Solve() {
	sort(s + 1, s + m + 1, cmp);
	ansx = ansy = 0;
	int l = 1, r = 0;
	for(int i = 1; i <= m; i++) {
		while(r < s[i].r) add(++r);
		while(r > s[i].r) sub(r--);
		while(l < s[i].l) sub(l++);
		while(l > s[i].l) add(--l);
		if(s[i].op == 1) {
			bitset<N> bt3 = bt1 & (bt1 >> s[i].x);
			if(bt3.count()) {
				ans[s[i].id] = true;
				continue;
			}
			ans[s[i].id] = false;
		}
		else if(s[i].op == 2) {
			bitset<N> bt3 = bt1 & (bt2 >> (Nx - s[i].x));
			if(bt3.count()) {
				ans[s[i].id] = true;
				continue;
			}
			ans[s[i].id] = false;
		}
		else {
			for(int j = 1; j <= sqrt(s[i].x); j++) {
				if(s[i].x % j != 0) continue;
				if(bt1[j] && bt1[(s[i].x / j)]) {
					ans[s[i].id] = true;
					break;
				}
			}
		}
	}
}

int main() {
	n = read(), m = read();
	int Len = pow(min(n, m), 1.0 / 2.0);
	int L = 0, R = 0, blt = 0;
	for(int i = 1; i <= n; i++) a[i] = read();
	while(true) {
		blt++;
		L = R + 1;
		R = min(L + Len - 1, n); 
		for(int i = L; i <= R; i++) bl[i] = blt;
		if(R == n) break;
	}
	for(int i = 1; i <= m; i++) {
		int op = read(), l = read(), r = read(), x = read();
		s[i].l = l;
		s[i].r = r;
		s[i].id = i;
		s[i].x = x;
		s[i].op = op;
	}
	Solve();
	for(int i = 1; i <= m; i++) {
		if(ans[i] == true) printf("hana\n");
		else printf("bi\n");
	}
	return 0;
}
```



---

#### 1.6 莫队复杂度与块长

普通莫队按左端点分块，块内右端点交替升降。移动代价常见 $O(qB+n^2/B)$，故可取 $B\approx n/\sqrt q$；$q\approx n$ 时为 $\sqrt n$。每次增删的耗时还要乘进去。

带修莫队状态为 $(l,r,t)$，必须能够撤销修改，并在被修改位置处于当前区间时同步维护答案。树上莫队用欧拉序记录点的出现奇偶，路径缺少的 LCA 单独加入、查询后撤回。





---

### 2. 分块

把序列分成长度约 $B$ 的块，整块使用汇总信息或懒标记，零散部分暴力。单次区间操作常见 $O(B+n/B)$，取 $B\approx\sqrt n$；查询、修改数量不均衡时按总代价选块长。

**区间加、区间和：**`a` 与 `sum` 存不含标记的值，整块加只改 `tag`。下面 $0$ 下标、闭区间，单次 $O(B+n/B)$，空间 $O(n)$。

```cpp
struct SqrtDecomposition {
    int n, B;
    std::vector<int> a, sum, tag;
    SqrtDecomposition(const std::vector<int> &v) : n(v.size()), a(v) {
        B = std::max(1LL, (int)std::sqrt((long double)n));
        sum.resize((n + B - 1) / B); tag.resize(sum.size());
        for(int i = 0; i < n; i++) sum[i / B] += a[i];
    }
    void add(int l, int r, int v) {
        for(int i = l; i <= r; ) {
            int b = i / B, end = std::min(n - 1, (b + 1) * B - 1);
            if(i % B == 0 && end <= r) { tag[b] += v; i = end + 1; }
            else { a[i] += v; sum[b] += v; i++; }
        }
    }
    int query(int l, int r) {
        int ans = 0;
        for(int i = l; i <= r; ) {
            int b = i / B, end = std::min(n - 1, (b + 1) * B - 1);
            if(i % B == 0 && end <= r) {
                ans += sum[b] + tag[b] * (end - i + 1); i = end + 1;
            } else { ans += a[i] + tag[b]; i++; }
        }
        return ans;
    }
};
```

块内维护有序数组可处理“区间加、查询小于某值的数量”；零散修改后重建对应块。块内有序数组与懒标记的含义必须统一。

### 3. CDQ 分治

处理偏序、时间先后与 DP 转移。对第一维排序/按时间排列，递归左右两半，再统计左半对右半的贡献；第二维归并，第三维用树状数组。

**例：三维偏序。**对每个点统计满足 $x_j\le x_i,y_j\le y_i,z_j\le z_i$ 的其他点数量。完全相同的点先合并成权重，最后补上同组的 $cnt-1$。

```cpp
std::vector<int> dominance3(std::vector<std::array<int, 3>> points) {
    int n = points.size();
    if(n == 0) return {};
    std::sort(points.begin(), points.end());
    struct Node { int x, y, z, cnt, ans; };
    std::vector<Node> a;
    std::vector<int> zs;
    for(auto p : points) {
        if(!a.empty() && a.back().x == p[0] && a.back().y == p[1] && a.back().z == p[2])
            a.back().cnt++;
        else a.push_back({p[0], p[1], p[2], 1, 0});
        zs.push_back(p[2]);
    }
    std::sort(zs.begin(), zs.end());
    zs.erase(std::unique(zs.begin(), zs.end()), zs.end());
    for(auto &p : a) p.z = std::lower_bound(zs.begin(), zs.end(), p.z) - zs.begin() + 1;
    std::vector<int> bit(zs.size() + 1);
    auto add = [&](int x, int v) { for(; x < (int)bit.size(); x += x & -x) bit[x] += v; };
    auto query = [&](int x) { int s = 0; for(; x; x -= x & -x) s += bit[x]; return s; };
    std::vector<Node> tmp(a.size());
    std::function<void(int, int)> solve = [&](int l, int r) {
        if(l >= r) return;
        int mid = (l + r) / 2;
        solve(l, mid); solve(mid + 1, r);
        int i = l;
        for(int j = mid + 1; j <= r; j++) {
            while(i <= mid && a[i].y <= a[j].y) { add(a[i].z, a[i].cnt); i++; }
            a[j].ans += query(a[j].z);
        }
        for(int k = l; k < i; k++) add(a[k].z, -a[k].cnt);
        std::merge(a.begin() + l, a.begin() + mid + 1, a.begin() + mid + 1, a.begin() + r + 1,
                   tmp.begin() + l, [](const Node &u, const Node &v) { return u.y < v.y; });
        std::copy(tmp.begin() + l, tmp.begin() + r + 1, a.begin() + l);
    };
    solve(0, a.size() - 1);
    std::vector<int> ans(n);
    for(auto p : a) ans[p.ans + p.cnt - 1] += p.cnt;
    return ans; // ans[k]：恰有 k 个其他点不大于自己的点数
}
```

时间 $O(n\log^2 n)$，空间 $O(n)$。严格/非严格偏序影响排序同值时的处理顺序与查询边界。CDQ 维护的树状数组在每次合并后撤销，不能残留到其他分治区间。

用于 DP 时，顺序常为“先解左半、左半转移到右半、再解右半”，与静态偏序的两边都先递归不同。


---

### 4. 整体二分

多次区间第 $k$ 小，且允许离线单点修改。按值域二分答案，同时扫描全部事件；用树状数组只维护值 $\le mid$ 的修改，查询其数量决定进入左半还是右半。

事件顺序必须保持时间顺序。修改拆成旧值 `-1`、新值 `+1`；初始数组也先转成插入事件。全部值统一离散到 $[1,V]$。

```cpp
struct KthEvent {
    int type = 0;
    int pos = 0, value = 0, delta = 0; // type=0：单点频数修改
    int l = 0, r = 0, k = 0, id = 0; // type=1：区间第 k 小
};
std::vector<int> offline_kth(int n, int V, std::vector<KthEvent> events, int q) {
    std::vector<int> bit(n + 1), ans(q);
    auto add = [&](int x, int v) { for(; x <= n; x += x & -x) bit[x] += v; };
    auto prefix = [&](int x) { int s = 0; for(; x; x -= x & -x) s += bit[x]; return s; };
    std::function<void(int, int, std::vector<KthEvent>&)> solve =
        [&](int lo, int hi, std::vector<KthEvent> &ops) {
            if(ops.empty()) return;
            if(lo == hi) {
                for(auto e : ops) if(e.type == 1) ans[e.id] = lo;
                return;
            }
            int mid = (lo + hi) / 2;
            std::vector<KthEvent> left, right;
            for(auto e : ops) {
                if(e.type == 0) {
                    if(e.value <= mid) { add(e.pos, e.delta); left.push_back(e); }
                    else right.push_back(e);
                } else {
                    int cnt = prefix(e.r) - prefix(e.l - 1);
                    if(e.k <= cnt) left.push_back(e);
                    else { e.k -= cnt; right.push_back(e); }
                }
            }
            for(auto e : ops) if(e.type == 0 && e.value <= mid) add(e.pos, -e.delta);
            solve(lo, mid, left); solve(mid + 1, hi, right);
        };
    solve(1, V, events);
    return ans;
}
```

位置 $1\sim n$，查询编号 $0\sim q-1$，保证每次 $k$ 合法。返回离散排名；时间 $O((n+m)\log V\log n)$，$m$ 为后续事件数。



### 5. 线段树分治

将操作的有效期写成 $[l,r)$，挂到时间线段树覆盖的节点。DFS 进入节点时施加操作，离开时撤销；叶子回答该时刻询问。

动态连通性：边的加入到删除之间是有效区间，配合可撤销并查集。未删除的边延续到末时刻，重复边需要计数或独立编号。每条有效区间进入 $O(\log q)$ 个节点。


---

### 6. 折半搜索

$n\approx40$、子集枚举 $2^n$ 不行时拆成两半，各枚举 $2^{n/2}$ 个状态后排序、二分或双指针配对。

**例：不超过 $T$ 的最大子集和。**允许负数和空集，所有子集和及 $T-x$ 均需在 long long 内。

```cpp
std::pair<bool, int> meet_in_middle(const std::vector<int> &a, int T) {
    auto generate = [&](int l, int r) {
        std::vector<int> s{0};
        for(int i = l; i < r; i++) {
            int m = s.size();
            for(int j = 0; j < m; j++) s.push_back(s[j] + a[i]);
        }
        return s;
    };
    int mid = a.size() / 2;
    auto left = generate(0, mid), right = generate(mid, a.size());
    std::sort(right.begin(), right.end());
    bool found = false;
    int ans = 0;
    for(int x : left) {
        auto it = std::upper_bound(right.begin(), right.end(), T - x);
        if(it == right.begin()) continue;
        int v = x + *std::prev(it);
        if(!found || v > ans) { found = true; ans = v; }
    }
    return {found, ans};
}
```

时间 $O(n2^{n/2})$，空间 $O(2^{n/2})$。计数题保留重复和的频数，不能直接去重。




---

### 9. 随机化

随机打乱常用于打散输入顺序、随机增量算法与降低针对固定结构的攻击。固定种子用于复现，正式随机种子在程序开始处生成一次。

```cpp
struct CustomHash {
    static unsigned long long splitmix64(unsigned long long x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    std::size_t operator()(unsigned long long x) const {
        static const unsigned long long seed =
            std::chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + seed);
    }
};
// std::unordered_map<int, int, CustomHash> mp;
```

哈希仍是概率方法。多集合相等可给每种值随机权并维护权值和，按位异或只保留奇偶，不能区分偶数次重复；单个哈希不提供确定性保证。

#### 9.1 随机抽样

若每次独立命中目标的概率至少为 $p$，抽 $k$ 次全失败概率至多 $(1-p)^k$。例如多数元素占比超过一半，可抽样候选后再线性验证；最终验证是确定性的。

### 10. 模拟退火

维护当前解与历史最优解。最小化目标时，改进必接受，变差 $\Delta>0$ 以 $e^{-\Delta/T}$ 的概率接受，逐步降温。步长应与坐标尺度、温度匹配，多起点重复。

```cpp
std::pair<double, double> anneal2d(
    const std::function<double(double, double)> &f,
    double x, double y, double xmin, double xmax, double ymin, double ymax,
    double T, double cooling, int rounds, std::mt19937_64 &rng) {
    std::uniform_real_distribution<double> U(0.0, 1.0);
    double bx = x, by = y, cur = f(x, y), best = cur, initial = T;
    for(int i = 0; i < rounds; i++) {
        double scale = std::sqrt(T / initial);
        double nx = std::clamp(x + (2 * U(rng) - 1) * (xmax - xmin) * scale, xmin, xmax);
        double ny = std::clamp(y + (2 * U(rng) - 1) * (ymax - ymin) * scale, ymin, ymax);
        double val = f(nx, ny), delta = val - cur;
        if(delta <= 0 || U(rng) < std::exp(-delta / T)) {
            x = nx; y = ny; cur = val;
            if(cur < best) { best = cur; bx = x; by = y; }
        }
        T = std::max(T * cooling, 1e-12);
    }
    return {bx, by};
}
```

初始点在边界内，$T>0,0<cooling<1$，目标值有限。它不保证全局最优；已知凸性、单峰或可精确求解时优先利用性质。迭代次数、初温与目标值尺度需要结合题目调整。




---

