#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readInt(100, 999, "a");
    inf.readEoln();
    inf.readInt(100, 999, "b");
    inf.readEoln();

    inf.readEof();
}
