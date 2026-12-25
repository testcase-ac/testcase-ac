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
        k = rnd.next(2, 5);
        for (int i = 0; i < n; ++i) {
            students.emplace_back(rnd.next(0, 1), rnd.next(1, 6));
        }
    } else if (mode == 1) {
        k = rnd.next(2, 6);
        int buckets = rnd.next(1, 3);
        vector<pair<int, int>> chosen;
        for (int i = 0; i < buckets; ++i) {
            chosen.emplace_back(rnd.next(0, 1), rnd.next(1, 6));
        }
        for (auto p : chosen) {
            int mult = rnd.next(1, 2);
            int delta = rnd.next(-1, 1);
            int cnt = mult * k + delta;
            if (cnt < 1) cnt = 1;
            for (int j = 0; j < cnt && (int)students.size() < 40; ++j) {
                students.push_back(p);
            }
        }
        shuffle(students.begin(), students.end());
        n = (int)students.size();
    } else if (mode == 2) {
        int sub = rnd.next(0, 2);
        n = rnd.next(1, 25);
        k = rnd.next(2, 8);
        int fixedGender = rnd.next(0, 1);
        int fixedGrade = rnd.next(1, 6);
        for (int i = 0; i < n; ++i) {
            if (sub == 0) {
                students.emplace_back(1, 1);
            } else if (sub == 1) {
                students.emplace_back(rnd.next(0, 1), fixedGrade);
            } else {
                students.emplace_back(fixedGender, rnd.next(1, 6));
            }
        }
    } else if (mode == 3) {
        n = rnd.next(1, 30);
        if (rnd.next(0, 1) == 0) {
            k = 2;
        } else {
            k = rnd.any(vector<int>{3, 10, 50, 100, 999, 1000});
        }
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
