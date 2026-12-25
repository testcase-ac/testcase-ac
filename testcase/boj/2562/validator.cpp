#include "testlib.h"
#include <set>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    set<int> seen;
    for (int i = 1; i <= 9; ++i) {
        int a = inf.readInt(1, 99, "a_i");
        inf.readEoln();
        ensuref(seen.insert(a).second, "duplicate value %d at index %d", a, i);
    }

    inf.readEof();
}
