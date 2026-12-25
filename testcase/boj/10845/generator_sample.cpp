#include "testlib.h"
#include <string>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = (rnd.next(0, 2) == 0) ? rnd.next(16, 40) : rnd.next(1, 15);

    int valMode = rnd.next(0, 2);
    auto genVal = [&]() -> int {
        if (valMode == 0) return rnd.next(1, 20);
        if (valMode == 1) {
            static const int edges[] = {1, 2, 10, 99999, 100000};
            return edges[rnd.next(0, 4)];
        }
        return rnd.next(1, 100000);
    };

    static const string queries[] = {"pop", "size", "empty", "front", "back"};

    vector<string> cmds;
    cmds.reserve(n);
    bool hasOutput = false;

    if (mode == 0) {
        // Random mixed operations with varied push probability
        double pushProb = rnd.next(0.25, 0.70);
        for (int i = 0; i < n; ++i) {
            if (rnd.next() < pushProb) {
                cmds.push_back("push " + to_string(genVal()));
            } else {
                cmds.push_back(queries[rnd.next(0, 4)]);
                hasOutput = true;
            }
        }
    } else if (mode == 1) {
        // Fill and drain waves to test wrap-around and re-emptying
        int phase = 0;
        int remain = rnd.next(1, max(1, n / 3));
        for (int i = 0; i < n; ++i) {
            if (remain == 0) {
                phase ^= 1;
                remain = rnd.next(1, max(2, n / 3));
            }
            if (phase == 0 && rnd.next(0, 3) != 0) {
                cmds.push_back("push " + to_string(genVal()));
            } else {
                int q = (phase == 1 && rnd.next(0, 1) == 0) ? 0 : rnd.next(0, 4);
                cmds.push_back(queries[q]);
                hasOutput = true;
            }
            --remain;
        }
    } else if (mode == 2) {
        // Frequent empty-queue checks with occasional single pushes
        for (int i = 0; i < n; ++i) {
            if (rnd.next(0, 4) == 0) {
                cmds.push_back("push " + to_string(genVal()));
            } else {
                cmds.push_back(queries[rnd.next(0, 4)]);
                hasOutput = true;
            }
        }
    } else {
        // Alternating push and front/back/pop inspection
        for (int i = 0; i < n; ++i) {
            int r = rnd.next(0, 5);
            if (r < 2) {
                cmds.push_back("push " + to_string(genVal()));
            } else {
                cmds.push_back(queries[rnd.next(0, 4)]);
                hasOutput = true;
            }
        }
    }

    if (!hasOutput) {
        cmds[rnd.next(0, n - 1)] = queries[rnd.next(0, 4)];
    }

    println(n);
    for (const string& c : cmds) {
        println(c);
    }

    return 0;
}
