#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 250000, "n");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        inf.readInt(1, 1000000, "w_i");
        inf.readSpace();
        inf.readInt(1, 1000000, "h_i");
        inf.readEoln();
    }

    inf.readEof();
}
