#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 1000, "N");
    inf.readSpace();
    int k = inf.readInt(2, 1000, "K");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        inf.readInt(0, 1, "S");
        inf.readSpace();
        inf.readInt(1, 6, "Y");
        inf.readEoln();
    }

    inf.readEof();
}
