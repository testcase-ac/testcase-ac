#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(1, 999999, "A");
    inf.readEoln();
    inf.readInt(1, 999999, "B");
    inf.readEoln();
    inf.readInt(1, 999999, "C");
    inf.readEoln();

    inf.readEof();
}
