#include "testlib.h"

#include <string>
#include <vector>

using namespace std;

bool answerFitsInt64(int q, int n, int d, const string& f1, const string& f2) {
    const unsigned long long LIMIT = 1ULL << 63;
    vector<unsigned long long> dp(d + 1, 0), ndp(d + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < n; ++i) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int di = 0; di <= d; ++di) {
            if (dp[di] == 0) continue;
            auto addSat = [&](int nxt, unsigned long long mult) {
                if (nxt > d || mult == 0) return;
                unsigned __int128 val = (unsigned __int128)ndp[nxt] + (unsigned __int128)dp[di] * mult;
                ndp[nxt] = val >= LIMIT ? LIMIT : (unsigned long long)val;
            };
            if (f1[i] == f2[i]) {
                addSat(di, 1);
                addSat(di + 2, q - 1);
            } else {
                addSat(di + 1, 2);
                addSat(di + 2, q - 2);
            }
        }
        dp.swap(ndp);
    }
    return dp[d] < LIMIT;
}

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int q = inf.readInt(2, 10, "q");
    inf.readSpace();
    int n = inf.readInt(1, 100, "n");
    inf.readSpace();
    int d = inf.readInt(1, 2 * n, "D");
    inf.readEoln();

    string alphabet;
    for (int digit = 0; digit < q; ++digit) {
        alphabet += char('0' + digit);
    }
    string pattern = "[" + alphabet + "]{" + to_string(n) + "," + to_string(n) + "}";

    string f1 = inf.readToken(pattern, "f1");
    inf.readEoln();
    string f2 = inf.readToken(pattern, "f2");
    inf.readEoln();
    inf.readEof();

    ensuref(answerFitsInt64(q, n, d, f1, f2), "answer must be less than 2^63");
}
