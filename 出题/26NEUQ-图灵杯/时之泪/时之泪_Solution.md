# 时之泪 题解

## 题意简述

给定一棵以节点 $1$ 为根的树，以及每条父子边两端节点权值的大小关系。在满足这些关系的权值排列中，求树上逆序对数量的最大值。一个树上逆序对由权值较大的严格祖先和权值较小的后代组成。

## 逆序对数量的上界

称父节点权值小于子节点权值的边为上升边，其余边为下降边。

考虑一个严格祖先与后代组成的有序对 $(u,v)$。如果从 $u$ 到 $v$ 的路径只包含上升边，根据不等式的传递性，必有 $a_u<a_v$。因此，只有路径上含有至少一条下降边的祖先与后代才可能构成逆序对。这类有序对的总数就是答案的上界。

## 构造达到上界的排列

记 $b_v$ 为从根节点到 $v$ 的路径上的下降边数，$h_v$ 为 $v$ 的深度，根节点深度为 $0$。

将节点按 $b_v$ 从大到小排列。若 $b_v$ 相同，则按 $h_v$ 从小到大排列。若仍相同，则按节点编号从小到大排列。对排序后的节点依次赋予权值 $1,2,\ldots,n$。

对任意严格祖先与后代组成的有序对 $(u,v)$：

- 如果从 $u$ 到 $v$ 的路径包含下降边，则 $b_u<b_v$，所以 $v$ 排在 $u$ 前面，有 $a_v<a_u$。
- 如果从 $u$ 到 $v$ 的路径只包含上升边，则 $b_u=b_v$ 且 $h_u<h_v$，所以 $u$ 排在 $v$ 前面，有 $a_u<a_v$。

把这两条结论用在父子边上，可知构造出的排列满足所有给定的大小关系。同时，所有路径上含有下降边的祖先与后代都构成了逆序对，因此达到了上界。

## 线性统计

记 $r_v$ 为从根节点到 $v$ 的路径末尾连续上升边的条数。节点 $v$ 有 $h_v$ 个严格祖先，其中恰有 $r_v$ 个祖先到 $v$ 的路径只包含上升边。因此，以 $v$ 为后代的逆序对数量最多为 $h_v-r_v$，且前述构造能同时达到每个节点的最大值。

从根节点出发按父节点先于子节点的顺序遍历，初始令 $h_1=r_1=0$。对于父节点为 $u$ 的节点 $v$，有 $h_v=h_u+1$，且

$$
r_v =
\begin{cases}
r_u+1, & \text{若 } (u,v) \text{ 为上升边，}\\
0, & \text{若 } (u,v) \text{ 为下降边。}
\end{cases}
$$

遍历时累加 $h_v-r_v$，得到答案 $\sum_{v=1}^{n}(h_v-r_v)$。当树是一条全由下降边组成的链时，答案可达 $\frac{n(n-1)}{2}$，所以累加变量使用 64 位整数。

## 复杂度分析

每组数据的时间复杂度和空间复杂度均为 $O(n)$。设第 $i$ 组数据的点数为 $n_i$，所有数据组的总时间复杂度为 $O\left(\sum_{i=1}^{T}n_i\right)$。

## 参考代码

```cpp
#include <iostream>
#include <vector>

struct Edge {
    int child;
    bool increasing;
};

long long maxInversions(int n) {
    std::vector<std::vector<Edge>> children(n + 1);
    for (int i = 1; i < n; ++i) {
        int parent, child;
        char relation;
        std::cin >> parent >> child >> relation;
        children[parent].push_back({child, relation == '<'});
    }

    std::vector<int> order;
    order.reserve(n);
    order.push_back(1);
    std::vector<int> depth(n + 1);
    std::vector<int> increasingSuffix(n + 1);
    long long answer = 0;

    for (int i = 0; i < n; ++i) {
        int parent = order[i];
        for (const Edge& edge : children[parent]) {
            int child = edge.child;
            depth[child] = depth[parent] + 1;
            increasingSuffix[child] = edge.increasing ? increasingSuffix[parent] + 1 : 0;

            // The suffix counts ancestors whose path to child is entirely increasing.
            answer += depth[child] - increasingSuffix[child];
            order.push_back(child);
        }
    }
    return answer;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int tests;
    if (!(std::cin >> tests)) {
        return 0;
    }
    while (tests-- > 0) {
        int n;
        std::cin >> n;
        std::cout << maxInversions(n) << '\n';
    }
}
```

## 写作说明

本稿供图灵杯出题组内部验题使用。题意简述、解法、证明及参考代码由生成式 AI 撰写。
