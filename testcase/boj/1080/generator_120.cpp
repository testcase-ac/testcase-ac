#include "testlib.h"
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    if (rnd.next(100) < 60) {
        // Solvable cases with at least one 3x3 flip: catch flip/greedy/counting bugs
        // that independent random matrices almost never reach.
        int N = rnd.next(3, 6);
        int M = rnd.next(3, 6);
        double prob = rnd.next(0.0, 1.0);
        vector<string> A(N, string(M, '0'));
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (rnd.next() < prob) {
                    A[i][j] = '1';
                }
            }
        }

        vector<string> B = A;
        vector<pair<int, int>> ops;
        for (int i = 0; i <= N - 3; i++) {
            for (int j = 0; j <= M - 3; j++) {
                ops.emplace_back(i, j);
            }
        }
        shuffle(ops.begin(), ops.end());
        int flips = rnd.next(1, static_cast<int>(ops.size()));
        for (int idx = 0; idx < flips; idx++) {
            auto [r, c] = ops[idx];
            for (int di = 0; di < 3; di++) {
                for (int dj = 0; dj < 3; dj++) {
                    B[r + di][c + dj] = (B[r + di][c + dj] == '0') ? '1' : '0';
                }
            }
        }

        println(N, M);
        for (const string& row : A) println(row);
        for (const string& row : B) println(row);
        return 0;
    }

    int N = rnd.next(1, 6);
    int M = rnd.next(1, 6);
    println(N, M);
    double lo = rnd.next(), hi = rnd.next(lo, 1.0);
    for(int i = 0; i < N; i++) {
        double prob = rnd.next(lo, hi);
        string s;
        for(int j = 0; j < M; j++) {
            if(rnd.next() < prob) {
                s += "1";
            } else {
                s += "0";
            }
        }
        println(s);
    }

    lo = rnd.next(), hi = rnd.next(lo, 1.0);
    for(int i = 0; i < N; i++) {
        double prob = rnd.next(lo, hi);
        string s;
        for(int j = 0; j < M; j++) {
            if(rnd.next() < prob) {
                s += "1";
            } else {
                s += "0";
            }
        }
        println(s);
    }
}
