#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int m = 2;
    int n = 1;

    if (mode == 0) {
        m = rnd.next(2, 10);
        n = 1;
    } else if (mode == 5) {
        m = rnd.next(5, 15);
        n = rnd.next(15, 35);
    } else {
        m = rnd.next(2, 8);
        n = rnd.next(1, 15);
    }

    int len = 2 * m - 1;
    println(m, n);

    for (int day = 0; day < n; ++day) {
        int c0 = 0, c1 = 0, c2 = 0;
        if (mode == 1) {
            c0 = rnd.next(0, len);
            c1 = len - c0;
            c2 = 0;
        } else if (mode == 2) {
            int kind = rnd.next(0, 3);
            if (kind == 0) c0 = len;
            else if (kind == 1) c1 = len;
            else if (kind == 2) c2 = len;
            else {
                int p = rnd.next(0, len);
                int q = rnd.next(0, len);
                if (p > q) swap(p, q);
                c0 = p;
                c1 = q - p;
                c2 = len - q;
            }
        } else if (mode == 3) {
            int corner = m - 1;
            int p = clamp(corner + rnd.next(-1, 1), 0, len);
            int q = clamp(p + rnd.next(0, 2), p, len);
            c0 = p;
            c1 = q - p;
            c2 = len - q;
        } else {
            int p = rnd.next(0, len);
            int q = rnd.next(0, len);
            if (p > q) swap(p, q);
            c0 = p;
            c1 = q - p;
            c2 = len - q;
        }
        println(c0, c1, c2);
    }

    return 0;
}
