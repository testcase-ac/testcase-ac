#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int a, b, c, n;

    if (mode == 0) {
        // Uniform random A < B < C and N
        vector<int> vals(50);
        for (int i = 0; i < 50; ++i) vals[i] = i + 1;
        shuffle(vals.begin(), vals.end());
        vals.resize(3);
        sort(vals.begin(), vals.end());
        a = vals[0];
        b = vals[1];
        c = vals[2];
        n = rnd.next(1, 300);
    } else if (mode == 1) {
        // Guaranteed reachable, often needing non-greedy combination
        a = rnd.next(2, 20);
        b = rnd.next(a + 1, min(49, a + 20));
        c = rnd.next(b + 1, min(50, b + 20));
        vector<int> dp(301, 0);
        dp[0] = 1;
        for (int s = 1; s <= 300; ++s) {
            if (s >= a && dp[s - a]) dp[s] = 1;
            if (s >= b && dp[s - b]) dp[s] = 1;
            if (s >= c && dp[s - c]) dp[s] = 1;
        }
        vector<int> good;
        for (int s = 1; s <= 300; ++s) {
            if (dp[s]) good.push_back(s);
        }
        n = rnd.any(good);
    } else if (mode == 2) {
        // Hard unreachable case (pick unreachable N, often largest unreachable)
        a = rnd.next(2, 30);
        b = rnd.next(a + 1, 49);
        c = rnd.next(b + 1, 50);
        vector<int> dp(301, 0);
        dp[0] = 1;
        for (int s = 1; s <= 300; ++s) {
            if (s >= a && dp[s - a]) dp[s] = 1;
            if (s >= b && dp[s - b]) dp[s] = 1;
            if (s >= c && dp[s - c]) dp[s] = 1;
        }
        vector<int> bad;
        for (int s = 1; s <= 300; ++s) {
            if (!dp[s]) bad.push_back(s);
        }
        if (bad.empty()) {
            n = rnd.next(1, 300);
        } else if (rnd.next(0, 1)) {
            n = bad.back();
        } else {
            n = rnd.any(bad);
        }
    } else if (mode == 3) {
        // Multiples of a common divisor g >= 2 (includes Subtask 3)
        int g = rnd.next(2, 12);
        int lim = 50 / g;
        if (lim < 3) {
            g = 2;
            lim = 25;
        }
        vector<int> muls(lim);
        for (int i = 0; i < lim; ++i) muls[i] = (i + 1) * g;
        if (rnd.next(0, 1)) {
            // Subtask 3: B, C are multiples of A
            a = g;
            vector<int> rest(muls.begin() + 1, muls.end());
            shuffle(rest.begin(), rest.end());
            b = min(rest[0], rest[1]);
            c = max(rest[0], rest[1]);
        } else {
            shuffle(muls.begin(), muls.end());
            muls.resize(3);
            sort(muls.begin(), muls.end());
            a = muls[0];
            b = muls[1];
            c = muls[2];
        }
        n = rnd.next(1, 300);
    } else if (mode == 4) {
        // Subtask 2: A = 1
        a = 1;
        b = rnd.next(2, 49);
        c = rnd.next(b + 1, 50);
        n = rnd.next(1, 300);
    } else {
        // Small N or boundary values
        a = rnd.next(1, 48);
        b = rnd.next(a + 1, 49);
        c = rnd.next(b + 1, 50);
        int choice = rnd.next(0, 3);
        if (choice == 0) n = 1;
        else if (choice == 1) n = 300;
        else if (choice == 2) n = rnd.next(1, min(300, c));
        else n = rnd.next(250, 300);
    }

    println(a, b, c, n);
    return 0;
}
