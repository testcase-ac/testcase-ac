#include "testlib.h"
#include <algorithm>
#include <vector>

using namespace std;

static vector<int> pickLabels(int k, int m) {
    if (rnd.next(2) == 0) {
        vector<int> labels(m);
        for (int i = 0; i < m; ++i) {
            labels[i] = i + 1;
        }
        return labels;
    }

    vector<int> all(k);
    for (int i = 0; i < k; ++i) {
        all[i] = i + 1;
    }
    shuffle(all.begin(), all.end());
    all.resize(m);

    if (rnd.next(4) == 0 && find(all.begin(), all.end(), k) == all.end()) {
        all[rnd.next(m)] = k;
    }
    return all;
}

static vector<int> buildWeightedPool(const vector<int>& labels, int maxWeight) {
    vector<int> pool;
    for (int x : labels) {
        int w = rnd.next(1, maxWeight);
        for (int i = 0; i < w; ++i) {
            pool.push_back(x);
        }
    }
    return pool;
}

static int pickFromPool(const vector<int>& pool, int prev, bool avoidRepeat) {
    int x = rnd.any(pool);
    if (avoidRepeat && x == prev) {
        for (int attempt = 0; attempt < 5 && x == prev; ++attempt) {
            x = rnd.any(pool);
        }
    }
    return x;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(100);
    int n = 1;
    int k = 1;
    vector<int> seq;

    if (mode < 45) {
        // High-contention compact sequences with repeated devices.
        k = rnd.next(8, 22);
        n = rnd.next(2, min(5, k - 3));
        int m = rnd.next(n + 1, min(k, n + rnd.next(1, 2)));
        vector<int> labels = pickLabels(k, m);
        int maxWeight = (rnd.next(4) == 0) ? 1 : 4;
        vector<int> pool = buildWeightedPool(labels, maxWeight);
        bool avoidRepeat = rnd.next(3) != 0;

        seq.reserve(k);
        int prev = -1;
        for (int i = 0; i < k; ++i) {
            int x = pickFromPool(pool, prev, avoidRepeat);
            seq.push_back(x);
            prev = x;
        }
    } else if (mode < 75) {
        // Phase/bursty schedules where remaining frequency and next use diverge.
        k = rnd.next(10, 28);
        n = rnd.next(2, min(6, k - 4));
        int m = rnd.next(n + 1, min(k, n + 3));
        vector<int> labels = pickLabels(k, m);
        int numPhases = rnd.next(2, 4);
        bool avoidRepeat = rnd.next(3) != 0;

        seq.reserve(k);
        int prev = -1;
        int pos = 0;
        int baseLen = k / numPhases;
        for (int p = 0; p < numPhases && pos < k; ++p) {
            int remainingPhases = numPhases - p;
            int remainingLen = k - pos;
            int len = remainingLen;
            if (remainingPhases > 1) {
                int lo = max(1, baseLen - 2);
                int hi = min(remainingLen - (remainingPhases - 1), baseLen + 2);
                len = (lo <= hi) ? rnd.next(lo, hi) : max(1, remainingLen / remainingPhases);
            }

            vector<int> shuffled = labels;
            shuffle(shuffled.begin(), shuffled.end());
            int hotCount = rnd.next(1, min(2, m));
            vector<int> pool = labels;
            for (int i = 0; i < hotCount; ++i) {
                int extra = rnd.next(2, 5);
                for (int r = 0; r < extra; ++r) {
                    pool.push_back(shuffled[i]);
                }
            }

            for (int i = 0; i < len; ++i) {
                int x = pickFromPool(pool, prev, avoidRepeat);
                seq.push_back(x);
                prev = x;
                ++pos;
            }
        }
    } else if (mode < 85) {
        // Broad small uniform random cases (including n=1 and sparse labels).
        k = rnd.next(1, 15);
        n = rnd.next(1, min(5, k));
        int maxVal = (rnd.next(2) == 0) ? k : rnd.next(n, k);

        seq.reserve(k);
        for (int i = 0; i < k; ++i) {
            seq.push_back(rnd.next(1, maxVal));
        }
    } else {
        // Medium repeating cases within the statement bound (K <= 100).
        k = rnd.next(20, 45);
        n = rnd.next(2, min(8, k / 2));
        int m = rnd.next(n + 1, min(k, n + rnd.next(1, 4)));
        vector<int> labels = pickLabels(k, m);
        vector<int> pool = buildWeightedPool(labels, 4);
        bool avoidRepeat = rnd.next(3) != 0;

        seq.reserve(k);
        int prev = -1;
        for (int i = 0; i < k; ++i) {
            int x = pickFromPool(pool, prev, avoidRepeat);
            seq.push_back(x);
            prev = x;
        }
    }

    println(n, k);
    println(seq);
    return 0;
}
