#include "testlib.h"

int main(int argc, char* argv[]) {
    setName("compare one 64-bit integer per test case");
    registerTestlibCmd(argc, argv);

    constexpr int maxTests = 10000;
    constexpr long long maxNodes = 200000;
    constexpr long long maxAnswer = maxNodes * (maxNodes - 1) / 2;

    const int tests = inf.readInt(1, maxTests, "T");
    for (int test = 1; test <= tests; ++test) {
        const long long expected = ans.readLong(0LL, maxAnswer, "answer");
        if (ouf.seekEof()) {
            quitf(_wa, "missing answer for test case %d", test);
        }

        const long long actual = ouf.readLong();
        if (actual != expected) {
            quitf(_wa, "test case %d: expected %lld, found %lld", test, expected, actual);
        }
    }

    if (!ans.seekEof()) {
        quitf(_fail, "jury output contains extra data after %d answers", tests);
    }
    if (!ouf.seekEof()) {
        quitf(_wa, "contestant output contains extra data after %d answers", tests);
    }
    quitf(_ok, "%d answers match", tests);
}
