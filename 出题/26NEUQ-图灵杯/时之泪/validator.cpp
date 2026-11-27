#include "testlib.h"

#include <vector>

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    constexpr int maxTests = 10000;
    constexpr int maxTotalNodes = 200000;

    const int tests = inf.readInt(1, maxTests, "T");
    inf.readEoln();

    int totalNodes = 0;
    for (int test = 1; test <= tests; ++test) {
        setTestCase(test);
        const int n = inf.readInt(1, maxTotalNodes, "n");
        inf.readEoln();
        totalNodes += n;
        ensuref(totalNodes <= maxTotalNodes, "sum of n exceeds %d", maxTotalNodes);

        // Each vertex other than 1 must appear exactly once as a child.
        std::vector<bool> hasParent(n + 1);
        std::vector<std::vector<int>> children(n + 1);
        for (int i = 1; i < n; ++i) {
            const int parent = inf.readInt(1, n, "u");
            inf.readSpace();
            const int child = inf.readInt(1, n, "v");
            inf.readSpace();
            inf.readToken("[<>]", "s");
            inf.readEoln();

            ensuref(child != 1, "the root has a parent");
            ensuref(parent != child, "vertex %d has an edge to itself", child);
            ensuref(!hasParent[child], "vertex %d has multiple parent edges", child);
            hasParent[child] = true;
            children[parent].push_back(child);
        }

        std::vector<int> order;
        order.reserve(n);
        order.push_back(1);
        for (std::size_t i = 0; i < order.size(); ++i) {
            for (int child : children[order[i]]) {
                order.push_back(child);
            }
        }
        ensuref(order.size() == static_cast<std::size_t>(n),
                "not all vertices are reachable from root 1");
    }

    inf.readEof();
}
