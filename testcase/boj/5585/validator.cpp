#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(1, 999, "price");
    inf.readEoln();
    inf.readEof();
}
