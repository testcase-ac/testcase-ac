#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 8, "N");
    inf.readEoln();
    inf.readInts(n, -100, 100, "A");
    inf.readEoln();
    inf.readEof();
}
