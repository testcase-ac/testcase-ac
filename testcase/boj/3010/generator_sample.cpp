#include "testlib.h"
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    vector<string> board(7, string(7, ' '));
    vector<pair<int, int>> cells;
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            bool corner = (r < 2 || r > 4) && (c < 2 || c > 4);
            if (!corner) {
                board[r][c] = '.';
                cells.emplace_back(r, c);
            }
        }
    }

    int mode = rnd.next(0, 4);
    if (mode == 0) {
        // Random density across all 33 valid cells
        double p = rnd.next(0.15, 0.85);
        for (auto [r, c] : cells) {
            board[r][c] = (rnd.next() < p) ? 'o' : '.';
        }
    } else if (mode == 1) {
        // Sparse board with a few pegs
        shuffle(cells.begin(), cells.end());
        int k = rnd.next(2, 10);
        for (int i = 0; i < k; ++i) {
            board[cells[i].first][cells[i].second] = 'o';
        }
    } else if (mode == 2) {
        // Dense board with a few holes (like initial game state variants)
        for (auto [r, c] : cells) board[r][c] = 'o';
        shuffle(cells.begin(), cells.end());
        int holes = rnd.next(1, 6);
        for (int i = 0; i < holes; ++i) {
            board[cells[i].first][cells[i].second] = '.';
        }
    } else if (mode == 3) {
        // Focus on outer 3-wide arms and borders adjacent to corner voids
        double pOuter = rnd.next(0.3, 0.9);
        double pInner = rnd.next(0.1, 0.7);
        for (auto [r, c] : cells) {
            bool inArm = (r < 2 || r > 4 || c < 2 || c > 4);
            double p = inArm ? pOuter : pInner;
            board[r][c] = (rnd.next() < p) ? 'o' : '.';
        }
    } else {
        // Structured patterns: stripes or parity-based with random perturbation
        int pat = rnd.next(0, 2);
        double noise = rnd.next(0.0, 0.25);
        for (auto [r, c] : cells) {
            bool peg = false;
            if (pat == 0) peg = ((r + c) % 2 == 0);
            else if (pat == 1) peg = (r % 2 == 0);
            else peg = (c % 2 == 0);
            if (rnd.next() < noise) peg = !peg;
            board[r][c] = peg ? 'o' : '.';
        }
    }

    for (const string& row : board) {
        println(row);
    }
    return 0;
}
