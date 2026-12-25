#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int t;
    if (mode == 3) {
        t = rnd.next(1, 10);
    } else {
        t = rnd.next(1, 15);
    }

    println(t);
    const vector<int> edgeN = {
        2, 3, 4, 5, 6, 10, 100, 101, 102, 103, 104,
        1000, 1000000, 1000000000, 1999999999, 2000000000
    };

    for (int i = 0; i < t; ++i) {
        int n;
        int pick = (mode == 4) ? rnd.next(0, 3) : mode;
        if (pick == 0) {
            n = rnd.next(2, 30);
        } else if (pick == 1) {
            n = rnd.next(31, 1000);
        } else if (pick == 2) {
            n = rnd.next(1001, 2000000000);
        } else {
            if (rnd.next(0, 1) == 0) {
                n = rnd.any(edgeN);
            } else {
                int base = rnd.next(1, 20000000) * 100;
                int offset = rnd.next(-3, 3);
                n = base + offset;
                if (n < 2) n = 2;
                if (n > 2000000000) n = 2000000000;
            }
        }
        println(n);
    }

    return 0;
}
