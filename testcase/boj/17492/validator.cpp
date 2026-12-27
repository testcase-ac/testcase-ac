#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int N = inf.readInt(3, 10, "N");
    inf.readEoln();

    int board[10][10];
    int stoneCount = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int v = inf.readInt(0, 2, "cell");
            board[i][j] = v;
            if (j + 1 < N) {
                inf.readSpace();
            } else {
                inf.readEoln();
            }
            if (v == 2) {
                ++stoneCount;
            }
        }
    }

    // Border cells are all walls (1).
    for (int i = 0; i < N; ++i) {
        ensuref(board[0][i] == 1, "Top border cell (0,%d) must be wall (1)", i);
        ensuref(board[N - 1][i] == 1, "Bottom border cell (%d,%d) must be wall (1)", N - 1, i);
        ensuref(board[i][0] == 1, "Left border cell (%d,0) must be wall (1)", i);
        ensuref(board[i][N - 1] == 1, "Right border cell (%d,%d) must be wall (1)", i, N - 1);
    }

    // Subtask bounds: Subtask 1 has 1..2 stones, Subtask 2 has 1..7 stones.
    ensuref(stoneCount >= 1 && stoneCount <= 7,
            "Number of stones must be in [1, 7], found %d",
            stoneCount);

    inf.readEof();
}
