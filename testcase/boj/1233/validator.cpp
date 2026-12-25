#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(2, 20, "S1");
    inf.readSpace();
    inf.readInt(2, 20, "S2");
    inf.readSpace();
    inf.readInt(2, 40, "S3");
    inf.readEoln();
    inf.readEof();
}
