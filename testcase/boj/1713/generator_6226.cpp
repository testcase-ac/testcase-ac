#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <vector>

using namespace std;

// Pick P distinct student IDs in [1, 100], mixing compact 1..P labels and boundary IDs 1/100.
static vector<int> pickPool(int P, bool forceBoundaries) {
    if (forceBoundaries && P >= 2) {
        vector<int> pool;
        pool.reserve(P);
        pool.push_back(1);
        pool.push_back(100);
        vector<int> mid(98);
        iota(mid.begin(), mid.end(), 2);
        shuffle(mid.begin(), mid.end());
        for (int i = 0; i < P - 2; ++i) pool.push_back(mid[i]);
        shuffle(pool.begin(), pool.end());
        return pool;
    }
    if (rnd.next(3) == 0) {
        vector<int> pool(P);
        iota(pool.begin(), pool.end(), 1);
        shuffle(pool.begin(), pool.end());
        return pool;
    }
    vector<int> allStu(100);
    iota(allStu.begin(), allStu.end(), 1);
    shuffle(allStu.begin(), allStu.end());
    allStu.resize(P);
    return allStu;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(100);
    int N = 2;
    vector<int> recs;

    if (mode < 30) {
        // Mode 0 (compact): Pre-fill duplicate recommendations + tie-break eviction.
        // Targets bugs that overwrite posted_time on re-recommendation (including while
        // frames < N) or break eviction ties by ID / newest-first instead of oldest-first.
        N = rnd.next(3, 6);
        int P = rnd.next(N + 1, min(N + 5, 12));
        vector<int> pool = pickPool(P, rnd.next(3) == 0);

        int k = rnd.next(2, N - 1);
        vector<int> cnt(N, 0);
        for (int i = 0; i < k; ++i) {
            recs.push_back(pool[i]);
            cnt[i]++;
        }
        // Re-recommend pool[0] (and optionally other early students) while frames < N.
        int preRepeats = rnd.next(1, 3);
        for (int r = 0; r < preRepeats; ++r) {
            int idx = (r == 0) ? 0 : rnd.next(0, k - 2);
            recs.push_back(pool[idx]);
            cnt[idx]++;
        }
        for (int i = k; i < N; ++i) {
            recs.push_back(pool[i]);
            cnt[i]++;
        }
        // Equalize counts across all N framed students so they tie at eviction.
        int targetCnt = *max_element(cnt.begin(), cnt.end()) + rnd.next(0, 1);
        vector<int> topups;
        for (int i = 0; i < N; ++i) {
            for (int c = cnt[i]; c < targetCnt; ++c) topups.push_back(pool[i]);
        }
        shuffle(topups.begin(), topups.end());
        recs.insert(recs.end(), topups.begin(), topups.end());

        // Trigger eviction with a fresh student, plus optional small follow-up churn.
        recs.push_back(pool[N]);
        int tail = (rnd.next(2) == 0) ? rnd.next(0, 3) : rnd.next(1, 10);
        for (int i = 0; i < tail; ++i) recs.push_back(rnd.any(pool));
    } else if (mode < 60) {
        // Mode 1 (compact): Balanced uniform churn with guaranteed evictions and re-entries.
        // Targets tie-breaking, count reset on eviction, timestamp updates, and output sorting.
        N = rnd.next(2, 8);
        int P = rnd.next(N + 1, min(N + 7, 18));
        int R = rnd.next(P + 2, 45);
        vector<int> pool = pickPool(P, rnd.next(3) == 0);

        for (int i = 0; i <= N; ++i) recs.push_back(pool[i]);
        while (static_cast<int>(recs.size()) < R) recs.push_back(rnd.any(pool));
        shuffle(recs.begin(), recs.end());
    } else if (mode < 85) {
        // Mode 2 (compact-to-medium): Weighted heavy-hitter churn across full N in [2, 20].
        // Preserves weighted churn while guaranteeing P > N so evictions occur even at N = 20.
        N = rnd.next(2, 20);
        int P = rnd.next(N + 1, min(100, N + rnd.next(1, 15)));
        int R = rnd.next(P + 2, min(80, P + 30));
        vector<int> pool = pickPool(P, rnd.next(3) == 0);

        int H = rnd.next(1, N - 1);
        vector<int> wpool;
        for (int i = 0; i < P; ++i) {
            int w = (i < H) ? rnd.next(3, 6) : rnd.next(1, 2);
            for (int k = 0; k < w; ++k) wpool.push_back(pool[i]);
        }
        for (int i = 0; i <= N; ++i) recs.push_back(pool[i]);
        while (static_cast<int>(recs.size()) < R) recs.push_back(rnd.any(wpool));
        shuffle(recs.begin(), recs.end());
    } else {
        // Mode 3 (compact): Evict-then-reenter waves.
        // Evicts a student with count >= 2, re-recommends them, then forces another eviction
        // to catch solutions that forget to reset rec_count to 0 upon eviction.
        N = rnd.next(2, 5);
        int P = N + rnd.next(2, 3);
        vector<int> pool = pickPool(P, rnd.next(3) == 0);
        int victimCnt = rnd.next(2, 4);

        // Wave 1: pool[0] (oldest) and pool[1] reach victimCnt; pool[2..N-1] reach victimCnt + 2.
        for (int i = 0; i < N; ++i) recs.push_back(pool[i]);
        vector<int> boost;
        for (int i = 0; i < 2; ++i) {
            for (int c = 1; c < victimCnt; ++c) boost.push_back(pool[i]);
        }
        for (int i = 2; i < N; ++i) {
            for (int c = 1; c < victimCnt + 2; ++c) boost.push_back(pool[i]);
        }
        shuffle(boost.begin(), boost.end());
        recs.insert(recs.end(), boost.begin(), boost.end());

        // Wave 2: pool[N] evicts pool[0] (oldest among victimCnt ties), then reaches victimCnt.
        for (int c = 0; c < victimCnt; ++c) recs.push_back(pool[N]);

        // Wave 3: pool[0] returns (evicting pool[1]), starting at count 1 (not victimCnt + 1).
        // Then pool[N + 1] arrives: correct evicts pool[0] (1 < victimCnt),
        // whereas forgetting count reset evicts pool[N] (victimCnt < victimCnt + 1).
        recs.push_back(pool[0]);
        recs.push_back(pool[N + 1]);
        int tail = rnd.next(0, 6);
        for (int i = 0; i < tail; ++i) recs.push_back(rnd.any(pool));
    }

    println(N);
    println(static_cast<int>(recs.size()));
    println(recs);

    return 0;
}
