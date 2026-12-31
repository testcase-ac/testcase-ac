#include "testlib.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Hyperparameters
    int mode = rnd.next(0, 99);
    double prob_S = rnd.next(0.2, 0.8); // Probability of a tooth being S pole

    // Generate initial states of the gears
    vector<string> gears(4);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 8; ++j) {
            gears[i] += (rnd.next() < prob_S) ? '1' : '0';
        }
    }

    // Generate rotation instructions
    int K;
    vector<pair<int, int>> rotations;
    if (mode < 65) {
        // Original random small-K mode
        K = rnd.next(1, 5);
        rotations.resize(K);
        for (int i = 0; i < K; ++i) {
            rotations[i].first = rnd.next(1, 4); // Gear number
            rotations[i].second = rnd.next(0, 1) * 2 - 1; // Direction (1 or -1)
        }
    } else {
        // Cumulative rotation mode: targets missing modulo-8 wraparound on gear
        // offsets (e.g., direct indexing failing once net rotation leaves [-8, 7]).
        K = rnd.next(12, 24);
        int target_gear = rnd.next(1, 4);
        int bias_dir = rnd.next(0, 1) * 2 - 1;
        double target_prob = rnd.next(0.9, 1.0);
        double dir_prob = rnd.next(0.9, 1.0);
        rotations.resize(K);
        for (int i = 0; i < K; ++i) {
            int g = (rnd.next() < target_prob) ? target_gear : rnd.next(1, 4);
            int d = (rnd.next() < dir_prob) ? bias_dir : -bias_dir;
            rotations[i] = {g, d};
        }
    }

    // Output the test case
    for (const string& gear : gears) {
        println(gear);
    }

    println(K);
    for (const auto& rotation : rotations) {
        println(rotation.first, rotation.second);
    }

    return 0;
}
