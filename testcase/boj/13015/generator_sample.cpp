#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n;

    if (mode == 0) {
        n = rnd.next(2, 10);
    } else if (mode == 1) {
        n = rnd.next(11, 40);
    } else if (mode == 2) {
        n = rnd.next(41, 100);
    } else if (mode == 3) {
        n = rnd.any(vector<int>{2, 3, 4, 5, 6, 10, 50, 99, 100});
    } else {
        n = 2 + rnd.wnext(99, rnd.any(vector<int>{-3, 0, 3}));
    }

    println(n);
    return 0;
}
