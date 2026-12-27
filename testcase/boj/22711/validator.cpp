#include "testlib.h"
#include <climits>
#include <vector>

bool fitsInt64(int n) {
    long long d = 2LL * n;
    long long a0 = 0;
    while ((a0 + 1) * (a0 + 1) <= d) ++a0;
    if (a0 * a0 == d) return true;
    long long m = 0, c = 1, a = a0;
    long long p0 = 1, p1 = a0;
    long long q0 = 0, q1 = 1;
    while ((__int128)p1 * p1 - (__int128)d * q1 * q1 != 1) {
        m = c * a - m;
        c = (d - m * m) / c;
        a = (a0 + m) / c;
        if (p1 > (LLONG_MAX - p0) / a) return false;
        long long p2 = a * p1 + p0;
        long long q2 = a * q1 + q0;
        p0 = p1; p1 = p2;
        q0 = q1; q1 = q2;
    }
    return true;
}

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    std::vector<int> cache(10001, -1);
    int caseCount = 0;
    while (true) {
        int n = inf.readInt(0, 10000, "n");
        inf.readEoln();

        if (n == 0) {
            break;
        }

        ++caseCount;
        ensuref(caseCount <= 100000, "too many test cases: %d", caseCount);
        if (cache[n] == -1) cache[n] = fitsInt64(n) ? 1 : 0;
        ensuref(cache[n] == 1, "Pell solution for n=%d does not fit in 64-bit signed integer", n);
    }

    inf.readEof();
}
