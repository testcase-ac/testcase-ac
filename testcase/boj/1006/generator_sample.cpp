#include "testlib.h"

#include <algorithm>
#include <vector>
using namespace std;

struct CaseData {
    int n;
    int w;
    vector<int> outer;
    vector<int> inner;
};

int nearHalf(int w, int delta) {
    int base = max(1, w / 2);
    return min(w, max(1, base + delta));
}

int pairFriendlyValue(int w) {
    return rnd.next(1, max(1, w / 2));
}

int pairBlockingValue(int w) {
    if (w == 1) return 1;
    return rnd.next(w / 2 + 1, w);
}

CaseData makeCase(int mode) {
    CaseData tc;
    tc.n = rnd.next(1, 14);
    if (mode == 5) tc.n = rnd.next(18, 60);
    tc.w = rnd.next(1, 10000);
    tc.outer.assign(tc.n, 1);
    tc.inner.assign(tc.n, 1);

    if (mode == 0) {
        for (int i = 0; i < tc.n; ++i) {
            tc.outer[i] = rnd.next(1, tc.w);
            tc.inner[i] = rnd.next(1, tc.w);
        }
    } else if (mode == 1) {
        for (int i = 0; i < tc.n; ++i) {
            tc.outer[i] = pairFriendlyValue(tc.w);
            tc.inner[i] = pairFriendlyValue(tc.w);
        }
    } else if (mode == 2) {
        for (int i = 0; i < tc.n; ++i) {
            tc.outer[i] = pairBlockingValue(tc.w);
            tc.inner[i] = pairBlockingValue(tc.w);
        }
    } else if (mode == 3) {
        for (int i = 0; i < tc.n; ++i) {
            int delta = rnd.next(-2, 2);
            tc.outer[i] = nearHalf(tc.w, delta);
            tc.inner[i] = nearHalf(tc.w, -delta);
            if (rnd.next(0, 3) == 0) swap(tc.outer[i], tc.inner[i]);
        }
    } else if (mode == 4) {
        for (int i = 0; i < tc.n; ++i) {
            bool even = i % 2 == 0;
            tc.outer[i] = even ? pairFriendlyValue(tc.w) : pairBlockingValue(tc.w);
            tc.inner[i] = even ? pairBlockingValue(tc.w) : pairFriendlyValue(tc.w);
        }
    } else if (mode == 5) {
        int low = rnd.next(1, max(1, tc.w / 3));
        int high = rnd.next(max(1, tc.w * 2 / 3), tc.w);
        for (int i = 0; i < tc.n; ++i) {
            tc.outer[i] = (i % 3 == 0) ? high : rnd.next(1, tc.w);
            tc.inner[i] = (i % 3 == 1) ? high : rnd.next(low, tc.w);
        }
    } else {
        // Wraparound combined with horizontal (col 1, col 2) pairs that force
        // wraparound DP states to jump across columns 1-2 to index 0.
        tc.n = rnd.next(4, 12);
        tc.w = (rnd.next(0, 1) == 0) ? rnd.next(3, 20) : rnd.next(3, 10000);
        tc.outer.assign(tc.n, 1);
        tc.inner.assign(tc.n, 1);
        int wrapType = rnd.next(0, 2); // 0: both, 1: outer only, 2: inner only
        bool wrapOuter = (wrapType == 0 || wrapType == 1);
        bool wrapInner = (wrapType == 0 || wrapType == 2);

        auto makePair = [&](int& lowOut, int& highOut) {
            int maxLow = max(1, (tc.w - 1) / 2);
            lowOut = rnd.next(1, maxLow);
            highOut = rnd.next(tc.w / 2 + 1, tc.w - lowOut);
        };

        auto fillRow = [&](vector<int>& row, bool wrap) {
            for (int i = 1; i + 1 < tc.n - 1; i += 2) {
                makePair(row[i], row[i + 1]);
            }
            if ((tc.n - 2) % 2 == 1) {
                row[tc.n - 2] = (rnd.next(0, 1) == 0)
                    ? pairBlockingValue(tc.w)
                    : rnd.next(1, tc.w);
            }
            if (wrap) {
                makePair(row[0], row[tc.n - 1]);
            } else {
                int minBlock0 = min(tc.w, max(tc.w / 2 + 1, tc.w - row[1] + 1));
                int minBlockEnd = min(tc.w, max(tc.w / 2 + 1, tc.w - row[tc.n - 2] + 1));
                row[0] = rnd.next(minBlock0, tc.w);
                row[tc.n - 1] = rnd.next(minBlockEnd, tc.w);
            }
        };

        fillRow(tc.outer, wrapOuter);
        fillRow(tc.inner, wrapInner);
    }

    if (tc.n > 1 && mode != 0 && mode != 6) {
        if (rnd.next(0, 1) == 0) {
            tc.outer[0] = pairFriendlyValue(tc.w);
            tc.outer[tc.n - 1] = pairFriendlyValue(tc.w);
        } else {
            tc.outer[0] = pairBlockingValue(tc.w);
            tc.outer[tc.n - 1] = pairBlockingValue(tc.w);
        }
        if (rnd.next(0, 1) == 0) {
            tc.inner[0] = pairFriendlyValue(tc.w);
            tc.inner[tc.n - 1] = pairFriendlyValue(tc.w);
        } else {
            tc.inner[0] = pairBlockingValue(tc.w);
            tc.inner[tc.n - 1] = pairBlockingValue(tc.w);
        }
    }

    return tc;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int t = rnd.next(1, 8);
    vector<CaseData> cases;
    for (int i = 0; i < t; ++i) {
        cases.push_back(makeCase(rnd.next(0, 6)));
    }

    println(t);
    for (const CaseData& tc : cases) {
        println(tc.n, tc.w);
        println(tc.outer);
        println(tc.inner);
    }

    return 0;
}
