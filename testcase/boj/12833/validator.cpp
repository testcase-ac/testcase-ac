#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(1, 1000000000, "A");
    inf.readSpace();
    inf.readInt(1, 1000000000, "B");
    inf.readSpace();
    inf.readInt(1, 1000000000, "C");
    inf.readEoln();

    inf.readEof();
}
