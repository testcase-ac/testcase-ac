#include "testlib.h"
#include <algorithm>
#include <vector>

using namespace std;

int n;

struct Answer {
    long long score;
};

Answer readAns(InStream& stream) {
    vector<int> perm(n);
    vector<int> seen(n + 1, 0);

    for (int i = 0; i < n; ++i) {
        perm[i] = stream.readInt(1, n, format("S[%d]", i + 1).c_str());
        if (seen[perm[i]]) {
            stream.quitf(_wa, "value %d appears more than once in permutation (at index %d)",
                         perm[i], i + 1);
        }
        seen[perm[i]] = 1;
    }

    long long maxPossible = 1LL * n * (n + 1) / 2;
    long long claimed = stream.readLong(1LL, maxPossible, "max score");

    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after max score");
    }

    long long prev2 = 0;
    long long prev1 = 0;
    for (int i = 0; i < n; ++i) {
        long long cur = max(prev1, prev2 + perm[i]);
        prev2 = prev1;
        prev1 = cur;
    }
    long long actual = prev1;

    if (claimed != actual) {
        stream.quitf(_wa, "claimed max score %lld does not match actual max score %lld for permutation",
                     claimed, actual);
    }

    return {actual};
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt(1, 200000, "N");

    Answer jury = readAns(ans);
    Answer part = readAns(ouf);

    if (part.score > jury.score) {
        quitf(_wa, "not optimal: jury=%lld participant=%lld", jury.score, part.score);
    }
    if (part.score < jury.score) {
        quitf(_fail, "participant found better permutation: jury=%lld participant=%lld",
              jury.score, part.score);
    }

    quitf(_ok, "valid optimal permutation with max score %lld", part.score);
}
