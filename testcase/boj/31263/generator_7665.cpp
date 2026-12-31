#include "testlib.h"
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>
using namespace std;

bool canMerge(const string &a, const string &b) {
    int v = 0;
    for (char c : a) {
        v = v * 10 + (c - '0');
        if (v > 641) return false;
    }
    for (char c : b) {
        v = v * 10 + (c - '0');
        if (v > 641) return false;
    }
    return v <= 641;
}

string sampleZeroBiasedPiece() {
    int r = rnd.next(100);
    if (r < 25) return to_string(rnd.next(1, 9));
    if (r < 45) return to_string(rnd.next(1, 9) * 10);
    if (r < 65) return to_string(rnd.next(1, 6) * 100);
    if (r < 80) return to_string(rnd.next(1, 6) * 100 + rnd.next(1, 9));
    if (r < 90) return to_string(rnd.next(640, 641));
    return to_string(rnd.next(1, 641));
}

string buildZeroHeavyCase() {
    vector<int> maxChoices = {6, 10, 16, 25};
    int maxL = rnd.any(maxChoices);
    vector<string> pieces;
    int sumlen = 0;

    auto tryPush = [&](const string &s) {
        if (sumlen + (int)s.size() > maxL) return false;
        pieces.push_back(s);
        sumlen += (int)s.size();
        return true;
    };

    int style = rnd.next(3);
    if (style == 1) {
        // X00 transition: catches leading-zero splits such as 6|100|1 -> 610|01.
        string prefix = rnd.next(100) < 65 ? to_string(rnd.next(1, 6)) : to_string(rnd.next(10, 64));
        string mid = to_string(rnd.next(1, 6) * 100);
        string suffix = rnd.next(4) < 3 ? to_string(rnd.next(1, 9)) : sampleZeroBiasedPiece();
        tryPush(prefix);
        tryPush(mid);
        tryPush(suffix);
    } else if (style == 2) {
        // 70/80/90 transition: catches leading-zero splits such as 10|70|2 -> 107|02.
        string prefix = rnd.next(2) == 0 ? to_string(rnd.next(1, 6)) : to_string(rnd.next(10, 64));
        string mid = to_string(rnd.next(7, 9) * 10);
        string suffix = rnd.next(4) < 3 ? to_string(rnd.next(1, 9)) : sampleZeroBiasedPiece();
        tryPush(prefix);
        tryPush(mid);
        tryPush(suffix);
    }

    int targetK = rnd.next(3, min(8, maxL));
    while ((int)pieces.size() < targetK) {
        string s = sampleZeroBiasedPiece();
        bool prepend = (style != 0 ? rnd.next(4) < 3 : rnd.next(2) == 0);
        if (prepend && !pieces.empty()) {
            // Usually prepend extra context while keeping the critical suffix aligned.
            if (sumlen + (int)s.size() <= maxL) {
                pieces.insert(pieces.begin(), s);
                sumlen += (int)s.size();
                continue;
            }
        }
        if (!tryPush(s)) break;
    }

    string S;
    S.reserve(sumlen);
    for (const auto &s : pieces) S += s;
    return S;
}

int main(int argc, char *argv[]) {
    registerGen(argc, argv, 1);

    // Zero-heavy mode: catches leading-zero split bugs (e.g. X00, 70..90 followed
    // by short pieces) and greedy/boundary errors around zeros and 641.
    if (rnd.next(100) < 50) {
        string S = buildZeroHeavyCase();
        printf("%d\n%s\n", (int)S.size(), S.c_str());
        return 0;
    }

    vector<int> maxChoices = {5, 10, 20, 30};
    while (true) {
        int maxL = rnd.any(maxChoices);
        int K = rnd.next(1, min(8, maxL));
        vector<string> pieces;
        int sumlen = 0;
        bool good = true;
        for (int i = 0; i < K; i++) {
            bool placed = false;
            for (int t = 0; t < 1000; t++) {
                int x = rnd.next(1, 641);
                string s = to_string(x);
                if (sumlen + (int)s.size() > maxL) continue;
                if (i > 0 && canMerge(pieces.back(), s)) continue;
                pieces.push_back(s);
                sumlen += s.size();
                placed = true;
                break;
            }
            if (!placed) {
                good = false;
                break;
            }
        }
        if (!good || pieces.empty()) continue;
        // built successfully
        string S;
        S.reserve(sumlen);
        for (auto &s : pieces) S += s;
        printf("%d\n%s\n", sumlen, S.c_str());
        return 0;
    }
    return 0;
}
