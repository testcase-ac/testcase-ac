#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int n = 1;
    if (mode == 0) {
        n = rnd.next(1, 2);
    } else if (mode == 5) {
        n = rnd.next(16, 40);
    } else {
        n = rnd.next(3, 15);
    }

    println(n);
    if (mode == 1) {
        for (int i = 0; i < n; ++i) {
            int students = rnd.next(2, 100);
            int apples = rnd.next(1, students - 1);
            println(students, apples);
        }
    } else if (mode == 2) {
        for (int i = 0; i < n; ++i) {
            int students = rnd.next(1, 100);
            int maxK = 100 / students;
            int apples = students * rnd.next(1, maxK);
            println(students, apples);
        }
    } else if (mode == 3) {
        vector<int> edges = {1, 2, 3, 50, 99, 100};
        for (int i = 0; i < n; ++i) {
            int students = rnd.any(edges);
            int apples = rnd.any(edges);
            println(students, apples);
        }
    } else if (mode == 4) {
        int lo = rnd.next(1, 100);
        int hi = rnd.next(1, 100);
        if (lo > hi) swap(lo, hi);
        for (int i = 0; i < n; ++i) {
            println(rnd.next(lo, hi), rnd.next(lo, hi));
        }
    } else {
        for (int i = 0; i < n; ++i) {
            println(rnd.next(1, 100), rnd.next(1, 100));
        }
    }

    return 0;
}
