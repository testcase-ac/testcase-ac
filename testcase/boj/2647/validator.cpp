#include "testlib.h"
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: enforce 2n >= 2 (n >= 1) because n = 0 produces an empty instance and empty string
    int two_n = inf.readInt(2, 100, "2n");
    ensuref(two_n % 2 == 0, "2n must be even, got %d", two_n);
    inf.readEoln();

    string s = inf.readToken("[01]{2,100}", "s");
    inf.readEoln();
    inf.readEof();

    ensuref((int)s.size() == two_n,
            "string length %d does not match 2n=%d", (int)s.size(), two_n);

    int zeros = 0;
    for (char c : s) {
        if (c == '0') {
            ++zeros;
        }
    }
    ensuref(zeros * 2 == two_n,
            "expected %d zeros and %d ones, got %d zeros and %d ones",
            two_n / 2, two_n / 2, zeros, two_n - zeros);

    return 0;
}
