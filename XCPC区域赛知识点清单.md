# XCPC 区域赛算法知识点清单

> 面向目标：区域赛银牌上位。本文按 OI Wiki 的知识板块整理基础到进阶算法，并结合 2024、2025 两年公开题目与题解标注优先级。**这里只列知识点，不安排训练日程。**

## 范围与优先级

- 核对范围：每年 CCPC 4 场区域赛 + CCPC Final；ICPC 6 场区域赛 + EC-Final。两年共 **24 场、310 题**。
- 题数：20 场区域赛各 13 题、2 场 CCPC Final 各 13 题、2 场 EC-Final 各 12 题。
- 口径：ICPC 依照每年 6 场中国大陆赛点列出。每场均附赛题入口；公开讲解可用时同时链接讲解。少数赛事没有找到统一官方讲解页，会明确链接到公开选手题解。
- 优先级是结合这些赛事公开讲解的定性归纳，不是对每题多标签后计算的精确频次。一个题目可能同时涉及多个知识点。

| 标记 | 含义 |
| --- | --- |
| **P0 · 优先学习/加强** | 银牌稳定得分的常用基础模型；应做到识别快、实现稳、复杂度判断正确 |
| **P1 · 熟练掌握** | 区域赛常见中档与进阶模型；应能识别并独立完成典型实现 |
| **P2 · 进阶了解** | 偶尔出现或实现成本较高的专题；先掌握适用条件和核心思想 |

## 近两年赛事与题目来源

### 2024（12 场，155 题）

| 类别 | 赛事 | 题数 | 赛题与题解 |
| --- | --- | ---: | --- |
| CCPC 区域赛 | Harbin | 13 | [赛题](https://contest.ucup.ac/contest/1817?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1817&r=2) |
| CCPC 区域赛 | Jinan | 13 | [赛题](https://contest.ucup.ac/contest/1843?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1843&r=2) |
| CCPC 区域赛 | Zhengzhou | 13 | [赛题](https://contest.ucup.ac/contest/1873?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1873&r=1) |
| CCPC 区域赛 | Chongqing | 13 | [赛题](https://codeforces.com/gym/106030) · [题解](https://blog.mohao.me/p/solution-ccpc24-chongqing) |
| CCPC Final | 2024 Final | 13 | [赛题](https://contest.ucup.ac/contest/2036?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2036&r=2) |
| ICPC 区域赛 | Chengdu | 13 | [赛题](https://contest.ucup.ac/contest/1821?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1821&r=1) |
| ICPC 区域赛 | Nanjing | 13 | [赛题](https://contest.ucup.ac/contest/1828?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1828&r=2) |
| ICPC 区域赛 | Shenyang | 13 | [赛题](https://contest.ucup.ac/contest/1865?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1865&r=2) |
| ICPC 区域赛 | Kunming | 13 | [赛题](https://contest.ucup.ac/contest/1871?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1871&r=1) |
| ICPC 区域赛 | Hangzhou | 13 | [赛题](https://contest.ucup.ac/contest/1893?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1893&r=1) |
| ICPC 区域赛 | Shanghai | 13 | [赛题](https://contest.ucup.ac/contest/1913?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1913&r=1) |
| EC-Final | 2024 EC-Final | 12 | [赛题](https://contest.ucup.ac/contest/1894?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=1894&r=1) |

### 2025（12 场，155 题）

| 类别 | 赛事 | 题数 | 赛题与题解 |
| --- | --- | ---: | --- |
| CCPC 区域赛 | Harbin | 13 | [赛题](https://codeforces.com/gym/106184) · [官方题解 PDF](https://codeforces.com/gym/106184/attachments/download/34219/ccpc-harbin-hotbody-%28final%29.pdf) |
| CCPC 区域赛 | Jinan | 13 | [赛题](https://contest.ucup.ac/contest/2693?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2693&r=1) |
| CCPC 区域赛 | Zhengzhou | 13 | [赛题](https://contest.ucup.ac/contest/2661?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2661&r=1) |
| CCPC 区域赛 | Chongqing | 13 | [赛题](https://contest.ucup.ac/contest/3387?v=1) · [公开题解](https://www.cnblogs.com/xx019/p/22916621) |
| CCPC Final | 2025 Final | 13 | [赛题](https://contest.ucup.ac/contest/3727?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=3727&r=1) |
| ICPC 区域赛 | Xi'an | 13 | [赛题](https://contest.ucup.ac/contest/2562?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2562&r=1) |
| ICPC 区域赛 | Chengdu | 13 | [赛题](https://contest.ucup.ac/contest/2567?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2567&r=1) |
| ICPC 区域赛 | Nanjing | 13 | [赛题](https://contest.ucup.ac/contest/2581?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2581&r=2) |
| ICPC 区域赛 | Shenyang | 13 | [赛题](https://contest.ucup.ac/contest/2641?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2641&r=2) |
| ICPC 区域赛 | Wuhan | 13 | [赛题](https://contest.ucup.ac/contest/2609?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2609&r=2) |
| ICPC 区域赛 | Shanghai | 13 | [赛题](https://contest.ucup.ac/contest/2908?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=2908&r=1) |
| EC-Final | 2025 EC-Final | 12 | [赛题](https://contest.ucup.ac/contest/3295?v=1) · [官方讲解](https://contest.ucup.ac/download.php?type=attachments&id=3295&r=1) |

**题解中的主要重复信号：**观察与构造、贪心与不变量、基础数论和组合计数、图搜索与最短路、基础及状态 DP、区间数据结构。多场讲解也涉及字符串、几何、期望、生成函数等专题；后几类出现时往往更依赖建模或题目特有转化。

## OI Wiki 知识板块

| 基础与搜索 | 核心算法 | 专题算法 |
| --- | --- | --- |
| [基础](https://oi-wiki.org/basic/) · [搜索](https://oi-wiki.org/search/) | [数据结构](https://oi-wiki.org/ds/) · [动态规划](https://oi-wiki.org/dp/) · [图论](https://oi-wiki.org/graph/) | [数学](https://oi-wiki.org/math/) · [字符串](https://oi-wiki.org/string/) · [计算几何](https://oi-wiki.org/geometry/) · [杂项](https://oi-wiki.org/misc/) |

## P0 · 优先学习/加强

### 基础、复杂度与实现

- [ ] **复杂度与算法选型**：时间/空间复杂度、摊还分析、常见数据规模对应的算法量级。
- [ ] **实现基本功**：排序、枚举、模拟、递归；C++ STL 容器、迭代器和常见操作复杂度。
- [ ] **边界与数值**：`long long` / `__int128`、溢出、取模、浮点误差、空区间、下标与多测清理。
- [ ] **基础预处理**：前缀和、后缀和、差分、二维前缀和、坐标离散化。
- [ ] **常见技巧**：双指针、滑动窗口、位运算、popcount、排序后扫描。

### 观察、贪心、构造与搜索

- [ ] **观察与证明**：奇偶性、计数不变量、极值/交换论证、反证；用小规模暴力或随机数据验证猜想。
- [ ] **贪心与构造**：排序贪心、分情况构造、局部选择正确性证明、字典序或最小操作数构造。
- [ ] **二分**：二分查找、边界模板、二分答案、单调性证明；了解单峰/凸函数三分。
- [ ] **DFS / BFS**：网格与连通块、树遍历、状态图建模、路径恢复、搜索剪枝。
- [ ] **状态搜索**：0-1 BFS、优先队列搜索、乘积/余数/子集状态图的建模。

### 常用数据结构

- [ ] **基础容器**：栈、队列、双端队列、优先队列/堆。
- [ ] **单调结构**：单调栈、单调队列，维护区间最值和最近更大/更小元素。
- [ ] **树状数组**：单点修改、前缀和、逆序对、离散化后的排名统计。
- [ ] **线段树**：区间查询、单点/区间修改、懒标记；根据值域掌握动态开点。
- [ ] **并查集**：连通性、连通块合并、Kruskal；理解路径压缩与按秩合并。
- [ ] **离线处理**：排序扫描、查询重排、前缀/后缀贡献、差分维护。

### DP 基础与高频模型

- [ ] **DP 通用方法**：状态含义、转移、初值、遍历顺序、答案位置和复杂度。
- [ ] **线性/序列 DP**：LIS、子序列、前后缀状态、状态机 DP。
- [ ] **背包**：0/1、完全、多重、分组背包；一维压缩时的遍历顺序。
- [ ] **区间 DP**：合并区间、区间划分、括号/博弈类区间状态。
- [ ] **树形 DP 与 DAG DP**：子树合并、树上选取、拓扑序转移。
- [ ] **状压 DP**：子集枚举、旅行商类状态、位掩码集合转移。
- [ ] **计数 DP**：用 DP 处理组合计数、贡献统计和有限状态转移。

### 图论基础

- [ ] **图的存储与遍历**：邻接表、DFS/BFS、连通分量、二分图染色。
- [ ] **最短路**：BFS、0-1 BFS、Dijkstra；能判断边权条件和选用算法。
- [ ] **DAG 与拓扑序**：拓扑排序、DAG 上路径、可行性判断和 DP。
- [ ] **最小生成树**：Kruskal + 并查集，理解何时需要生成森林。
- [ ] **树的基本性质**：深度、父子关系、子树大小、直径、树上距离。
- [ ] **二分图匹配基础**：匈牙利算法的匹配过程与增广路思想。

### 数学与基础几何

- [ ] **数论基础**：gcd/lcm、扩展欧几里得、质数筛、质因数分解、因数枚举。
- [ ] **模运算**：快速幂、乘法取模、逆元、同余和模意义下的边界处理。
- [ ] **组合计数**：阶乘/组合数预处理、排列组合、容斥入门、贡献法。
- [ ] **概率基础**：期望线性性、等概率与概率转移的基本计算。
- [ ] **几何基础**：点与向量、点积/叉积、方向判断、线段相交、距离和凸包。

## P1 · 熟练掌握

### 图论与树

- [ ] Floyd、Bellman–Ford；负权边与负环判定。
- [ ] 强连通分量、缩点 DAG、割点与桥。
- [ ] LCA、倍增、树上差分、换根 DP、虚树。
- [ ] 欧拉路/回路、拓扑排序应用、2-SAT。
- [ ] 最大流/最小割、最小费用最大流；二分图匹配与带权匹配。
- [ ] 树链剖分、树上 DSU、点分治/重心分解。
- [ ] 图博弈：胜负态、SG 函数、必胜/必败状态构造。

### 数据结构与离线算法

- [ ] 动态开点线段树、持久化线段树、主席树、线段树合并。
- [ ] 树套树、可持久化 Trie、平衡树（Treap / Splay）。
- [ ] 分块、莫队、带修改莫队、回滚莫队、树上莫队。
- [ ] 扫描线、CDQ 分治、整体二分、离线排序与逆序处理。
- [ ] 李超线段树、线段树 Beats；掌握适用的维护条件。

### 动态规划、数学与优化

- [ ] 数位 DP、概率/期望 DP、轮廓线 DP、子集 DP、SOS DP。
- [ ] meet-in-the-middle、子集枚举、子集卷积基本思想。
- [ ] 单调队列优化、分治优化、四边形不等式/Knuth 优化。
- [ ] 斜率优化、凸壳优化、WQS 二分、斜率技巧。
- [ ] 欧拉函数、CRT、Lucas、莫比乌斯反演、线性筛函数。
- [ ] 高斯消元、线性基、矩阵快速幂、基础博弈论。
- [ ] 生成函数基础、线性期望、贡献法、组合恒等变形。

### 字符串与计算几何

- [ ] Trie、KMP、Z 函数、字符串哈希、Manacher。
- [ ] AC 自动机、后缀数组、后缀自动机；了解失配树/后缀结构上的统计。
- [ ] 旋转卡壳、扫描线、最近点对、半平面交。
- [ ] 圆与多边形交、面积并、凸性判定与几何优化。

## P2 · 进阶了解

### 高级图论与数据结构

- [ ] Link-Cut Tree、Top Tree、动态树、动态连通性。
- [ ] 支配树、最小树形图、Steiner Tree、平面图算法。
- [ ] 一般图匹配、带权一般图匹配、拟阵交和特殊匹配构造。
- [ ] 持久化平衡树、高级线段树维护、可撤销数据结构。

### 高级 DP、数学与字符串

- [ ] DP 套 DP、复杂分治优化、指数生成函数与形式幂级数。
- [ ] FFT/NTT、多项式逆/对数/指数、快速插值。
- [ ] Pollard–Rho、原根、离散对数、狄利克雷卷积/杜教筛。
- [ ] Burnside / Pólya、进阶组合恒等式、概率方法。
- [ ] 后缀树、回文自动机、Lyndon 分解和字符串高级自动机。

### 高级几何、搜索与其他

- [ ] 三维几何、最小圆覆盖、三角剖分、复杂几何精度控制。
- [ ] A、IDA、双向搜索、α-β 剪枝、DLX。
- [ ] 随机化、模拟退火、交互题的信息量与查询策略。
- [ ] 表达式树/语法解析、稀疏矩阵、特殊结构优化。

## 参考入口

- [OI Wiki 完整目录](https://oi-wiki.org/sitemap.xml)
- [CCPC 官网](https://ccpc.io/)
- [ICPC Regional Results](https://icpc.global/regionals/results/2025)
- 赛事题目和讲解链接见上方 24 场清单。
