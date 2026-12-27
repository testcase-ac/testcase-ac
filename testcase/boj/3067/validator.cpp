#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, 100000, "T");
    inf.readEoln();

    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);

        int n = inf.readInt(1, 20, "N");
        inf.readEoln();

        vector<int> coins = inf.readInts(n, 1, 10000, "coin");
        inf.readEoln();

        for (int i = 1; i < n; ++i) {
            ensuref(coins[i - 1] < coins[i],
                    "coin values must be strictly increasing: coin[%d]=%d, coin[%d]=%d",
                    i, coins[i - 1], i + 1, coins[i]);
        }

        int m = inf.readInt(1, 10000, "M");
        inf.readEoln();

        const long long LIMIT = (1LL << 31) - 1;
        vector<long long> dp(m + 1, 0);
        dp[0] = 1;
        for (int coin : coins) {
            for (int w = coin; w <= m; ++w) {
                dp[w] += dp[w - coin];
                if (dp[w] > LIMIT) {
                    dp[w] = LIMIT;
                }
            }
        }
        ensuref(dp[m] < LIMIT,
                "number of ways to make %d is >= 2^31 - 1", m);
    }

    inf.readEof();
}
