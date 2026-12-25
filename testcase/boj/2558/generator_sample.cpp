#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    vector<int> edgeValues = {1, 2, 8, 9};
    int mode = rnd.next(0, 3);
    int a, b;

    if (mode == 0) {
        a = rnd.any(edgeValues);
        b = rnd.any(edgeValues);
    } else if (mode == 1) {
        a = rnd.next(1, 9);
        b = a;
    } else if (mode == 2) {
        a = rnd.next(1, 9);
        b = rnd.next(10 - a, 9);
    } else {
        a = rnd.next(1, 9);
        b = rnd.next(1, 9);
    }

    println(a);
    println(b);
    return 0;
}
