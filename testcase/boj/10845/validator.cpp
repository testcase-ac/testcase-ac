#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 10000, "N");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        string cmd = inf.readToken("push|pop|size|empty|front|back", "cmd");
        if (cmd == "push") {
            inf.readSpace();
            inf.readInt(1, 100000, "X");
        }
        inf.readEoln();
    }

    inf.readEof();
}
