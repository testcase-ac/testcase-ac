#include "testlib.h"
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n, k;
    vector<pair<int, int>> students;

    if (mode == 0) {
        n = rnd.next(1, 15);
        k = rnd.next(1, 5);
        for (int i = 0; i < n; ++i) {
            students.emplace_back(rnd.next(0, 1), rnd.next(1, 6));
        }
    } else if (mode == 1) {
        n = rnd.next(2, 25);
        k = rnd.next(1, 6);
        for (int i = 0; i < n; ++i) {
            students.emplace_back(rnd.next(0, 1), rnd.next(1, 2));
        }
    } else if (mode == 2) {
        n = rnd.next(2, 30);
        k = rnd.next(1, 8);
        int sub = rnd.next(0, 1);
        int fixedGender = rnd.next(0, 1);
        for (int i = 0; i < n; ++i) {
            int s = (sub == 0) ? rnd.next(0, 1) : fixedGender;
            int y = (sub == 0) ? rnd.next(3, 6) : rnd.next(1, 6);
            students.emplace_back(s, y);
        }
    } else if (mode == 3) {
        n = rnd.next(1, 30);
        k = rnd.any(vector<int>{1, 2, 3, 10, 50, 999, 1000});
        for (int i = 0; i < n; ++i) {
            students.emplace_back(rnd.next(0, 1), rnd.next(1, 6));
        }
    } else {
        k = rnd.next(2, 6);
        for (int s = 0; s <= 1; ++s) {
            for (int y = 1; y <= 6; ++y) {
                students.emplace_back(s, y);
            }
        }
        int extra = rnd.next(0, 28);
        for (int i = 0; i < extra; ++i) {
            students.emplace_back(rnd.next(0, 1), rnd.next(1, 6));
        }
        shuffle(students.begin(), students.end());
        n = (int)students.size();
    }

    println(n, k);
    for (auto [s, y] : students) {
        println(s, y);
    }

    return 0;
}
