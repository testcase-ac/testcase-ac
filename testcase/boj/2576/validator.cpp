#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    for (int i = 1; i <= 7; ++i) {
        inf.readInt(1, 99, "a_i");
        inf.readEoln();
    }

    inf.readEof();
}
