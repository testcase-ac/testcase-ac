#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 100, "N");
    inf.readEoln();

    for (int i = 1; i <= n; ++i) {
        inf.readInt(1, 100, "students");
        inf.readSpace();
        inf.readInt(1, 100, "apples");
        inf.readEoln();
    }

    inf.readEof();
}
