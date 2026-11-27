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
