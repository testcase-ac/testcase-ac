#include "testlib.h"
#include <utility>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 9);
    int a, b;
    if (mode < 7) {
        a = rnd.next(1, 9);
        b = rnd.next(1, 9);
    } else if (mode < 9) {
        a = rnd.next(1, 9);
        b = a;
    } else {
        a = rnd.next(0, 1) ? 1 : 9;
        b = rnd.next(1, 9);
        if (rnd.next(0, 1)) swap(a, b);
    }

    println(a, b);
    return 0;
}
