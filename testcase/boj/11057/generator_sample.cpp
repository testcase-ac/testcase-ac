#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 9);
    int n;
    if (mode < 4) {
        n = rnd.next(1, 20);
    } else if (mode < 7) {
        n = rnd.next(21, 200);
    } else {
        n = rnd.next(201, 1000);
    }

    println(n);
    return 0;
}
