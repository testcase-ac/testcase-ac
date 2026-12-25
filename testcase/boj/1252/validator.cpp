#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readToken("[01]{1,80}", "A");
    inf.readSpace();
    inf.readToken("[01]{1,80}", "B");
    inf.readEoln();
    inf.readEof();
}
