#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 2000, "N");
    inf.readEoln();
    inf.readInts(n, 1, 2000, "A");
    inf.readEoln();
    inf.readInts(n, 1, 2000, "B");
    inf.readEoln();
    inf.readEof();
}
