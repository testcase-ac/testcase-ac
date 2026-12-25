#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    vector<int> dice(3);

    if (mode == 0) {
        int x = rnd.next(1, 6);
        dice = {x, x, x};
    } else if (mode == 1) {
        int x = rnd.next(1, 6);
        int y = rnd.next(1, 5);
        if (y >= x) ++y;
        dice = {x, x, y};
        shuffle(dice.begin(), dice.end());
    } else if (mode == 2) {
        vector<int> faces = {1, 2, 3, 4, 5, 6};
        shuffle(faces.begin(), faces.end());
        dice = {faces[0], faces[1], faces[2]};
    } else {
        for (int i = 0; i < 3; ++i) {
            dice[i] = rnd.next(1, 6);
        }
    }

    println(dice);
    return 0;
}
