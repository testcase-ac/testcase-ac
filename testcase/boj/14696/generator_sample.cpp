#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

static void printCard(vector<int>& v) {
    int order = rnd.next(0, 3);
    if (order == 0) {
        sort(v.begin(), v.end());
    } else if (order == 1) {
        sort(v.rbegin(), v.rend());
    } else {
        shuffle(v.begin(), v.end());
    }
    printf("%d", static_cast<int>(v.size()));
    for (int x : v) {
        printf(" %d", x);
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int n = rnd.next(1, 8);
    println(n);

    for (int r = 0; r < n; ++r) {
        int mode = rnd.next(0, 5);
        vector<int> a, b;

        if (mode == 0) {
            // Pure random shapes
            int maxShape = rnd.next(1, 4);
            int minShape = rnd.next(1, maxShape);
            int ka = rnd.next(1, 10);
            int kb = rnd.next(1, 10);
            for (int i = 0; i < ka; ++i) a.push_back(rnd.next(minShape, maxShape));
            for (int i = 0; i < kb; ++i) b.push_back(rnd.next(minShape, maxShape));
        } else if (mode == 1) {
            // Exact draw (same multiset, independent ordering)
            int k = rnd.next(1, 10);
            for (int i = 0; i < k; ++i) {
                int s = rnd.next(1, 4);
                a.push_back(s);
                b.push_back(s);
            }
        } else if (mode == 2) {
            // Tie on all shapes > decider, differ on decider, random lower shapes
            int decider = rnd.next(1, 4);
            for (int s = 4; s > decider; --s) {
                int cnt = rnd.next(0, 3);
                for (int i = 0; i < cnt; ++i) {
                    a.push_back(s);
                    b.push_back(s);
                }
            }
            int ca = rnd.next(0, 3);
            int cb = rnd.next(0, 3);
            if (ca == cb) cb = (cb + 1) % 4;
            for (int i = 0; i < ca; ++i) a.push_back(decider);
            for (int i = 0; i < cb; ++i) b.push_back(decider);
            for (int s = decider - 1; s >= 1; --s) {
                int la = rnd.next(0, 3);
                int lb = rnd.next(0, 3);
                for (int i = 0; i < la; ++i) a.push_back(s);
                for (int i = 0; i < lb; ++i) b.push_back(s);
            }
            if (a.empty()) a.push_back(rnd.next(1, max(1, decider - 1)));
            if (b.empty()) b.push_back(rnd.next(1, max(1, decider - 1)));
        } else if (mode == 3) {
            // Length/sum trap: one higher shape vs many lower shapes
            int hi = rnd.next(2, 4);
            a.push_back(hi);
            int kb = rnd.next(4, 12);
            for (int i = 0; i < kb; ++i) b.push_back(rnd.next(1, hi - 1));
            if (rnd.next(0, 1)) swap(a, b);
        } else if (mode == 4) {
            // Single picture each (Subtask 2 shape)
            a.push_back(rnd.next(1, 4));
            b.push_back(rnd.next(1, 4));
        } else {
            // Stars only (Subtask 3 shape)
            int ka = rnd.next(1, 10);
            int kb = rnd.next(1, 10);
            a.assign(ka, 4);
            b.assign(kb, 4);
        }

        printCard(a);
        printCard(b);
    }

    return 0;
}
