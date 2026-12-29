#include "testlib.h"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int mode = rnd.next(2);
    int R = 1, C = 1;
    int r = 0, c = 0;
    int F_count = 0, W_count = 0;
    if (mode == 0) {
        // Original general random maze (small grids, dense fire/walls, any J position).
        while (R * C <= 2) {
            R = rnd.next(1, 6);
            C = rnd.next(1, 6);
        }
        r = rnd.next(0, R - 1);
        c = rnd.next(0, C - 1);
        F_count = rnd.next(1, (R * C - 1) / 2);
        W_count = rnd.next(0, R * C - 1 - F_count);
    } else {
        // Targets reversed fire-vs-Jihun arrival checks and wrong start/movement logic
        // that are hidden when J starts on the boundary or is boxed in by dense fire/walls.
        R = rnd.next(3, 8);
        C = rnd.next(3, 8);
        r = rnd.next(1, R - 2);
        c = rnd.next(1, C - 2);
        F_count = rnd.next(1, min(3, max(1, (R * C) / 10)));
        W_count = rnd.next(0, (R * C) / 5);
    }
    println(R, C);
    vector<string> arr(R, string(C, '.'));
    arr[r][c] = 'J';
    vector<pair<int, int>> cands;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (arr[i][j] == '.') {
                cands.push_back({i, j});
            }
        }
    }
    shuffle(cands.begin(), cands.end());
    for (int i = 0; i < F_count; i++) {
        arr[cands[i].first][cands[i].second] = 'F';
    }
    for (int i = F_count; i < F_count + W_count; i++) {
        arr[cands[i].first][cands[i].second] = '#';
    }
    for (const string& s : arr) {
        println(s);
    }
}
