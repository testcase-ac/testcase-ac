#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: The statement guarantees P <= B for track events and B <= P for field events,
    // but omits explicit lower bounds for track records and upper bounds for field records.
    // Allow non-negative track times (P >= 0) and cap field records at 100000 so total scores
    // stay safely within 32-bit signed integers.
    constexpr int kMinP[7] = {0, 75, 2, 0, 210, 4, 0};
    constexpr int kMaxP[7] = {26, 100000, 100000, 42, 100000, 100000, 254};

    int t = inf.readInt(1, 1000, "T");
    inf.readEoln();

    for (int tc = 1; tc <= t; ++tc) {
        setTestCase(tc);
        for (int i = 0; i < 7; ++i) {
            if (i > 0) {
                inf.readSpace();
            }
            inf.readInt(kMinP[i], kMaxP[i], "P_i");
        }
        inf.readEoln();
    }

    inf.readEof();
}
