#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n;
    vector<int> scores;

    if (mode == 0) {
        // Subtask 1: N = 2
        n = 2;
        scores = {rnd.next(0, 1000), rnd.next(0, 1000)};
    } else if (mode == 1) {
        // Subtask 2: sorted ascending (or descending)
        n = rnd.next(2, 15);
        int lo = rnd.next(0, 800);
        int hi = rnd.next(lo, 1000);
        scores.resize(n);
        for (int i = 0; i < n; ++i) scores[i] = rnd.next(lo, hi);
        sort(scores.begin(), scores.end());
        if (rnd.next(0, 2) == 0) reverse(scores.begin(), scores.end());
    } else if (mode == 2) {
        // All equal scores (answer = 0)
        n = rnd.next(2, 12);
        int val = rnd.next(0, 2) == 0 ? (rnd.next(0, 1) ? 0 : 1000) : rnd.next(0, 1000);
        scores.assign(n, val);
    } else {
        // General random with occasional boundary values 0 and 1000
        n = rnd.next(3, 20);
        int lo = rnd.next(0, 500);
        int hi = rnd.next(lo, 1000);
        scores.resize(n);
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 7) == 0) {
                scores[i] = rnd.next(0, 1) ? 0 : 1000;
            } else {
                scores[i] = rnd.next(lo, hi);
            }
        }
    }

    println(n);
    println(scores);
    return 0;
}
