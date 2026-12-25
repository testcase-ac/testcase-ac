#include "testlib.h"

#include <cmath>
#include <limits>

using namespace std;

const int MIN_N = 1;
const int MAX_N = 100000;
const long long MIN_SUM = -100;
const long long MAX_SUM = 100;
const double TOLERANCE = 1e-3;

float absFloat(float x) {
    return x < 0 ? -x : x;
}

bool isEqual(double a, double b) {
    return absFloat(static_cast<float>(a - b)) < TOLERANCE;
}

struct EvalResult {
    int n;
    long long total;
    double approxX;
};

EvalResult validate(InStream& stream) {
    int n = stream.readInt(MIN_N, MAX_N, "N");

    long long total = 0;
    double approxX = 0.0;
    for (int i = 0; i < n; ++i) {
        int a = stream.readInt(
            numeric_limits<int>::min(),
            numeric_limits<int>::max(),
            format("a[%d]", i + 1));
        total += a;
        approxX += a / 100.0;
    }

    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after %d integers", n);
    }

    if (total < MIN_SUM || total > MAX_SUM) {
        stream.quitf(_wa, "sum %lld is out of range [%lld, %lld]", total, MIN_SUM, MAX_SUM);
    }

    if (n < 2) {
        stream.quitf(_wa, "N=%d does not satisfy 2 <= N <= %d", n, MAX_N);
    }

    double approxAcos = acos(approxX);
    double exactAcos = acos(total / 100.0);
    if (isEqual(approxAcos, exactAcos)) {
        stream.quitf(
            _wa,
            "acos error is below %.3f: acos(%.12f)=%.12f vs acos(%.12f)=%.12f",
            TOLERANCE,
            approxX,
            approxAcos,
            total / 100.0,
            exactAcos);
    }

    return {n, total, approxX};
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    validate(ans);
    EvalResult participant = validate(ouf);

    quitf(
        _ok,
        "valid counterexample (N=%d, sum=%lld, approx=%.12f)",
        participant.n,
        participant.total,
        participant.approxX);
}
