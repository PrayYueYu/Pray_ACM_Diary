#include "testlib.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

// Arguments: shape relations T sum_n seed
// Example Polygon script (insert a manual sample before these lines):
// gen chain down 1 200000 1 > $
// gen chain up 1 200000 2 > $
// gen chain alternating 1 200000 3 > $
// gen chain mostly-up 1 200000 4 > $
// gen star random 1 200000 5 > $
// gen binary mostly-down 1 200000 6 > $
// gen broom random 1 200000 7 > $
// gen random random 1 200000 8 > $
// gen mixed random 100 200000 9 > $
// gen mixed random 10000 200000 10 > $
// gen mixed random 10000 10000 11 > $
// gen mixed alternating 20 80 12 > $

struct Edge {
    int parent;
    int child;
    char relation;
};

int chooseParent(const std::string& shape, int child, int n) {
    if (shape == "chain") {
        return child - 1;
    }
    if (shape == "star") {
        return 1;
    }
    if (shape == "binary") {
        return child / 2;
    }
    if (shape == "broom") {
        return std::min(child - 1, std::max(1, n / 2));
    }
    return rnd.next(1, child - 1);
}

bool isIncreasing(const std::string& relations, int depth) {
    if (relations == "up") {
        return true;
    }
    if (relations == "down") {
        return false;
    }
    if (relations == "alternating") {
        return depth % 2 == 1;
    }
    if (relations == "mostly-up") {
        return rnd.next(0, 99) != 0;
    }
    if (relations == "mostly-down") {
        return rnd.next(0, 99) == 0;
    }
    return rnd.next(0, 1) == 1;
}

void generateTree(int n, const std::string& shape, const std::string& relations) {
    std::vector<int> label(n + 1);
    std::iota(label.begin(), label.end(), 0);
    shuffle(label.begin() + 2, label.end());

    std::vector<int> depth(n + 1);
    std::vector<Edge> edges;
    edges.reserve(n - 1);
    for (int child = 2; child <= n; ++child) {
        const int parent = chooseParent(shape, child, n);
        depth[child] = depth[parent] + 1;
        const char relation = isIncreasing(relations, depth[child]) ? '<' : '>';
        edges.push_back({label[parent], label[child], relation});
    }
    shuffle(edges.begin(), edges.end());

    std::cout << n << '\n';
    for (const Edge& edge : edges) {
        std::cout << edge.parent << ' ' << edge.child << ' ' << edge.relation << '\n';
    }
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    ensuref(argc == 6, "usage: gen <shape> <relations> <T> <sum_n> <seed>");

    const std::string shape = opt<std::string>(1);
    const std::string relations = opt<std::string>(2);
    const int tests = opt<int>(3);
    const int totalNodes = opt<int>(4);
    const int seed = opt<int>(5);

    const std::vector<std::string> shapes = {"chain", "star", "binary", "broom", "random"};
    const std::vector<std::string> relationModes = {
        "up", "down", "alternating", "random", "mostly-up", "mostly-down"
    };
    ensuref(shape == "mixed" || std::find(shapes.begin(), shapes.end(), shape) != shapes.end(),
            "shape must be chain, star, binary, broom, random, or mixed");
    ensuref(std::find(relationModes.begin(), relationModes.end(), relations) != relationModes.end(),
            "relations must be up, down, alternating, random, mostly-up, or mostly-down");
    ensuref(1 <= tests && tests <= 10000, "T must be in [1, 10000]");
    ensuref(tests <= totalNodes && totalNodes <= 200000, "sum_n must be in [T, 200000]");
    ensuref(seed >= 0, "seed must be nonnegative");

    std::ios::sync_with_stdio(false);
    std::cout << tests << '\n';
    for (int test = 0; test < tests; ++test) {
        const int n = totalNodes / tests + (test < totalNodes % tests ? 1 : 0);
        const std::string& treeShape = shape == "mixed" ? rnd.any(shapes) : shape;
        generateTree(n, treeShape, relations);
    }
}
